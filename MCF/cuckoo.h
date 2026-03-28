
#ifndef _CUCKOOFILTER_H_
#define _CUCKOOFILTER_H_

#include <cstdint>
#include <iostream>
#include <set>

#include <algorithm>
#include <assert.h>
#include <chrono>
#include <cstring>
#include <immintrin.h>
#include <random>
#include <xmmintrin.h>

#include "HashTable.h"
#include "../utils/common.h"

using namespace std;

inline bool is_pow_of_2(uint64_t x) { return !(x & (x - 1)); }

inline uint64_t next_power_of_2(uint64_t x) {
  if (is_pow_of_2(x))
    return x;
  x |= x >> 1;
  x |= x >> 2;
  x |= x >> 4;
  x |= x >> 8;
  x |= x >> 16;
  return x + 1;
}

template <typename fp_t, int fp_len> class CuckooFilter {

public:
  int a;
  uint64_t seed = uint64_t(InputBase::rand());
  Hasher64<uint64_t> hash = Hasher64<uint64_t>(seed);

  bool Insert(int set_ID, uint64_t key);
  bool Delete(int set_ID, uint64_t key);
  // set<size_t> Query(string key);
  int Query(uint64_t key);

  uint64_t IndexHash(uint32_t hv);
  uint64_t AltIndex(uint64_t index, fp_t fp);
  fp_t FpHash(uint32_t hv);
  void GenerateIndexFpHash(uint64_t key, uint64_t *index, fp_t *fp);
  fp_t fingerprint(uint64_t ele);

  typedef struct {
    uint64_t index;
    fp_t fp;
    bool used;
    int setID;
  } VictimCache;

  HashTable<fp_t, fp_len> *table_;

  VictimCache victim_;
  uint64_t *seeds;
  uint64_t num_items_;
  uint64_t num_sets_;
  uint64_t num_buckets_;
  uint64_t modulo_table_;
  int max_kick_num_;
  double time;
  CuckooFilter(int m, int max_kick_num, uint64_t bucket_num);
};

template <typename fp_t, int fp_len>
CuckooFilter<fp_t, fp_len>::CuckooFilter(int m, int max_kick_num,
                                         uint64_t bucket_num) {

  this->num_items_ = 0;
  this->seeds = new uint64_t[2];
  random_device cf;
  mt19937 seed_ge(cf());
  uniform_int_distribution<uint64_t> dis(0, 1000000);
  for (int i = 0; i < 2; i++) {
    this->seeds[i] = dis(seed_ge);
  }
  this->num_sets_ = m;
  this->max_kick_num_ = max_kick_num;
  this->num_buckets_ = next_power_of_2(bucket_num);
  //this->num_buckets_ = bucket_num;

  this->table_ = new HashTable<fp_t, fp_len>(this->num_buckets_, num_sets_);

  this->modulo_table_ = this->num_buckets_ - 1;
  this->time = 0.0;
}

template <typename fp_t, int fp_len>
uint64_t CuckooFilter<fp_t, fp_len>::IndexHash(uint32_t hv) {
  return hv & (this->table_->NumBuckets() - 1);
}

template <typename fp_t, int fp_len>
fp_t CuckooFilter<fp_t, fp_len>::FpHash(uint32_t hv) {
  uint32_t tag = hv & ((1ULL << fp_len) - 1);
  tag += (tag == 0);
  return tag;
}

template <typename fp_t, int fp_len>
uint64_t CuckooFilter<fp_t, fp_len>::AltIndex(uint64_t index, fp_t fp) {
  return IndexHash((uint64_t)(index ^ (fp * 0x5bd1e995)));
}

template <typename fp_t, int fp_len>
fp_t CuckooFilter<fp_t, fp_len>::fingerprint(uint64_t ele) {
  if (fp_len == 0) {
    std::cout << "fp_len must be greater than 0\n";
    exit(-1);
  }
  // fp_t h = HashUtil::BobHash32(&ele, 4) % ((1ull << fp_len) -1) + 1;
  fp_t h = (HashUtil::MurmurHash64(ele ^ 0x192837319273LL) & 0xFFFFFFFF) %
               ((1ull << fp_len) - 1) +
           1;
  return h;
}

template <typename fp_t, int fp_len>
void CuckooFilter<fp_t, fp_len>::GenerateIndexFpHash(uint64_t key,
                                                     uint64_t *index,
                                                     fp_t *fp) {
  //uint64_t ele = HashUtil::MurmurHash64(key ^ 0x12891927);
  uint64_t ele = hash(key);
  *fp = fingerprint(ele);
  *index = IndexHash(ele);
}

// template <typename fp_t, int fp_len>
// bool CuckooFilter<fp_t, fp_len>::Insert(int set_ID, uint64_t key) {

//   uint64_t index;
//   fp_t fp;
//   GenerateIndexFpHash(key, &index, &fp);

//   // uint64_t cur_index = (index + set_ID) & (this->table_->NumBuckets() -
//   1); uint64_t cur_index = index; fp_t cur_fp = fp; int cur_setID = set_ID;
//   // cout<<fp<<endl;
//   fp_t old_fp;
//   int old_setID;

//   for (int i = 0; i < this->max_kick_num_; i++) {
//     bool kickout = i > 0;
//     old_fp = 0;
//     old_setID = 0;
//     if (this->table_->InsertFpInBucket(cur_index, cur_fp, kickout, &old_fp,
//                                        cur_setID, &old_setID)) {
//       this->num_items_++;
//       // cout<<kickout<<" return within the max kick num"<<endl;
//       return 1;
//     }
//     if (kickout) {
//       cur_fp = old_fp;
//       cur_setID = old_setID;
//     }
//     cur_index = AltIndex(cur_index, cur_fp);
//   }

//   this->victim_.index = cur_index;
//   this->victim_.fp = cur_fp;
//   this->victim_.setID = cur_setID;
//   this->victim_.used = true;
//   return 1;
// }

template <typename fp_t, int fp_len>
bool CuckooFilter<fp_t, fp_len>::Insert(int set_ID, uint64_t key) {
  uint64_t index;
  fp_t fp;
  GenerateIndexFpHash(key, &index, &fp);

  uint64_t cur_index = index;
  fp_t cur_fp = fp;
  int cur_setID = set_ID; // 使用局部变量
  fp_t old_fp;
  int old_setID;

  for (int i = 0; i < this->max_kick_num_; i++) {
    bool kickout = i > 0;
    old_fp = 0;
    old_setID = 0;
    if (this->table_->InsertFpInBucket(cur_index, cur_fp, kickout, &old_fp,
                                       cur_setID, &old_setID)) {
      this->num_items_++;
      return 1;
    }
    if (kickout) {
      cur_fp = old_fp;
      cur_setID = old_setID; // 只更新局部变量
    }
    cur_index = AltIndex(cur_index, cur_fp);
  }

  this->victim_.index = cur_index;
  this->victim_.fp = cur_fp;
  this->victim_.setID = cur_setID; // 这里可能是被踢出的元素的setID
  this->victim_.used = true;
  return 1;
}

template <typename fp_t, int fp_len>
int CuckooFilter<fp_t, fp_len>::Query(uint64_t key) {

  set<size_t> res;
  res.clear();
  bool found = false;
  uint64_t i1, i2;
  fp_t fp;
  int setID = 0;
  GenerateIndexFpHash(key, &i1, &fp);
  i2 = AltIndex(i1, fp);
  found = victim_.used && (fp == victim_.fp) && (i1 == victim_.index || i2 == victim_.index);
  
  if (found)
    return victim_.setID;
  else if (this->table_->FindFpInBuckets(i1, fp, &setID))
    return setID;
  else {
    this->table_->FindFpInBuckets(i2, fp, &setID);
    return setID;
  }
}

template <typename fp_t, int fp_len>
bool CuckooFilter<fp_t, fp_len>::Delete(int set_ID, uint64_t key) {
  uint64_t i1, i2;
  fp_t fp;

  GenerateIndexFpHash(key, &i1, &fp);
  i1 += set_ID;
  i2 = AltIndex(i1, fp);
  if (this->table_->DeleteFp(i1, fp)) {
    this->num_items_--;
    goto TryEliminateVictim;
  } else if (this->table_->DeleteFp(i2, fp)) {
    this->num_items_--;
    goto TryEliminateVictim;
  } else if (this->victim_.used && fp == this->victim_.fp &&
             (i1 == this->victim_.index || i2 == this->victim_.index)) {
    this->victim_.used = false;
  } else {
    return false;
  }

TryEliminateVictim:
  if (this->victim_.used) {
    this->victim_.used = false;
    uint64_t index = this->victim_.index;
    fp_t tag = this->victim_.fp;
    Insert(index, tag);
  }

  return true;
}

#endif

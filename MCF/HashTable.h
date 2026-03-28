#ifndef _HASHTABLE_H_
#define _HASHTABLE_H_

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <immintrin.h>
#include <iostream>
#include <math.h>
#include <random>
#include <xmmintrin.h>

using namespace std;

class MarkTable {

public:
  int set_num;
  int bucket_num;
  int space;
  vector<uint8_t> mem;
  uint32_t totalbytes;

  // struct MarkTable{
  //   int row[]
  // } __attribute__((__packed__));

  // MarkTable(int _setnum, int _bucketNum) {
  //   set_num = _setnum;
  //   bucket_num = _bucketNum;

  //   space = 0;
  //   int temp = set_num - 1;
  //   while (temp > 0) {
  //       space++;
  //       temp >>= 1;
  //   }

  //   //space = log2(set_num);
  //   // space = ceil(log2(set_num));
  //   totalbytes = (space * _bucketNum * 4 + 7) / 8; //4的意思是cuckoo
  //   table每行都有4个slot cout << "space bits: " << space << ", total bytes: "
  //   << totalbytes << endl; mem.resize(totalbytes, 0);
  // }

  MarkTable(int _setnum, int _bucketNum) {
    set_num = _setnum;
    bucket_num = _bucketNum;

    // 正确计算需要的位数
    if (set_num <= 1) {
      space = 1;
    } else {
      space = (int)ceil(log2(set_num));
    }

    // 确保能存储 0 到 set_num-1
    while ((1 << space) < set_num) {
      space++;
    }

    cout << "MarkTable: set_num=" << set_num << ", space=" << space
         << ", can store 0-" << ((1 << space) - 1) << endl;

    totalbytes = (space * _bucketNum * 4 + 7) / 8;
    mem.resize(totalbytes, 0);
  }

  uint32_t getMemSize() { return (space * bucket_num * 4 + 7) / 8; }

  int getBitPosition(int row, int col) const {
    if (row < 0 || row >= bucket_num || col < 0 || col >= 4) {
      throw std::out_of_range("Invalid row or column index");
    }
    return (row * 4 + col) * space;
  }

  // 写入特定cell的值 (0-7, 3位可表示的范围)
  void writeCell(int row, int col, uint16_t value) {
    // if (value >= pow(2, space)) {
    //   cout<<value<<endl;
    //   throw std::invalid_argument("Value must be in range!)");
    // }

    int bitPos = getBitPosition(row, col);

    // 清除原有的3位
    clearCell(row, col);

    // 设置新的3位值
    for (int i = 0; i < space; i++) {
      if (value & (1 << i)) {
        setBit(bitPos + i);
      }
    }
  }

  // 读取特定cell的值
  uint16_t readCell(int row, int col) const {
    int bitPos = getBitPosition(row, col);
    uint16_t value = 0;

    for (int i = 0; i < space; i++) {
      if (getBit(bitPos + i)) {
        value |= (1 << i);
      }
    }

    return value;
  }

  // 删除特定cell (设置为0)
  void deleteCell(int row, int col) { clearCell(row, col); }

  // 清空整个表格
  void clearTable() { std::fill(mem.begin(), mem.end(), 0); }

private:
  // 设置指定位置的位
  void setBit(int bitPos) {
    int byteIndex = bitPos / 8;
    int bitIndex = bitPos % 8;
    mem[byteIndex] |= (1 << bitIndex);
  }

  // 清除指定位置的位
  void clearBit(int bitPos) {
    int byteIndex = bitPos / 8;
    int bitIndex = bitPos % 8;
    mem[byteIndex] &= ~(1 << bitIndex);
  }

  // 获取指定位置的位
  bool getBit(int bitPos) const {
    int byteIndex = bitPos / 8;
    int bitIndex = bitPos % 8;
    return (mem[byteIndex] & (1 << bitIndex)) != 0;
  }

  // 清除特定cell的所有位
  void clearCell(int row, int col) {
    int bitPos = getBitPosition(row, col);
    for (int i = 0; i < space; i++) {
      clearBit(bitPos + i);
    }
  }
};

template <typename fp_type, int bits_per_tag> class HashTable {

  static const int kTagsPerBucket = 4;
  static const int kBytesPerBucket =
      (sizeof(fp_type) * 8 * kTagsPerBucket + 7) >> 3;
  static const uint32_t kTagMask = (1ULL << bits_per_tag) - 1;

  struct Bucket {
    fp_type bits_[kTagsPerBucket];
  } __attribute__((__packed__));

  Bucket *buckets_;
  uint64_t num_buckets_;
  uint32_t *Buckets_;
  uint64_t num_sets_;

  MarkTable *markTable;

public:
  HashTable(uint64_t bucket_num, uint64_t num_set) {
    num_buckets_ = bucket_num;
    buckets_ = new Bucket[num_buckets_];
    num_sets_ = num_set;

    memset(buckets_, 0, kBytesPerBucket * num_buckets_);
    this->markTable = new MarkTable(num_sets_, num_buckets_);
  }

  ~HashTable() { delete[] buckets_; }

  uint64_t NumBuckets() { return num_buckets_; }

  uint64_t SizeInBytes() { return kBytesPerBucket * num_buckets_; }

  uint64_t SizeInFps() { return kTagsPerBucket * num_buckets_; }

  uint32_t ReadFp(uint32_t index, int j) { return buckets_[index].bits_[j]; }

  uint32_t getMemSize() {
    return kBytesPerBucket * num_buckets_ + markTable->getMemSize();
  }

  void WriteFp(uint32_t index, int j, fp_type fp) {
    buckets_[index].bits_[j] = fp;
  }

  bool FindFpInBuckets(uint64_t index, fp_type fp, int *setID) {

    for (int i = 0; i < kTagsPerBucket; i++) {
      if (ReadFp(index, i) == fp) {
        *setID = markTable->readCell(index, i);
        return true;
      }
    }
    return false;
  }

  // bool FindFpInBuckets2(uint64_t index1, uint64_t index2, fp_type fp) {

  //   for (int i = 0; i < kTagsPerBucket; i++) {
  //     if (ReadFp(index1, i) == fp || ReadFp(index2, i) == fp) {
  //       return true;
  //     }
  //   }
  //   return false;
  // }

  bool InsertFpInBucket(uint32_t index, fp_type fp, bool kickout,
                        fp_type *old_fp, int setID, int *old_setID) {
    // cout << "index: " << index << " fp: " << fp << " setID: " << setID <<
    // endl;
    for (int i = 0; i < kTagsPerBucket; i++) {
      if (ReadFp(index, i) == 0) {
        WriteFp(index, i, fp);
        markTable->writeCell(index, i, setID);
        //int result = markTable->readCell(index, i);
        // cout << "read cell: " << result << endl;
        return true;
      }
    }
    if (kickout) {
      fp_type r = rand() & 3;
      *old_fp = ReadFp(index, r);
      *old_setID = markTable->readCell(index, r);
      WriteFp(index, r, fp);
      markTable->writeCell(index, r, setID);
    }
    return false;
  }

  bool DeleteFp(uint32_t index, fp_type fp) {
    for (int i = 0; i < kTagsPerBucket; i++) {
      if (ReadFp(index, i) == fp) {
        WriteFp(index, i, 0); // Set to 0 to mark as deleted
        markTable->deleteCell(index, i);
        return true;          // Successfully deleted
      }
    }
    return false; // Fingerprint not found in this bucket
  }

  uint64_t NumFpsInBucket(uint32_t index) {
    uint64_t num = 0;
    for (int i = 0; i < kBytesPerBucket; i++) {
      if (ReadFp(index, i) != 0) {
        num++;
      }
    }
    return num;
  }
};

#endif
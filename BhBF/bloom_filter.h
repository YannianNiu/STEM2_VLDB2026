
// Created by ssqstone on 2018/7/17.

#include "../utils/common.h"
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

// #pragma once

inline bool IS_pow_of_2(uint64_t x) { return !(x & (x - 1)); }

inline uint64_t NExt_power_of_2(uint64_t x) {
  if (IS_pow_of_2(x))
    return x;
  x |= x >> 1;
  x |= x >> 2;
  x |= x >> 4;
  x |= x >> 8;
  x |= x >> 16;
  return x + 1;
}

inline int get_power_of_2_exponent(uint64_t x) {
  if (!IS_pow_of_2(x)) {
    return -1;
  }

  int n = 0;
  while (x > 1) {
    x >>= 1;
    n++;
  }
  return n;
}

template <class Key> class BloomFilter {
public:

  uint32_t capacity;
  uint32_t count_size;
  vector<uint8_t> counter;
  vector<uint32_t> sum;
  int hash_num; // real k
  //int move;

  // seed2 = uint64_t(InputBase::rand());
  //   h = Hasher64<K>(seed2);

  vector<Hasher64<Key>> h;
  // the last h is the digest function used in associated data plane
  
  vector<uint64_t> seed;

public:
  /// if numberOfHashes = -1, let the algorithm find out the best k

  BloomFilter() {}

  void init(uint32_t _capacity, float FP = 0.05, int8_t numberOfHashes = -1) {
    capacity = _capacity;
    if (numberOfHashes == -1) {
      int tmpCountSize = count_size = capacity;
      int tmpHashNum = hash_num = 4;

      do {
        tmpCountSize = count_size;
        tmpHashNum = hash_num;
        count_size = static_cast<uint32_t>(capacity * hash_num /
                                           -log(1 - pow(FP, 1.0 / hash_num)));
        count_size = NExt_power_of_2(count_size);
        //move = get_power_of_2_exponent(count_size);
        hash_num = (int)round(log(2.0) * count_size / capacity);
      } while (tmpHashNum != hash_num || tmpCountSize != count_size);
    } else {
      hash_num = numberOfHashes;
      count_size = static_cast<uint32_t>(capacity * hash_num /
                                         -log(1 - pow(FP, 1.0 / hash_num)));
      //count_size = NExt_power_of_2(count_size);
      //move = get_power_of_2_exponent(count_size);
      //cout << "count_size: " << count_size << " move: " << move << endl;
    }

    counter.resize(count_size, 0);
    sum.resize(count_size, 0);

    for (int i = 0; i < hash_num; ++i) {
      seed.push_back((uint64_t(InputBase::rand()) << 32) + InputBase::rand());
    }

    for (int i = 0; i < hash_num; ++i) {
      h.push_back(Hasher64<Key>(seed[i]));
    }

  }

  void insert(const Key &key, int val) {
    // for (auto &hash : h) {
    for (int i = 0; i < hash_num; ++i){
      // uint32_t index = (HashUtil::MurmurHash64(key ^ seed[i]) & 0xFFFFFFFF) % count_size;
      uint32_t index = h[i](key & 0xFFFFFFFF) % count_size;
      //int index = hash(key) % count_size;
      // int index = hash(key) & (count_size - 1);
      counter[index]++;
      sum[index] += val;
    }
    // cout<<"val: "<<val<<endl;
  }

  vector<pair<int, int>> query(const Key &key) const {
    vector<pair<int, int>> results;
    // for (auto &hash : h) {
      // int index = hash(key) % count_size;
      // int index = hash(key) & (count_size - 1);
    for (int i = 0; i < hash_num; ++i){
      // uint32_t index = (HashUtil::MurmurHash64(key ^ seed[i]) & 0xFFFFFFFF) % count_size;
      uint32_t index = h[i](key) % count_size;
      results.push_back(make_pair(counter[index], sum[index]));
    }
    return results;
  }

  uint64_t getMemoryCost() const {
    // cout<<mem.size()<<" "<<sizeof(mem[0])<<endl;
    return count_size * 5; // counter 1字节；sum 4字节
  }
};


// inline bool IS_pow_of_2(uint64_t x) { return x && !(x & (x - 1)); }

// inline uint64_t NExt_power_of_2(uint64_t x) {
//   if (IS_pow_of_2(x))
//     return x;
//   x |= x >> 1;
//   x |= x >> 2;
//   x |= x >> 4;
//   x |= x >> 8;
//   x |= x >> 16;
//   return x + 1;
// }

// template <class Key> class BloomFilter {
// public:
//   vector<Hasher32<Key>> h; // Hash functions
//   uint32_t capacity;
//   uint32_t count_size;
//   vector<uint8_t> counter;  // Packed 3-bit counters
//   vector<uint64_t> sum;     // Packed 25-bit sums (2 per uint64_t)
//   int hash_num;

// public:
//   BloomFilter() {}

//   void init(uint32_t _capacity, float FP = 0.05, int8_t numberOfHashes = -1) {
//     capacity = _capacity;
//     if (numberOfHashes == -1) {
//       int tmpCountSize = count_size = capacity;
//       int tmpHashNum = hash_num = 4;

//       do {
//         tmpCountSize = count_size;
//         tmpHashNum = hash_num;
//         count_size = static_cast<uint32_t>(capacity * hash_num /
//                                          -log(1 - pow(FP, 1.0 / hash_num)));
//         count_size = NExt_power_of_2(count_size);
//         hash_num = (int)round(log(2.0) * count_size / capacity);
//       } while (tmpHashNum != hash_num || tmpCountSize != count_size);
//     } else {
//       hash_num = numberOfHashes;
//       count_size = static_cast<uint32_t>(capacity * hash_num /
//                                        -log(1 - pow(FP, 1.0 / hash_num)));
//     }

//     // counter: 3 bits per element, stored packed in uint8_t
//     counter.resize((count_size * 3 + 7) / 8, 0);  // ceil(count_size * 3 / 8)
    
//     // sum: 25 bits per element, packed 2 per uint64_t
//     sum.resize((count_size + 1) / 2, 0);  // ceil(count_size / 2)

//     for (int i = 0; i < hash_num; ++i) {
//       h.push_back(Hasher32<Key>(uint32_t(InputBase::rand())));
//     }
//   }

//   // Get 3-bit value from packed counter
//   uint8_t get_counter(uint32_t index) const {
//     uint32_t byte_idx = (index * 3) / 8;
//     uint8_t bit_offset = (index * 3) % 8;
//     uint8_t mask = 0x7;  // 3-bit mask (0b111)
//     uint8_t value = (counter[byte_idx] >> bit_offset) & mask;
//     // Handle overflow into next byte
//     if (bit_offset > 5) {  // If we need more than 5 bits, it spans 2 bytes
//       uint8_t remaining_bits = (bit_offset + 3) - 8;
//       value |= (counter[byte_idx + 1] & ((1 << remaining_bits) - 1)) << (3 - remaining_bits);
//     }
//     return value;
//   }

//   // Set 3-bit value in packed counter
//   void set_counter(uint32_t index, uint8_t value) {
//     uint32_t byte_idx = (index * 3) / 8;
//     uint8_t bit_offset = (index * 3) % 8;
//     uint8_t mask = 0x7;  // 3-bit mask (0b111)
//     // Clear the old value
//     counter[byte_idx] &= ~(mask << bit_offset);
//     // Set the new value
//     counter[byte_idx] |= (value & mask) << bit_offset;
//     // Handle overflow into next byte
//     if (bit_offset > 5) {
//       uint8_t remaining_bits = (bit_offset + 3) - 8;
//       counter[byte_idx + 1] &= ~((1 << remaining_bits) - 1);
//       counter[byte_idx + 1] |= (value >> (3 - remaining_bits));
//     }
//   }

//   // Get 25-bit sum value (packed 2 per uint64_t)
//   uint32_t get_sum(uint32_t index) const {
//     uint64_t packed = sum[index / 2];
//     if (index % 2 == 0) {
//       return packed & 0x1FFFFFF;  // Lower 25 bits
//     } else {
//       return (packed >> 25) & 0x1FFFFFF;  // Upper 25 bits
//     }
//   }

//   // Set 25-bit sum value (packed 2 per uint64_t)
//   void set_sum(uint32_t index, uint32_t value) {
//     uint64_t mask = 0x1FFFFFF;  // 25-bit mask
//     value &= mask;  // Ensure only 25 bits are used
//     uint64_t &packed = sum[index / 2];
//     if (index % 2 == 0) {
//       packed = (packed & ~mask) | value;  // Set lower 25 bits
//     } else {
//       packed = (packed & ~(mask << 25)) | (uint64_t(value) << 25);  // Set upper 25 bits
//     }
//   }

//   void insert(const Key &key, int val) {
//     for (auto &hash : h) {
//       uint32_t index = hash(key) % count_size;
//       // Update counter (3-bit, saturate at 7)
//       uint8_t old_count = get_counter(index);
//       if (old_count < 7) {  // Prevent overflow (max 3-bit = 7)
//         set_counter(index, old_count + 1);
//       }
//       // Update sum (25-bit, saturate at 2^25 - 1)
//       uint32_t old_sum = get_sum(index);
//       uint32_t new_sum = old_sum + val;
//       if (new_sum > 0x1FFFFFF) new_sum = 0x1FFFFFF;  // Clamp to 25 bits
//       set_sum(index, new_sum);
//     }
//   }

//   vector<pair<int, int>> query(const Key &key) const {
//     vector<pair<int, int>> results;
//     for (auto &hash : h) {
//       uint32_t index = hash(key) % count_size;
//       results.push_back({get_counter(index), get_sum(index)});
//     }
//     return results;
//   }

//   uint64_t getMemoryCost() const {
//     // counter: ceil(count_size * 3 / 8) bytes
//     // sum: ceil(count_size / 2) * 8 bytes (since 2 sums per uint64_t)
//     return counter.size() + (sum.size() * sizeof(uint64_t));
//   }
// };
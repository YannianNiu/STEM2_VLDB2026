#include "../utils/common.h"
#include "bucket.h"
#include <cmath>
#include <cstdint>
#include <random>

template <class K, class V> class SFS_A {
public:
  int capacity;
  int bucket_size;
  int fingerprint_size;
  int max_displacements;
  std::vector<Bucket> buckets;
  int size;
  std::mt19937 rng;
  std::uniform_int_distribution<int> dist;
  Hasher64<K> h;

  Hasher64<K> hb;

  uint64_t seed2;
  uint64_t seed3;

  SFS_A(int capacity, int bucket_size = 4, int fingerprint_size = 16,
        int max_displacements = 500)
      : capacity(capacity), bucket_size(bucket_size),
        fingerprint_size(fingerprint_size),
        max_displacements(max_displacements), size(0),
        rng(std::random_device{}()) {

    buckets.reserve(capacity);
    for (int i = 0; i < capacity; ++i) {
      buckets.emplace_back(bucket_size);
    }
    seed2 = uint64_t(InputBase::rand());
    h = Hasher64<K>(seed2);
    seed3 = uint64_t(InputBase::rand());
    hb = Hasher64<K>(seed3);
  }

  uint64_t getMem() {
    uint32_t bytesize = 0;
    return capacity * 4 * 2 * 4;
    // There are *capacity* buckets, each containing 4 vectors of integers, and
    // each vector of integers contains two integers.
  }

  // Contains operation
  bool contains(K item) { return query(item) != 0; }

private:
  // Get primary index
  int _get_index(K item) { return hb(item) % capacity; }

  int _get_alternate1_index(int index, uint64_t fingerprint) {
    return (index ^ (hb(fingerprint) & 0b0101010101010101)) % capacity;
  }

  // Get alternate index 2
  int _get_alternate2_index(int index, uint64_t fingerprint) {
    return (index ^ (hb(fingerprint) & 0b1010101010101010)) % capacity;
  }

  int _get_alternate3_index(int index, uint64_t fingerprint) {
    return (index ^ hb(fingerprint)) % capacity;
  }

public:
  // Insert operation
  bool insert(K item, uint64_t mark) {
    uint64_t fingerprint = (HashUtil::MurmurHash64(item ^ 0x192837319273LL)) %
                           (1ULL << fingerprint_size);
    int i = _get_index(item);
    int j = _get_alternate1_index(i, fingerprint);
    int x = _get_alternate2_index(i, fingerprint);
    int y = _get_alternate3_index(i, fingerprint);

    int locate = h(item) % bucket_size;

    // Try to insert in each bucket
    if (buckets[i].insert(fingerprint, mark, locate)) {
      size++;
      return true;
    } else if (buckets[y].insert(fingerprint, mark, locate)) {
      size++;
      return true;
    } else if (buckets[j].insert(fingerprint, mark, locate)) {
      size++;
      return true;
    } else if (buckets[x].insert(fingerprint, mark, locate)) {
      size++;
      return true;
    }

    // Need to perform eviction
    std::vector<int> choices = {i, j, x, y};
    std::uniform_int_distribution<size_t> choice_dist(0, choices.size() - 1);
    int eviction_index = choices[choice_dist(rng)];

    for (int displacement = 0; displacement < max_displacements;
         ++displacement) {
      auto f = buckets[eviction_index].swap(fingerprint, mark, locate);

      int eviction_index1 = _get_alternate1_index(eviction_index, f[0]);
      int eviction_index2 = _get_alternate2_index(eviction_index, f[0]);
      int eviction_index3 = _get_alternate3_index(eviction_index, f[0]);

      if (buckets[eviction_index3].insert(f[0], f[1], locate)) {
        size++;
        return true;
      } else if (buckets[eviction_index1].insert(f[0], f[1], locate)) {
        size++;
        return true;
      } else if (buckets[eviction_index2].insert(f[0], f[1], locate)) {
        size++;
        return true;
      }

      std::vector<int> eviction_choices = {eviction_index1, eviction_index2,
                                           eviction_index3};
      eviction_index = eviction_choices[choice_dist(rng) % 3];
      fingerprint = f[0];
      mark = f[1];
    }

    // Filter is full
    return false;
  }

  // Query operation
  uint64_t query(K item) {
    uint64_t fingerprint = (HashUtil::MurmurHash64(item ^ 0x192837319273LL)) %
                           (1ULL << fingerprint_size);

    int i = _get_index(item);
    int j = _get_alternate1_index(i, fingerprint);
    int x = _get_alternate2_index(i, fingerprint);
    int y = _get_alternate3_index(i, fingerprint);

    int locate = h(item) % bucket_size;

    if (buckets[i].bucket[locate][0] == fingerprint) {
      return buckets[i].bucket[locate][1];
    }

    if (buckets[j].bucket[locate][0] == fingerprint) {
      return buckets[j].bucket[locate][1];
    }

    if (buckets[x].bucket[locate][0] == fingerprint) {
      return buckets[x].bucket[locate][1];
    }

    if (buckets[y].bucket[locate][0] == fingerprint) {
      return buckets[y].bucket[locate][1];
    }

    return 0;
  }

  // Delete operation
  bool deleteItem(K item) {
    uint64_t fingerprint = (HashUtil::MurmurHash64(item ^ 0x192837319273LL)) %
                           (1ULL << fingerprint_size);

    int locate = h(item) % bucket_size;

    int i = _get_index(item);
    if (buckets[i].deleteItem(fingerprint, locate)) {
      size--;
      return true;
    }

    int j = _get_alternate1_index(i, fingerprint);
    if (buckets[j].deleteItem(fingerprint, locate)) {
      size--;
      return true;
    }

    int x = _get_alternate2_index(i, fingerprint);
    if (buckets[x].deleteItem(fingerprint, locate)) {
      size--;
      return true;
    }

    int y = _get_alternate3_index(i, fingerprint);
    if (buckets[y].deleteItem(fingerprint, locate)) {
      size--;
      return true;
    }

    return false;
  }

  // Delete2 operation
  bool delete2(K item, const std::vector<int> &mark) {
    uint64_t fingerprint = (HashUtil::MurmurHash64(item ^ 0x192837319273LL)) %
                           (1ULL << fingerprint_size);
    int locate = h(item) % bucket_size;

    int i = _get_index(item);
    if (buckets[i].delete2(fingerprint, mark, locate)) {
      size--;
      return true;
    }

    int j = _get_alternate1_index(i, fingerprint);
    if (buckets[j].delete2(fingerprint, mark, locate)) {
      size--;
      return true;
    }

    int x = _get_alternate2_index(i, fingerprint);
    if (buckets[x].delete2(fingerprint, mark, locate)) {
      size--;
      return true;
    }

    int y = _get_alternate3_index(i, fingerprint);
    if (buckets[y].delete2(fingerprint, mark, locate)) {
      size--;
      return true;
    }

    return false;
  }
};
#ifndef COLORINGCLASSIFER_UTILS_H
#define COLORINGCLASSIFER_UTILS_H

#include <cstdint>
#include <utility>
#include <vector>
#include <string>

constexpr int log2(int n)
{
    return ((n <= 2) ? 1 : 1 + log2(n / 2));
}

typedef std::vector<std::pair<uint64_t, uint32_t>> KVList;

static uint64_t MurmurHash64(uint64_t h) {
  h ^= h >> 33;
  h *= 0xff51afd7ed558ccd;
  h ^= h >> 33;
  h *= 0xc4ceb9fe1a85ec53;
  h ^= h >> 33;
  return h;
}

#endif //COLORINGCLASSIFER_UTILS_H

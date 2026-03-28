#include <algorithm>
#include <cstdint>
#include <iostream>
#include <random>

std::vector<uint64_t> generateUniform(uint64_t total, size_t count) {
  static std::random_device rd;
  static std::mt19937_64 gen(rd());

  uint64_t value = uint64_t(total / count);

  uint64_t lower = static_cast<uint64_t>(value * 0.95);
  uint64_t upper = static_cast<uint64_t>(value * 1.05);

  std::uniform_int_distribution<uint64_t> dis(lower, upper);

  std::vector<uint64_t> results;
  results.reserve(count);

  for (size_t i = 0; i < count; ++i) {
    results.push_back(dis(gen));
  }

  uint64_t actual_sum = 0;
  for (uint64_t val : results) {
    actual_sum += val;
  }

  uint64_t diff = 0;
  if (actual_sum > total){
    diff = uint64_t((actual_sum - total) / count);
    for (auto &val : results)
      val -= diff;
  } else{
    diff = uint64_t((total - actual_sum) / count);
    for (auto &val : results)
      val += diff;
  }

  std::sort(results.begin(), results.end());

  return results;
}
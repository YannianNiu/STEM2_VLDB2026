#pragma once

#include "B3Sequence.h"
#include "bloom_filter.h"
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <vector>

using namespace std;

template <class Key> class BHBF {

public:
  int set_num;
  int num_hash;
  BloomFilter<Key> bloomfilter;
  vector<int> B3_sequence;
  B3SequenceMapper mapper;

  BHBF() {}

  void init(int _set_num, int _num_hash, int _capacity) {

    std::ifstream file("../BhBF/B3seque");
    bool file_loaded = false;
    if (file.is_open()) {
      std::cout << "Open success: " << std::endl;

      uint32_t num;
      while (file >> num) {
        B3_sequence.push_back(num);
      }
      file.close();

      std::cout << "Successfully read " << B3_sequence.size() << " number" << std::endl;
      file_loaded = true;
    }
    if (!file_loaded) {
      std::cerr << "Error: Unable to open file B3seque. Please check if the file exists."
                << std::endl;
      return;
    }

    set_num = _set_num;
    B3_sequence.resize(set_num);
    mapper.init(B3_sequence);
    bloomfilter.init(_capacity, 0.01, 4);
  }

  void insert(Key key, int set_index) {
    bloomfilter.insert(key, B3_sequence[set_index]);
  }

  int query(Key key) {
    vector<pair<int, int>> results = bloomfilter.query(key);
    vector<int> commonCode;
    bool first = true;
    std::sort(results.begin(), results.end());
    for (const auto &result : results) {
      if (result.first == 0) {
        return -1;
      } else if (result.first > 0 && result.first < 3) {
        vector<int> indexes = mapper.getTripletBySum(result.second);

        if (first) {
          commonCode = std::move(indexes);
          std::sort(commonCode.begin(), commonCode.end());
          first = false;
        } else {
          std::sort(indexes.begin(), indexes.end()); // Ensure that commonCode is in order

          auto it = std::set_intersection(commonCode.begin(), commonCode.end(),
                                          indexes.begin(), indexes.end(),
                                          commonCode.begin());
          commonCode.erase(it, commonCode.end());
          if (commonCode.empty())
            return -1;
        }
      }
    }

    if (commonCode.empty()) {
      return -1;
    }
    return commonCode[0];
  }

  uint64_t getMem() {
    return bloomfilter.getMemoryCost() +
           mapper.get_unordered_map_memory_usage();
  }
};
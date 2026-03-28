#include <algorithm>
#include <iomanip>
#include <iostream>
#include <unordered_map>
#include <vector>

class B3SequenceMapper {
public:
  std::vector<int> sequence;
  std::unordered_map<int, std::vector<int>> sumToSequences;


  B3SequenceMapper() {}


  B3SequenceMapper(const std::vector<int> &seq) : sequence(seq) {
    generateMapping();
  }

  void init(const std::vector<int> &seq) {
    sequence = seq;
    generateMapping();
  }

  // Create a mapping from the sum of all triples to the triples themselves
  void generateMapping() {
    sumToSequences.clear();
    int n = sequence.size();

    // Generate all permutations of size 3 (duplicates allowed)
    for (int i = 0; i < n; i++) {
      int sum = sequence[i];
      std::vector<int> single = {i};
      sumToSequences[sum] = single;
    }

    // Generate all permutations of size 3 (duplicates allowed)
    for (int i = 0; i < n; i++) {
      for (int j = i; j < n; j++) {
        int sum = sequence[i] + sequence[j];
        std::vector<int> pair = {i, j};
        sumToSequences[sum] = pair;
      }
    }

    // Generate all permutations of size 3 (duplicates allowed)
    for (int i = 0; i < n; i++) {
      for (int j = i; j < n; j++) {
        for (int k = j; k < n; k++) {
          int sum = sequence[i] + sequence[j] + sequence[k];
          std::vector<int> triplet = {i, j, k};
          sumToSequences[sum] = triplet;
        }
      }
    }
  }

  // Find the corresponding triplet based on the sum
  std::vector<int> getTripletBySum(int sum) {
    auto it = sumToSequences.find(sum);
    if (it != sumToSequences.end()) {
      return it->second;
    }
    return {}; // If not found, return an empty vector
  }

  // Check if the given sum exists
  bool hasSum(int sum) { return sumToSequences.find(sum) != sumToSequences.end(); }

  

  // Verify whether it is a valid B3 sequence (where the sum of all triplets is different)
  bool isValidB3Sequence() {
    std::vector<int> sums;
    int n = sequence.size();

    for (int i = 0; i < n; i++) {
      for (int j = i; j < n; j++) {
        for (int k = j; k < n; k++) {
          sums.push_back(sequence[i] + sequence[j] + sequence[k]);
        }
      }
    }

    std::sort(sums.begin(), sums.end());
    for (int i = 1; i < sums.size(); i++) {
      if (sums[i] == sums[i - 1]) {
        return false;
      }
    }
    return true;
  }

  size_t get_unordered_map_memory_usage() {
    size_t total = 0;

    // Overhead per map entry: one int key + one vector object
    total += sumToSequences.size() * (sizeof(int) + sizeof(std::vector<int>));

    for (const auto& [key, vec] : sumToSequences) {
        total += vec.capacity() * sizeof(int);
    }

    return total;
}

};
#include "../BhBF/bhbf.h"
#include "../data.h"
// #include "generateNum3.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <vector>

using namespace std;

int main() {

  uint64_t keySize = std::pow(2, 20);
  uint64_t setNum = std::pow(2, 5);
  vector<uint64_t> set_size = zipfian_5_20;

  // vector<uint64_t> exponential_size = generateExponential(setNum, keySize);
  // vector<uint64_t> possion_size = generatePoisson(setNum, keySize);
  // int num_set = zipfian_5_12.size();

  vector<vector<uint64_t>> multi_set(setNum);
  keySize = 0;
  uint64_t keyInit = 0;
  for (int i = 0; i < setNum; i++) {
    int j = 0;
    keySize += set_size[i];
    while (j < set_size[i]) {
      multi_set[i].push_back(keyInit);
      j++;
      keyInit++;
    }
  }

  vector<int> indexes;
  for (int i = 0; i < multi_set.size(); i++) {
    indexes.push_back(i);
  }

  BHBF<uint64_t> bhbf;
  bhbf.init(setNum, 4, uint64_t(keySize * 1.1));

  for (int i = 0; i < setNum; i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      // cout<<"key: "<<key<<endl;
      bhbf.insert(key, i);
    }
  }

  int c = 0;
  for (int i = 0; i < setNum; i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      // cout<<"key: "<<key<<endl;
      int results = bhbf.query(key);
      if (results == i) {
        count++;
      }
    }
    printf("Set [%2d] | Size: %6zu | Found: %6d\n", i, set_size[i], count);
    if (count == set_size[i]) {
      c++;
      printf("Set [%2d] achieve 100%% accuracy!\n", i);
    }
  }
  if (c == setNum)
    cout << "Achieve 100% accuracy!" << endl;

  vector<uint64_t> samples;
  samples.reserve(keySize);
  std::random_device rd;
  std::mt19937_64 gen(rd());
  std::uniform_int_distribution<uint64_t> dis(0, keySize - 1);

  for (int i = 0; i < keySize; ++i) {
    samples.push_back(dis(gen));
  }

  int results;
  unsigned long s = clock();
  for (uint64_t key : samples) {
    results = bhbf.query(key);
  }
  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);

  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: " << ((double)(keySize) / update_diff) / 1000000
       << " Mps" << endl;

  cout << "bits per key: " << float(bhbf.getMem() * 8) / keySize << endl;

  return 0;
}
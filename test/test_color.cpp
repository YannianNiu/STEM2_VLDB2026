
#include "../colorEmbedder/shift_coloring_classifier.h"
#include <cmath>
#include <cstdint>
#include <ctime>
#include <iostream>
#include "../data.h"

int main() {

  constexpr uint32_t keySize = 1 << 20;
  constexpr uint32_t setNum = 1 << 5;
  vector<uint64_t> set_size = zipfian_5_20;

  vector<pair<uint64_t, uint32_t>> data(keySize);

  uint32_t keySize1 = 0;
  uint64_t keyInit = 0;
  for (int i = 0; i < setNum; i++) {
    int j = 0;
    keySize1 += set_size[i];
    while (j < set_size[i]) {
      data[keyInit].first = keyInit;
      data[keyInit].second = i;
      j++;
      keyInit++;
    }
  }

  
  // The three parameters are bucket_num, color_num, and class_num
  auto cc =
      new ShiftingColoringClassifier<uint32_t(keySize * 2.9), 4, setNum>();
  bool build_result = cc->build(data, keySize);
  cout << "Build 4-color classifier for " << keySize << " items" << endl;
  cout << "Build result: " << (build_result ? "success" : "failed") << endl;

  if (build_result) {
    int err_cnt = 0;
    for (int i = 0; i < keySize; ++i) {
      uint32_t result = cc->query(data[i].first);
      err_cnt += (result != data[i].second);
    }
    cout << "Error count: " << err_cnt << endl;
  }

  vector<uint64_t> samples;
  samples.reserve(keySize);
  std::random_device rd;
  std::mt19937_64 gen(rd());
  std::uniform_int_distribution<uint64_t> dis(0, keySize1 - 1);

  for (int i = 0; i < keySize1; ++i) {
    samples.push_back(dis(gen));
  }

  int results;
  unsigned long s = clock();
  for (int i = 0; i < keySize1; i++) {
    // cout<<"key: "<<key<<endl;
    results = cc->query(samples[i]);
  }

  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: " << ((double)(keySize) / update_diff) / 1000000
       << " Mps" << endl;

  cout << "bits per key: " << float(cc->getMem() * 8) / keySize << endl;

  return 0;
}
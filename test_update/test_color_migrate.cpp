#include "../colorEmbedder/shift_coloring_classifier.h"
#include <cmath>
#include <cstdint>
#include <ctime>
#include <iostream>
#include "../data.h"

int main() {

  constexpr uint32_t keySize = 1 << 20;
  constexpr uint32_t setNum = 1 << 8;
  vector<uint64_t> set_size = zipfian_8_20;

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

 
  // 三个参数分别为bucket_num, color_num 和 class_num
  auto cc =
      new ShiftingColoringClassifier<uint32_t(keySize * 4.7), 4, setNum>();
  bool build_result = cc->build(data, keySize);
  cout << "Build 4-color classifier for " << keySize << " items" << endl;
  // cout << "Using " << int(keySize * 4.11) << " buckets" << endl;
  cout << "Build result: " << (build_result ? "success" : "failed") << endl;

  if (build_result) {
    int err_cnt = 0;
    for (int i = 0; i < keySize; ++i) {
      uint32_t result = cc->query(data[i].first);
      err_cnt += (result != data[i].second);
    }
    cout << "Error count: " << err_cnt << endl;
  }


  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(0, keySize - 1);
  std::uniform_int_distribution<> dist2(0, setNum - 1);

  int migration_size = std::pow(2, 14);
  for(int i = 0; i < migration_size; i++){
    data[dist(gen)].second = dist2(gen);
  }

  constexpr uint32_t new_keySize = 1 << 20;

  unsigned long s = clock();
  cc = new ShiftingColoringClassifier<uint32_t(new_keySize * 4.7), 4, setNum>();
  build_result = cc->build(data, new_keySize);
  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Build result: " << (build_result ? "success" : "failed") << endl;
  cout << "rebuild time usage: " << update_diff << endl;
  cout << "average migration time: "<< update_diff / migration_size * 1000000 << endl;
  

  if (build_result) {
    int err_cnt = 0;
    for (int i = 0; i < keySize; ++i) {
      uint32_t result = cc->query(data[i].first);
      err_cnt += (result != data[i].second);
    }
    cout << "Error count: " << err_cnt << endl;
  }



  return 0;
}
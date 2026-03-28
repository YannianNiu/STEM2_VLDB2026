#include "../STEM/STEM_data.h"
#include "../data.h"
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>

int main() {
  uint64_t keySize = std::pow(2, 22);
  uint64_t setNum = std::pow(2, 5);
  //vector<uint64_t> set_size = generateExponential(setNum, keySize);
  // vector<uint64_t> set_size = zipfian_5_20; //uniform_5_20;
  vector<uint64_t> set_size = zipfian_5_22;
  //vector<uint64_t> set_size = generatePoisson(setNum, keySize);

  keySize = 0;
  vector<vector<uint64_t>> multi_set(setNum);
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

  vector<vector<uint64_t>> multi_set_copy = multi_set;

  vector<int> indexes;
  for (int i = 0; i < multi_set.size(); i++) {
    indexes.push_back(i);
  }

  STEM_Control<uint64_t, uint32_t> stem_control(
      setNum, multi_set_copy, indexes);
  stem_control.treeRoot =
      stem_control.buildPartitionTree(multi_set_copy, indexes);
  cout << "build partion tree successful" << endl;
  stem_control.buildSTEM(multi_set_copy);

  stem_control.createMap();


  STEM_Data<uint64_t, uint32_t> stem_data(stem_control);

  stem_data.buildDataPlane();

  int c = 0;
  for (int i = 0; i < setNum; i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      int results = stem_data.query(key);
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

  unsigned long s = clock();

  int results;
  for (uint64_t key : samples) {
    // cout<<"key: "<<key<<endl;
    results = stem_data.query(key);
  }

  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: " << ((double)(keySize) / update_diff) / 1000000
       << " Mps" << endl;

  uint64_t mem = 0;
  for (auto &dataDASS : stem_data.dataXBSS_Set) {
    mem += dataDASS.getMemoryCost();
  }

  cout << "bits per key for data plane: " << float(mem * 8) / keySize << endl;
  cout << "---------------------------------------------------------------"
       << endl;

  mem = 0;
  for (auto &controlDASS : stem_control.controlXBSS_Set) {
    mem += controlDASS.getNumofKeysToStore();
  }

  cout<<"mem: "<<mem<<endl;

  cout << "# of keys per key for control plane: " << float(mem * 8) / keySize << endl;
  cout << "---------------------------------------------------------------"
       << endl;
  
}





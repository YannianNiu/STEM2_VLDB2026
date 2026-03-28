#include "../TMSQ_DASS/TMSQDASS_data.h"
#include "../data.h"
#include <cmath>
#include <cstdint>
#include <vector>

int main() {

  uint64_t keySize = std::pow(2, 20);
  uint64_t setNum = std::pow(2, 5);
  vector<uint64_t> set_size = zipfian_5_20;

  keySize = 0;
  int num_set = set_size.size();
  vector<vector<uint64_t>> multi_set(num_set);
  uint64_t keyInit = 0;
  for (int i = 0; i < num_set; i++) {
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

  TMSQDASS_Control_Plane<uint64_t, uint32_t> tmsqdass_control(
      num_set, multi_set_copy, indexes);
  tmsqdass_control.treeRoot =
      tmsqdass_control.buildPartitionTree(multi_set_copy, indexes);
  tmsqdass_control.build_TMSQDASS(multi_set_copy);
  tmsqdass_control.createMap();

  TMSQDASS_Data_Plane<uint64_t, uint32_t> tmsqdass_data(tmsqdass_control);

  tmsqdass_data.calculateSize();
  tmsqdass_data.buildDataPlane();


  int c = 0;
  for (int i = 0; i < setNum; i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      int results = tmsqdass_data.query(key);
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

  for (uint64_t key : samples) {
    int results = tmsqdass_data.query(key);
  }

  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: " << ((double)keySize / update_diff) / 1000000
       << " Mps" << endl;

  uint64_t mem = 0;
  for (auto &dataDASS : tmsqdass_data.dataDASS_Set) {
    mem += dataDASS.getMemoryCost();
  }

  cout << "mem per cer: " << float(mem * 8) / keySize << endl;

  cout << "---------------------------------------------------------------"
       << endl;
  return 0;
}

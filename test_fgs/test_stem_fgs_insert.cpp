#include "../STEM_FGS/STEM_data.h"
#include "../data.h"
#include <cmath>
#include <cstdint>
#include <utility>
#include <vector>

int main() {
  uint64_t keySize = std::pow(2, 20);
  uint64_t setNum = std::pow(2, 5);
  vector<uint64_t> set_size = zipfian_5_20;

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
      // cout<<"key: "<<key<<endl;
      int results = stem_data.query(key);
      if (results == i) {
        count++;
      } else {
        // cout << "key: " << key << "; result: " << results
        //      << "; true results: " << i << endl;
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
  

  vector<pair<uint64_t, uint32_t>> insertionKeys;
  uint32_t totoal_insertion = pow(2, 14);
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(0, setNum - 1);

  for (int i = 0; i < totoal_insertion; i++) {
    insertionKeys.push_back(pair<uint64_t, uint32_t> (keySize + i + 1,
    dist(gen)));
  }

  unsigned long s = clock();
  stem_control.batchInsertion(insertionKeys);

  STEM_Data<uint64_t, uint32_t> stem_data1(stem_control);
  stem_data1.buildDataPlane();
  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Insertion time usage: " << update_diff << endl;
  cout << "average insertion time: "<< update_diff / totoal_insertion * 1000000 << endl;

  int count = 0;
  for (const auto &key : insertionKeys) {
    int results = stem_data1.query(key.first);
    if (results != key.second) {
      count++;
      cout << "key: " << key.first << "; real set: " << key.second
           << "; error set: " << results << endl;
    }
  }
  cout << "insert error count: " << count << endl;

  return 0;
}
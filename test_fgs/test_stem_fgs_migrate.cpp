#include "../STEM_FGS/STEM_data.h"
#include "../data.h"
#include <cmath>
#include <cstdint>
#include <utility>

int main() {

  uint64_t keySize = std::pow(2, 20);
  uint64_t setNum = std::pow(2, 5);
  vector<uint64_t> set_size = uniform_5_20;

  vector<vector<uint64_t>> multi_set(setNum);
  uint64_t keyInit = 0;
  for (int i = 0; i < setNum; i++) {
    int j = 0;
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


  random_device rd;
  mt19937 gen(rd());
  size_t migration_size = std::pow(2, 14);
  vector<pair<uint64_t, uint32_t>> all_elements;
  for (uint32_t sid = 0; sid < multi_set.size(); ++sid) {
    for (auto val : multi_set[sid]) {
      all_elements.emplace_back(val, sid);
    }
  }

  if (migration_size > all_elements.size()) {
    cerr << "Error: migration size is larger than total elements in multi_set!" << endl;
    return 1;
  }
  shuffle(all_elements.begin(), all_elements.end(), gen);
  vector<pair<uint64_t, uint32_t>> removeKeyValue(all_elements.begin(),
                                              all_elements.begin() + migration_size);

  vector<pair<uint64_t, uint32_t>> destinationKeyValue;
  uniform_int_distribution<> dist(0, multi_set.size() - 1);
  for (auto &p : removeKeyValue) {
    uint32_t new_id;
    do {
      new_id = dist(gen);
    } while (new_id == p.second);

    destinationKeyValue.emplace_back(p.first, new_id);
  }

  unsigned long s = clock();
  stem_control.batchRemove(removeKeyValue);
  stem_control.batchInsertion(destinationKeyValue);
  STEM_Data<uint64_t, uint32_t> stem_data1(stem_control);

  stem_data1.buildDataPlane();

  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Migration time usage: " << update_diff << endl;
  cout << "average migration time: " << update_diff / migration_size * 1000000 << endl;

  int count = 0;
  for (const auto &kv : destinationKeyValue) {
    int results = stem_data1.query(kv.first);
    if (results != kv.second) {
      count++;
    }
  }
  cout << "Migration error count: " << count << endl;

  return 0;
}



#include "../Ludo/Ludo.h"
#include "../data.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <sys/types.h>

typedef uint32_t Key;

int main() {
  commonInit();

  uint64_t keySize = std::pow(2, 20);
  uint64_t setNum = std::pow(2, 5);
  vector<uint64_t> set_size = zipfian_5_20;

  uint64_t keyInit = 0;
  vector<uint8_t> values;
  vector<uint64_t> keys;

  keySize = 0;
  for (int i = 0; i < setNum; i++) {
    keySize += set_size[i];
    for (int j = 0; j < set_size[i]; j++) {
      values.push_back(i);
      keys.push_back(keyInit);
      keyInit++;
    }
  }

  ControlPlaneLudo<Key, uint8_t, 8> cp(keySize);

  for (int i = 0; i < keySize; ++i) {
    cp.insert(keys[i], values[i]);
  }

  cp.prepareToExport();

  DataPlaneLudo<Key, uint8_t, 8> dp(cp);

  int count = 0;
  for (int i = 0; i < keySize; i++) {
    const Key &k = keys.at(i);
    uint8_t val;
    dp.lookUp(k, val);
    if (val != values.at(i))
      count++;
  }
  cout << "error count: " << count << endl;

  vector<uint8_t> insertion_values;
  vector<uint64_t> insertion_keys;

  uint32_t totoal_insertion = pow(2, 14);

  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<> dist(0, setNum - 1);

  for (int i = 0; i < totoal_insertion; i++) {
    insertion_values.push_back(dist(gen));
    insertion_keys.push_back(keySize + i + 1);
  }

  unsigned long s = clock();
  for (int i = 0; i < totoal_insertion; i++) {
    cp.insert(insertion_keys[i], insertion_values[i]);
  }

  cp.prepareToExport();
  DataPlaneLudo<Key, uint8_t, 8> dp1(cp);
  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Insertion time usage: " << update_diff << endl;
  cout << "average insertion time: " << update_diff / totoal_insertion * 1000000
       << endl;

  count = 0;
  for (int i = 0; i < totoal_insertion; i++) {
    const Key &k = insertion_keys[i];
    uint8_t val;
    dp1.lookUp(k, val);
    if (val != insertion_values[i])
      count++;
  }

  if (count > 0) {
    cout << "error count: " << count << endl;
    cout << "Need rebuild" << endl;
    s = clock();
    keys.insert(keys.end(), insertion_keys.begin(), insertion_keys.end());
    values.insert(values.end(), insertion_values.begin(),
                  insertion_values.end());
    ControlPlaneLudo<Key, uint8_t, 8> cp1(keySize + totoal_insertion);

    for (int i = 0; i < keySize; ++i) {
      cp1.insert(keys[i], values[i]);
    }
    cp1.prepareToExport();
    DataPlaneLudo<Key, uint8_t, 8> dp2(cp1);
    update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
    cout << "rebuild time usage: " << update_diff << endl;
    cout << "average insertion time(after rebuild): " << update_diff / totoal_insertion * 1000000
       << endl;
    count = 0;
    for (int i = 0; i < keySize; i++) {
      const Key &k = keys.at(i);
      uint8_t val;
      dp2.lookUp(k, val);
      if (val != values.at(i))
        count++;
    }
    cout << "error count: " << count << endl;
  }

  return 0;
}

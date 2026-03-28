
#include "../Ludo/Ludo.h"
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <sys/types.h>
#include "../data.h"

typedef uint32_t Key;

int main() {
  commonInit();

  uint64_t keySize = std::pow(2, 20);
  uint64_t setNum = std::pow(2, 8);
  vector<uint64_t> set_size = zipfian_8_20;
  int m = std::pow(2, 14);

  uint64_t keyInit = 0;
  vector<uint8_t> values;
  vector<uint64_t> keys;
  for (int i = 0; i < set_size.size(); i++) {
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

  

  std::random_device rd;
  std::mt19937 gen(rd());   
  
  vector<uint64_t> migrationKeys;
  vector<uint8_t> originalIDs;
  std::uniform_int_distribution<> dist(0, keySize - 1);
  for(int i = 0; i < m; i++){
    uint32_t index = dist(gen);
    migrationKeys.push_back(keys[index]);
    originalIDs.push_back(values[index]);
  }

  vector<uint8_t> destinationIDs;
  uniform_int_distribution<> dist1(0, setNum - 1);
  for (int i = 0; i < m; i++) {
    uint8_t new_id;
    do {
      new_id = dist1(gen);
    } while (new_id == originalIDs[i]);

    destinationIDs.push_back(new_id);
  }

  unsigned long s = clock();
  for(int i = 0; i < m; i++){
    cp.updateMapping(migrationKeys[i], destinationIDs[i]);
  }

  cp.prepareToExport();
  DataPlaneLudo<Key, uint8_t, 8> dp1(cp);
  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "move time usage: " << update_diff << endl;
  cout << "average move time: "<< update_diff / m * 1000000 << endl;
  
  
  count = 0;
  for (int i = 0; i < m; i++) {
    const Key &k = migrationKeys[i];
    uint8_t val;
    dp1.lookUp(k, val);
    if (val != destinationIDs[i])
      count++;
  }

  cout << "error count: " << count << endl;

  return 0;
}

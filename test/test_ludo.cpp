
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

  vector<uint64_t> samples;
  samples.reserve(keySize);
  std::random_device rd;
  std::mt19937_64 gen(rd());
  std::uniform_int_distribution<uint64_t> dis(0, keySize - 1);

  for (int i = 0; i < keySize; ++i) {
    samples.push_back(dis(gen));
  }

  unsigned long s = clock();
  for (uint64_t key: samples) {
    uint8_t val;
    dp.lookUp(key, val);
  }

  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: " << ((double)(keySize) / update_diff) / 1000000
       << " Mps" << endl;

  uint64_t mem = dp.getMemoryCost();

  cout << "mem cost: " << (float)(mem) << " bytes" << endl;
  cout << "mem per key: " << float(mem * 8) / keySize << endl;


  cout << "---------------------------------------------------------------"
       << endl;


  return 0;
}

#include "../generateNum.h"
#include "SFSA.h"
#include <cmath>
#include <cstdint>
#include <ratio>

using namespace std;

int main() {

  uint64_t keySize = std::pow(2, 16);
  uint64_t setNum = std::pow(2, 5);
  vector<uint64_t> exponential_size = generateExponential(setNum, keySize);
  vector<int> norm_size = {105,    1215,   8981,   42549,
                           129253, 251750, 251750, 314349};
  vector<int> poisson_size = {756,    3531,   14122,  47075,
                              125532, 223168, 251064, 334752};
  // int num_set = exponential_size.size();
  vector<vector<uint64_t>> multi_set(setNum);
  uint64_t keyInit = 0;
  for (int i = 0; i < setNum; i++) {
    int j = 0;
    while (j < exponential_size[i]) {
      multi_set[i].push_back(keyInit);
      j++;
      keyInit++;
    }
  }

  vector<int> indexes;
  for (int i = 0; i < multi_set.size(); i++) {
    indexes.push_back(i);
  }

  SFS_A<uint64_t, uint32_t> sfsa(keySize, 4, 18, 500);

  for (int i = 0; i < setNum; i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      // cout<<"key: "<<key<<endl;
      sfsa.insert(key, i);
    }
  }

  int c = 0;
  for (int i = 0; i < setNum; i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      // cout<<"key: "<<key<<endl;
      int results = sfsa.query(key);
      if (results == i) {
        count++;
      } else {
        // cout << "key: " << key << "; result: " << results
        //      << "; true results: " << i << endl;
      }
    }
    cout << "集合 " << i << " 对的数目: " << count << "; 总的数目 "
         << exponential_size[i] << endl;
    if (count == exponential_size[i]) {
      c++;
      cout << "set " << i << " accurate " << count / (double)exponential_size[i]
           << endl;
    }
  }
  if (c == setNum)
    cout << "all accurate" << endl;

  unsigned long s = clock();
  int results;
  for (int i = 0; i < setNum; i++) {
    for (uint64_t key : multi_set[i]) {
      results = sfsa.query(key);
    }
  }
  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: " << ((double)(keySize) / update_diff) / 1000000
       << " Mps" << endl;

  uint64_t mem = 0;

    cout << "bits per key: " << double(sfsa.getMem() * 8) / keySize << endl;
  return 0;
}

// g++ -std=c++17 test.cpp -o test

// #include "dass/bloom_filter_perform.h"
#include "DASS_Tracker.h"
#include "DASS_Verifier.h"
#include "TMSQDASS_control.h"
#include <algorithm>
#include <cstdint>
#include <vector>


template <class K, class V> class TMSQDASS_Data_Plane {

public:

  vector<DASS_Tracker<K, V>> controlDASS_Set;
  vector<DASS_Verifier<K, V>> dataDASS_Set;
  int num_set;
  int totalSize = 0;
  shared_ptr<PartitionTreeNode> treeRoot;
  vector<int> nextIndexTrue;
  vector<int> nextIndexFalse;
  int totalDASS = 0;

  uint64_t seed1;
  uint64_t seed2;

public:
  explicit TMSQDASS_Data_Plane(TMSQDASS_Control_Plane<K, V> &TMSQDASS_control) {
    this->controlDASS_Set = TMSQDASS_control.controlDASS_Set;
    this->num_set = TMSQDASS_control.num_set;
    totalSize = 0;
    nextIndexFalse = TMSQDASS_control.nextIndexFalse;
    nextIndexTrue = TMSQDASS_control.nextIndexTrue;
    totalDASS = TMSQDASS_control.totalDASS;
    treeRoot = TMSQDASS_control.treeRoot;
    seed1 = TMSQDASS_control.seed1;
    seed2 = TMSQDASS_control.seed2;
  }

  void calculateSize() {
    for (const DASS_Verifier<K, V> &dataDASS : dataDASS_Set) {
      totalSize += dataDASS.getMemoryCost();
    }
  }

  void buildDataPlane() {

    uint64_t *contiguousMemory = new uint64_t[totalSize];
    uint64_t *currentPos = contiguousMemory;

    dataDASS_Set.clear();

    for (DASS_Tracker<K, V> &controlDass : controlDASS_Set) {
      DASS_Verifier<K, V> dassVerifier;
      dassVerifier.install(controlDass);
      dataDASS_Set.push_back(dassVerifier);
    }
  }

  inline int query(K key) {
    int index = 0;

    shared_ptr<PartitionTreeNode> node = treeRoot;

    while (index < totalDASS) {
      if (dataDASS_Set[index].query(key)) {

        index = nextIndexTrue[index];
      } else {
        index = nextIndexFalse[index];
      }
    }
    return index - totalDASS;
  }

};
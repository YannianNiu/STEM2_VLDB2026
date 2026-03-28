
#include "bloom_filter.h"
#include "TMSQFC_control.h"
#include <algorithm>
#include <cstdint>
#include <vector>


template <class K, class V> class TMSQFC_Data_Plane {

public:
  vector<FilterCascade<K>> controlFCSet;
  vector<FilterCascade<K>> dataFCSet;
  int num_set;
  int totalSize = 0;
  shared_ptr<PartitionTreeNode> treeRoot;
  vector<int> nextIndexTrue;
  vector<int> nextIndexFalse;
  int totalFC = 0;

public:
  explicit TMSQFC_Data_Plane(TMSQFC_Control_Plane<K, V> &TMSQFC_control) {
    this->controlFCSet = TMSQFC_control.FCSet;
    this->num_set = TMSQFC_control.num_set;
    totalSize = 0;
    nextIndexFalse = TMSQFC_control.nextIndexFalse;
    nextIndexTrue = TMSQFC_control.nextIndexTrue;
    totalFC = TMSQFC_control.totalFC;
    treeRoot = TMSQFC_control.treeRoot;
    dataFCSet = controlFCSet;
  }

  void calculateSize() {
    for (const FilterCascade<K> &fc : dataFCSet) {
      for (const BloomFilter<K> &bloom : fc.filters) {
        totalSize += bloom.mem.size();
      }
    }
  }

  inline int query(K key) {
    int index = 0;
    shared_ptr<PartitionTreeNode> node = treeRoot;

    while (index < totalFC) {
      if (dataFCSet[index].contains(key)) {
        index = nextIndexTrue[index];
      } else {
        index = nextIndexFalse[index];
      }
    }
    return index - totalFC;
  }
};


#include "../utils/hash.h"
#include "DASS_Tracker.h"
#include <algorithm>
#include <cmath>
#include <csignal>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <vector>

struct PartitionTreeNode {
  vector<int> index;
  bool isLeaf = false;
  shared_ptr<PartitionTreeNode> left;
  shared_ptr<PartitionTreeNode> right;

  int indices = -1;

  PartitionTreeNode(const vector<int> &idx, bool isLf)
      : index(idx), left(nullptr), right(nullptr), isLeaf(isLf) {}
};

template <class K, class V> class TMSQDASS_Control_Plane {

public:
  int num_set;
  vector<DASS_Tracker<K, V>> controlDASS_Set;
  vector<vector<uint64_t>> set;
  vector<int> indexes;
  shared_ptr<PartitionTreeNode> treeRoot;
  vector<int> nextIndexTrue;
  vector<int> nextIndexFalse;
  int totalDASS = 0;
  int threshold;
  uint64_t startIndex = 0;

  uint64_t seed1;
  uint64_t seed2;

  vector<vector<uint64_t>> left_elements, right_elements;

public:
  explicit TMSQDASS_Control_Plane(int set_num, vector<vector<uint64_t>> &set,
                                   vector<int> &indexes) {

    num_set = set_num;
    this->set = set;
    this->indexes = indexes;
    threshold = pow(2, 7);

    seed1 = uint64_t(InputBase::rand());
    seed2 = uint64_t(InputBase::rand());
  }

  void addBatchUpdate(int index, uint64_t key) { set[index].push_back(key); }

  shared_ptr<PartitionTreeNode>
  buildPartitionTree(const vector<vector<uint64_t>> &multiple_set,
                     const vector<int> &indexes) {

    if (indexes.size() <= 1) {
      return make_shared<PartitionTreeNode>(indexes, true);
    }

    shared_ptr<PartitionTreeNode> node =
        make_shared<PartitionTreeNode>(indexes, false);
    vector<pair<int, int>> sizeIndex;
    for (int idx : indexes) {
      sizeIndex.push_back({multiple_set[idx].size(), idx});
    }

    sort(sizeIndex.begin(), sizeIndex.end());

    int splitPoint = (indexes.size()) / 2;

    vector<int> smallerHalfIndexes, largerHalfIndexes;

    for (int i = 0; i < splitPoint; i++) {
      smallerHalfIndexes.push_back(sizeIndex[i].second);
    }

    for (int i = splitPoint; i < sizeIndex.size(); i++) {
      largerHalfIndexes.push_back(sizeIndex[i].second);
    }

    if (!smallerHalfIndexes.empty()) {
      node->left = buildPartitionTree(multiple_set, smallerHalfIndexes);
    }

    if (!largerHalfIndexes.empty()) {
      node->right = buildPartitionTree(multiple_set, largerHalfIndexes);
    }

    return node;
  }

  void build_TMSQDASS(const vector<vector<uint64_t>> &multiple_set) {
    if (!treeRoot)
      return;
    stack<shared_ptr<PartitionTreeNode>> s;
    s.push(treeRoot);
    int indices = 0;

    while (!s.empty()) {
      shared_ptr<PartitionTreeNode> node = s.top();
      s.pop();

      vector<uint64_t> smallHalfKey = {}, largeHalfKey = {};

      if (node->left) {
        for (int idx : node->left->index) {
          smallHalfKey.insert(smallHalfKey.end(), multiple_set[idx].begin(),
                              multiple_set[idx].end());
        }
        s.push(node->left);
      }

      if (node->right) {
        for (int idx : node->right->index) {
          largeHalfKey.insert(largeHalfKey.end(), multiple_set[idx].begin(),
                              multiple_set[idx].end());
        }
        s.push(node->right);
      }

      if (node->left != NULL && node->right != NULL) {
        node->indices = indices;
        cout << "------------------Node #" << node->indices
             << " set index contains: [";
        indices++;
        for (size_t j = 0; j < node->index.size(); j++) {
          cout << node->index[j];
          if (j < node->index.size() - 1)
            cout << ", ";
        }
        cout << "]-----------------" << endl;

        cout << "small half size: " << smallHalfKey.size() << endl;
        cout << "Large half size: " << largeHalfKey.size() << endl;

        bool check = false;
        DASS_Tracker<K, V> dass_tracker;
        dass_tracker.init(smallHalfKey.size(), largeHalfKey.size());
        dass_tracker.batch_insert(smallHalfKey, largeHalfKey);
        
        controlDASS_Set.push_back(dass_tracker);

      } else {
        node->indices = node->index[0];
      }
    }

    totalDASS = controlDASS_Set.size();
  }

  inline void createMap() {
    nextIndexTrue.resize(controlDASS_Set.size(), 10000);
    nextIndexFalse.resize(controlDASS_Set.size(), 10000);
    if (!treeRoot)
      return;

    stack<shared_ptr<PartitionTreeNode>> s;
    s.push(treeRoot);
    while (!s.empty()) {

      shared_ptr<PartitionTreeNode> node = s.top();
      s.pop();

      if (node->left) {
        s.push(node->left);
      }
      if (node->right) {
        s.push(node->right);
      }

      if (node->isLeaf == false) {
        if (node->left->isLeaf == false) {
          nextIndexTrue[node->indices] = node->left->indices;
        } else {
          nextIndexTrue[node->indices] = node->left->indices + totalDASS;
        }
        if (node->right->isLeaf == false) {
          nextIndexFalse[node->indices] = node->right->indices;
        } else {
          nextIndexFalse[node->indices] = node->right->indices + totalDASS;
        }
      }
    }
  }

  bool areTreesEqual(const std::shared_ptr<PartitionTreeNode> &root1,
                     const std::shared_ptr<PartitionTreeNode> &root2,
                     int &firstDiffIndex) {

    stack<shared_ptr<PartitionTreeNode>> stack1, stack2;
    stack1.push(root1->right);
    stack2.push(root2->right);
    int count = 0;
    while (!stack1.empty()) {
      shared_ptr<PartitionTreeNode> node1 = stack1.top();
      shared_ptr<PartitionTreeNode> node2 = stack2.top();
      stack1.pop();
      stack2.pop();
      if (node1->left != NULL && node1->right != NULL) {
        if (node1->index != node2->index) {
          firstDiffIndex = count;
          return false;
        }
        count++;
      }

      if (node1->left) {
        stack1.push(node1->left);
        stack2.push(node2->left);
      }

      if (node1->right) {
        stack1.push(node1->right);
        stack2.push(node2->right);
      }
    }
    return true;
  }

  void addUpdate(int index, uint64_t key) {
    set[index].push_back(key);
    shared_ptr<PartitionTreeNode> newTreeRoot;
    newTreeRoot = buildPartitionTree(set, indexes);
    int firstDiff = -1;
    int currentIndex = 0;
    std::shared_ptr<PartitionTreeNode> firstDiffNode = nullptr;
    areTreesEqual(treeRoot, newTreeRoot, firstDiff);

    if (firstDiff == 0) {
      treeRoot = newTreeRoot;
      build_TMSQDASS(set);
    } else {
      stack<shared_ptr<PartitionTreeNode>> stack;
      stack.push(treeRoot);
      while (!stack.empty()) {
        shared_ptr<PartitionTreeNode> node = stack.top();
        stack.pop();
        if (node->left != NULL && node->right != NULL) {
          if (std::find(node->left->index.begin(), node->left->index.end(),
                        index) != node->left->index.end()) {
            controlDASS_Set[node->indices].insert(pair<K, V>(key, 1));
            stack.push(node->left);
          } else {
            controlDASS_Set[node->indices].insert(pair<K, V>(key, 0));
            stack.push(node->right);
          }
        }
      }
    }
  }

};
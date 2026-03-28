#include "../utils/hash.h"
#include "filter_cascade.h"
#include <cmath>
#include <cstdint>
#include <memory>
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

template <class K, class V> class TMSQFC_Control_Plane {

public:
  int num_set;
  vector<FilterCascade<K>> FCSet;
  vector<Hasher32<K>> h;
  vector<vector<uint64_t>> set;
  vector<int> indexes;
  shared_ptr<PartitionTreeNode> treeRoot;
  vector<int> nextIndexTrue;
  vector<int> nextIndexFalse;
  int totalFC = 0;
  int threshold;

  vector<vector<uint64_t>> left_elements, right_elements;

public:
  explicit TMSQFC_Control_Plane(int set_num, vector<vector<uint64_t>> &set,
                                 vector<int> &indexes) {

    num_set = set_num;
    this->set = set;
    this->indexes = indexes;
    threshold = pow(2, 7);
    for (int i = 0; i < 2; ++i) {
      h.push_back(Hasher32<K>(uint32_t(InputBase::rand())));
    }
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

  void build_TMSQFC(const vector<vector<uint64_t>> &multiple_set) {
    if (!treeRoot)
      return;
    FCSet.clear();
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
        indices++;
        FilterCascade<uint64_t> fc = FilterCascade<uint64_t>();
        fc.initialization(smallHalfKey, largeHalfKey);
        FCSet.push_back(fc);
      } else {
        node->indices = node->index[0];
      }
    }

    totalFC = FCSet.size();
  }

  inline void createMap() {
    nextIndexTrue.resize(FCSet.size(), 10000);
    nextIndexFalse.resize(FCSet.size(), 10000);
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
          nextIndexTrue[node->indices] = node->left->indices + totalFC;
        }
        if (node->right->isLeaf == false) {
          nextIndexFalse[node->indices] = node->right->indices;
        } else {
          nextIndexFalse[node->indices] = node->right->indices + totalFC;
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
    std::shared_ptr<PartitionTreeNode> firstDiffNode = nullptr;
    areTreesEqual(treeRoot, newTreeRoot, firstDiff);


    if (firstDiff == 0) {
      treeRoot = newTreeRoot;
      build_TMSQFC(set);
    } else {

      vector<uint64_t> smallHalfKey = {}, largeHalfKey = {};
      for (int idx : treeRoot->left->index) {
        smallHalfKey.insert(smallHalfKey.end(), set[idx].begin(),
                            set[idx].end());
      }

      for (int idx : treeRoot->right->index) {
        largeHalfKey.insert(largeHalfKey.end(), set[idx].begin(),
                            set[idx].end());
      }
      newTreeRoot->indices = 0;
      FCSet[0].initialization(smallHalfKey, largeHalfKey);
      if (newTreeRoot->left->left && newTreeRoot->left->right) {
        if (std::find(newTreeRoot->left->index.begin(),
                      newTreeRoot->left->index.end(),
                      index) != newTreeRoot->left->index.end()) {


          int temp_indices = 1;
          stack<shared_ptr<PartitionTreeNode>> stack, newStack;
          stack.push(treeRoot->right);
          newStack.push(newTreeRoot->right);
          while (!stack.empty()) {
            shared_ptr<PartitionTreeNode> node = stack.top();
            shared_ptr<PartitionTreeNode> newNode = newStack.top();
            stack.pop();
            newStack.pop();
            if (node->left != NULL && node->right != NULL) {
              newNode->indices = temp_indices;
              temp_indices++;
            }

            if (node->left) {
              stack.push(node->left);
              newStack.push(newNode->left);
            }

            if (node->right) {
              stack.push(node->right);
              newStack.push(newNode->right);
            }
          }

          stack.push(newTreeRoot->left);
          while (!stack.empty()) {
            shared_ptr<PartitionTreeNode> node = stack.top();
            stack.pop();

            vector<uint64_t> smallHalfKey = {}, largeHalfKey = {};

            if (node->left) {
              for (int idx : node->left->index) {
                smallHalfKey.insert(smallHalfKey.end(), set[idx].begin(),
                                    set[idx].end());
              }
              stack.push(node->left);
            }

            if (node->right) {
              for (int idx : node->right->index) {
                largeHalfKey.insert(largeHalfKey.end(), set[idx].begin(),
                                    set[idx].end());
              }
              stack.push(node->right);
            }

            if (node->left != NULL && node->right != NULL) {
              node->indices = temp_indices;

              temp_indices++;
              
              FCSet[node->indices].initialization(smallHalfKey,
                                                      largeHalfKey);
            } else {
              node->indices = node->index[0];
            }
          }
        } else {
          stack<shared_ptr<PartitionTreeNode>> stack, newStack;
          stack.push(newTreeRoot->right);

          int temp_indices = 1;

          while (!stack.empty()) {
            shared_ptr<PartitionTreeNode> node = stack.top();
            stack.pop();

            vector<uint64_t> smallHalfKey = {}, largeHalfKey = {};

            if (node->left) {
              for (int idx : node->left->index) {
                smallHalfKey.insert(smallHalfKey.end(), set[idx].begin(),
                                    set[idx].end());
              }
              stack.push(node->left);
            }

            if (node->right) {
              for (int idx : node->right->index) {
                largeHalfKey.insert(largeHalfKey.end(), set[idx].begin(),
                                    set[idx].end());
              }
              stack.push(node->right);
            }

            if (node->left != NULL && node->right != NULL) {
              node->indices = temp_indices;
              temp_indices++;
              FCSet[node->indices].initialization(smallHalfKey,
                                                      largeHalfKey);
            } else {
              node->indices = node->index[0];
            }
          }

          stack.push(treeRoot->left);
          newStack.push(newTreeRoot->left);
          while (!stack.empty()) {
            shared_ptr<PartitionTreeNode> node = stack.top();
            shared_ptr<PartitionTreeNode> newNode = stack.top();
            stack.pop();
            newStack.pop();
            if (node->left != NULL && node->right != NULL) {
              newNode->indices = temp_indices;
              temp_indices++;
            }

            if (node->left) {
              stack.push(node->left);
              newStack.push(newNode->left);
            }

            if (node->right) {
              stack.push(node->right);
              newStack.push(newNode->right);
            }
          }
        }
      }
      
    }
    treeRoot = newTreeRoot;
  }
};
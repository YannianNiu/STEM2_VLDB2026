#include <vector>
#include <iostream>
#include <string>
#include <sstream>

class Bucket {
public:
    int size;
    std::vector<std::vector<int>> bucket;


    // Constructor
    explicit Bucket(int size = 4) : size(size) {
        bucket.resize(size, std::vector<int>{-1, 0});
    }
    
    // Destructor
    ~Bucket() = default;
    
    // Copy constructor
    Bucket(const Bucket& other) = default;
    
    // Assignment operator
    Bucket& operator=(const Bucket& other) = default;

    
    // Contains check (equivalent to __contains__)
    bool contains(int item) const {
        for (const auto& entry : bucket) {
            if (entry[0] == item) {
                return true;
            }
        }
        return false;
    }
    
    // Get size (equivalent to __len__)
    size_t length() const {
        return bucket.size();
    }
    
    // Insert a fingerprint into the bucket
    bool insert(int item, int mark, int location) {
        if (location < 0 || location >= static_cast<int>(bucket.size())) {
            return false;
        }
        
        if (bucket[location][0] == -1) {
            bucket[location][0] = item;
            bucket[location][1] = mark;
            return true;
        }
        return false;
    }
    
    // Delete a fingerprint from the bucket
    bool deleteItem(int item, int location) {
        if (location < 0 || location >= static_cast<int>(bucket.size())) {
            return false;
        }
        
        if (bucket[location][0] == item) {
            bucket[location][1] = 0;
            return true;
        }
        return false;
    }
    
    // Delete a fingerprint from the bucket (version 2)
    bool delete2(int item, const std::vector<int>& mark, int location) {
        if (location < 0 || location >= static_cast<int>(bucket.size())) {
            return false;
        }
        
        if (mark.empty() || mark[0] == 0) {
            return false;
        }
        
        if (bucket[location][0] == item) {
            for (int mb : mark) {
                bucket[location][1] = bucket[location][1] ^ mb;
            }
            if (bucket[location][1] == 0) {
                bucket[location][0] = -1;
            }
            return true;
        }
        return false;
    }
    
    // Swap fingerprint with an entry stored in the bucket
    std::vector<int> swap(int finger, int mark, int location) {
        if (location < 0 || location >= static_cast<int>(bucket.size())) {
            return {-1, 0}; // Return invalid entry if location is out of bounds
        }
        
        std::vector<int> swapped_item = bucket[location];
        bucket[location] = {finger, mark};
        return swapped_item;
    }
    
    // Getter for bucket data
    const std::vector<std::vector<int>>& getBucket() const {
        return bucket;
    }
    
    // Get specific entry
    std::vector<int> getEntry(int location) const {
        if (location < 0 || location >= static_cast<int>(bucket.size())) {
            return {-1, 0};
        }
        return bucket[location];
    }
};
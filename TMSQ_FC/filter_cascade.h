#pragma once

#include "bloom_filter.h"
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <sys/types.h>
#include <vector>
#include <algorithm>

template<class Key>
class FilterCascade{

public:
    vector<BloomFilter<Key>> filters;
    vector<float> error_rates;
    int total_filter_length;
    float growth_factor;
    int min_filter_length;
    int version;
    int invertedLogic;
    int filter_sign;

    static int calculate_size(int elements, float falsePositiveRate){
        int min_bits = std::ceil(1.44 * elements * std::log2(1.0 / falsePositiveRate));
        return 8* std::ceil(min_bits/8);
    }

    static int calc_n_hashes(float falsePositiveRate){
        return std::ceil(std::log2(1.0 / falsePositiveRate));
    }

    FilterCascade(){

        this->error_rates = {0.4714, 0.5};
        this->growth_factor = 1.1;
        this->min_filter_length = 1000;
        this->version = 2;
        this->invertedLogic = 0;
        this->filter_sign = 1;
        
    }

    vector<float> set_error_rate(vector<float> new_rates){
        if(new_rates.size() < 1)
            throw runtime_error("You must supply at least one error rate");
        for(float falsePositiveRate : new_rates){
            if(falsePositiveRate <= 0 || falsePositiveRate > 1)
                throw runtime_error("false positive rate out of bound");
        }
        error_rates = new_rates;
        return error_rates;
    }

    vector<float> set_fc_error_rates(int include_len, int exclude_len){
        vector<float> error_rates_n;
        error_rates_n.push_back(include_len / (std::sqrt(2) * exclude_len));
        error_rates_n.push_back(0.5);
        return error_rates_n;
    }

    int updateIndex(int startIndex){
        for(BloomFilter<Key>& filter : this->filters){
            for(int i = 0; i < filter.hashIndex.size(); i++){
                filter.hashIndex[i] = startIndex;
                startIndex++;
            }
        }
        return startIndex;
    }


    void initialization(vector<uint64_t> include, vector<uint64_t> exclude){
        this->invertedLogic = include.size() > exclude.size();
        if (invertedLogic == true){
            std::swap(include, exclude);
        }

        set_fc_error_rates(include.size(), exclude.size());

        int include_len = include.size();
        int stop = 1;
        int depth = 1;
        int maxSequentialGrowthLayers = 100;
        int sequentialGrowthLayers = 0;


        while (include_len > 0){
            float er = this->error_rates[error_rates.size() - 1]; 
            if(depth < error_rates.size())
                er = error_rates[depth - 1];
            if(depth > this->filters.size()){
                int n_hash = calc_n_hashes(er);
                int size = calculate_size(std::max((int)(include_len*growth_factor), min_filter_length), er);

                filters.push_back(BloomFilter<Key>(size, n_hash));
             } else{
                int required_size = calculate_size(include_len, er);

                if(filters[depth - 1].capacity < required_size){
                    int n_hash = calc_n_hashes(er);
                    int size = calculate_size((int)(include_len*growth_factor), er);
                    filters[depth - 1] = BloomFilter<Key>(size, n_hash);
                }
            }

            BloomFilter<Key>& currentFilter = this->filters[depth - 1];
            
            for(int elem : include){
                currentFilter.insert(elem);
            }

            vector<uint64_t> false_positive;
            int exclude_count = 0;
            for(int elem : exclude){
                exclude_count += 1;
                if(currentFilter.isMember(elem)){
                    false_positive.push_back(elem);
                }
            }



            if(depth > 2){
                if(currentFilter.capacity > filters[depth - 3].capacity){
                    sequentialGrowthLayers += 1;
                    if(sequentialGrowthLayers >= maxSequentialGrowthLayers){
                        for(BloomFilter<Key>& filter : filters)
                            filter.clear();
                        cout<<"********return halfway********"<<endl;
                        return;
                    }
                }
                else
                    sequentialGrowthLayers = 0;
            }
            exclude = include;
            include = false_positive;
            include_len = include.size();
            if(include_len > 0)
                depth++;
            
        }
    }

    bool contains(uint64_t elem) const {
        int index = 1;
        for(const BloomFilter<Key>& filter : this->filters){
            if(filter.isMember(elem)){
                index++;
            }else {
                break;
            }
        }
        index--;
        index = index % 2;
        if(filter_sign == 1){
            if(index)
                return true;
            else
                return false;
        }else{
            if(index)
                return false;
            else
                return true;
        }
    }

    uint64_t byte_count(){
        uint64_t total_bytes = 0;
        for(BloomFilter<Key>& filter : filters){
            total_bytes += filter.getMemoryCost();
        }
        return total_bytes;
    }

};
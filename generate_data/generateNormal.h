#include <vector>
#include <random>
#include <numeric>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <iomanip>

std::vector<uint64_t> generateNormalDistributionWithSum(
    int n, 
    uint64_t m, 
    double stddev_multiplier = 0.3,
    uint64_t min_value = 5,
    unsigned int seed = std::random_device{}()
) {
    if (n <= 0 || m < static_cast<uint64_t>(n) * min_value) {
        return {};
    }
    
    std::mt19937 generator(seed);
    
    double mean = static_cast<double>(m) / n;
    
    double stddev = mean * stddev_multiplier;
    
    std::normal_distribution<double> distribution(mean, stddev);
    
    std::vector<double> temp_numbers(n);
    for (int i = 0; i < n; ++i) {
        temp_numbers[i] = distribution(generator);
        if (temp_numbers[i] < static_cast<double>(min_value)) {
            temp_numbers[i] = static_cast<double>(min_value);
        }
    }
    
    double current_sum = std::accumulate(temp_numbers.begin(), temp_numbers.end(), 0.0);
    
    double scale_factor = static_cast<double>(m) / current_sum;
    for (double& num : temp_numbers) {
        num *= scale_factor;
        if (num < static_cast<double>(min_value)) {
            num = static_cast<double>(min_value);
        }
    }
    
    std::vector<uint64_t> numbers(n);
    uint64_t total = 0;
    
    for (int i = 0; i < n; ++i) {
        numbers[i] = static_cast<uint64_t>(std::round(temp_numbers[i]));
        if (numbers[i] < min_value) {
            numbers[i] = min_value;
        }
        total += numbers[i];
    }
    
    if (total != m) {
        int64_t diff = static_cast<int64_t>(m) - static_cast<int64_t>(total);
        
        std::vector<int> indices(n);
        std::iota(indices.begin(), indices.end(), 0);
        std::shuffle(indices.begin(), indices.end(), generator);
        
        for (int idx : indices) {
            if (diff == 0) break;
            
            if (diff > 0) {
                uint64_t add_amount = std::min(static_cast<uint64_t>(diff), 
                                             static_cast<uint64_t>(std::max(1L, static_cast<long>(numbers[idx] * 0.1))));
                numbers[idx] += add_amount;
                diff -= static_cast<int64_t>(add_amount);
            } else {
                uint64_t sub_amount = std::min(static_cast<uint64_t>(-diff), 
                                             numbers[idx] - min_value);
                numbers[idx] -= sub_amount;
                diff += static_cast<int64_t>(sub_amount);
            }
        }
    }
    
    return numbers;
}

void printResults(std::vector<uint64_t>& numbers, uint64_t target_sum) {
    
    uint64_t min_val = *std::min_element(numbers.begin(), numbers.end());
    uint64_t max_val = *std::max_element(numbers.begin(), numbers.end());

    std::sort(numbers.begin(), numbers.end());
    
    for (size_t i = 0; i < numbers.size(); ++i) {
        std::cout<<numbers[i]<<", ";
    }
    std::cout<<std::endl;
    
    uint64_t actual_sum = std::accumulate(numbers.begin(), numbers.end(), 0ULL);
    
}

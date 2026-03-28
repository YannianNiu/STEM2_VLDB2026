#include <cstdint>
#include <vector>
#include <random>
#include <cmath>
#include <numeric>
#include <iostream>

class ZipfianGenerator {
private:
    std::mt19937 gen;
    std::vector<double> weights;
    double exponent;

public:
    ZipfianGenerator(double exp = 1.5, unsigned seed = std::random_device{}()) 
        : gen(seed), exponent(exp) {}
    
    std::vector<uint64_t> generateConstrainedSum(int n, int m) {
        if (n > m || n <= 0 || m <= 0) {
            throw std::invalid_argument("error parameter: should be 0 < n <= m");
        }
        
        weights.resize(n);
        for (int i = 0; i < n; i++) {
            weights[i] = 1.0 / std::pow(i + 1, exponent);
        }
        
        double sum_weights = std::accumulate(weights.begin(), weights.end(), 0.0);
        for (double& w : weights) {
            w /= sum_weights;
        }
        
        std::vector<uint64_t> result(n, 1);
        int remaining = m - n;
        
        for (int i = 0; i < remaining; i++) {
            std::discrete_distribution<int> dist(weights.begin(), weights.end());
            int idx = dist(gen);
            result[idx]++;
        }
        
        return result;
    }
};

std::vector<uint64_t> generateZipfian(int n, int m, double exponent = 1.0) {
    ZipfianGenerator gen(exponent);
    return gen.generateConstrainedSum(n, m);
}


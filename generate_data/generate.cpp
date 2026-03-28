
#include "generateZipfian.h"
#include "generateNormal.h"
#include "generateUniform.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>

using namespace std;

int main() {
    //auto result = generateUniform(pow(2, 20), pow(2, 9));
    //auto result = generateZipfian(pow(2, 5), pow(2, 16), 1.5);
    auto result = generateNormalDistributionWithSum(pow(2, 5), pow(2, 16));
    
    sort(result.begin(), result.end());
    for (uint64_t num: result) {
        cout<<num<<", ";
    }
    cout<<endl;
    return 0;
}




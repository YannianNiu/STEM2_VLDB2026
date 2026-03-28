#include "../STEM/STEM_data.h"
#include "../data.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

class CSVProcessor {
public:
  std::unordered_map<uint64_t, uint32_t> dataMap;

  std::vector<std::string> split(const std::string &str, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;

    for (size_t i = 0; i < str.length(); ++i) {
      char c = str[i];

      if (c == '"') {
        inQuotes = !inQuotes;
      } else if (c == delimiter && !inQuotes) {
        tokens.push_back(token);
        token.clear();
      } else {
        token += c;
      }
    }
    tokens.push_back(token);

    return tokens;
  }

  std::string trim(const std::string &str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos)
      return "";

    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
  }

  bool processCSV(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
      std::cerr << "error: cannot open the file " << filename << std::endl;
      return false;
    }

    std::string line;
    int lineNumber = 0;
    bool isFirstLine = true;

    while (std::getline(file, line)) {
      lineNumber++;

      if (line.empty())
        continue;

      // Skip the header row (first row)
      if (isFirstLine) {
        std::cout << "Skip the header row: " << line << std::endl;
        isFirstLine = false;
        continue;
      }

      try {
        std::vector<std::string> fields = split(line, ',');

        if (fields.size() < 6) {
          std::cerr << "Warning: row " << lineNumber
                    << " don't have enough column, skip this row" << std::endl;
          continue;
        }

        // Extract and process the ID (column 1, index 0)
        std::string idStr = trim(fields[0]);
        uint64_t id = std::stoull(idStr);

        // Retrieve and process amount (column 6, index 5)
        std::string amountStr = trim(fields[5]);

        // Check if it is empty or contains non-numeric characters
        if (amountStr.empty()) {
          std::cerr << "Waining: the 6th column of the line " << lineNumber
                    << " is empty, skip this row" << std::endl;
          continue;
        }

        std::replace(amountStr.begin(), amountStr.end(), ',', '.');

        if (amountStr.front() == '"' && amountStr.back() == '"') {
          amountStr = amountStr.substr(1, amountStr.length() - 2);
        }

        double amount;
        try {
          amount = std::stod(amountStr);
        } catch (const std::invalid_argument &e) {
          std::cerr << "error: the 6th column of the row " << lineNumber << " ["
                    << amountStr << "] is not a valid number, skip this row"
                    << std::endl;
          continue;
        } catch (const std::out_of_range &e) {
          std::cerr << "error: the 6th column of the row " << lineNumber << " ["
                    << amountStr << "] is out of the range, skip this row"
                    << std::endl;
          continue;
        }

        uint32_t amountInt = static_cast<uint32_t>(std::round(amount));

        // store in map
        dataMap[id] = amountInt;

      } catch (const std::exception &e) {
        std::cerr << "error: rwo " << lineNumber
                  << " has a invalid data format: " << e.what() << std::endl;
        continue;
      }
    }

    file.close();
    std::cout << "successfully process " << dataMap.size() << " row"
              << std::endl;
    return true;
  }

  const std::unordered_map<uint64_t, uint32_t> &getData() const {
    return dataMap;
  }

  bool getAmount(uint64_t id, uint32_t &amount) const {
    auto it = dataMap.find(id);
    if (it != dataMap.end()) {
      amount = it->second;
      return true;
    }
    return false;
  }

  size_t size() const { return dataMap.size(); }

  // Find the ID and value corresponding to the maximum value
  bool getMaxValueEntry(uint64_t &maxId, uint32_t &maxValue) const {
    if (dataMap.empty()) {
      return false;
    }

    auto maxIt = dataMap.begin();
    for (auto it = dataMap.begin(); it != dataMap.end(); ++it) {
      if (it->second > maxIt->second) {
        maxIt = it;
      }
    }

    maxId = maxIt->first;
    maxValue = maxIt->second;
    return true;
  }

  // Find the ID and value corresponding to the minimum value
  bool getMinValueEntry(uint64_t &minId, uint32_t &minValue) const {
    if (dataMap.empty()) {
      return false;
    }

    auto minIt = dataMap.begin();
    for (auto it = dataMap.begin(); it != dataMap.end(); ++it) {
      if (it->second < minIt->second) {
        minIt = it;
      }
    }

    minId = minIt->first;
    minValue = minIt->second;
    return true;
  }
};

int main() {
  CSVProcessor processor;
  std::string filename = "../real_data/credit.csv";
  std::cout << "Processing csv file: " << filename << std::endl;
  if (processor.processCSV(filename)) {
    std::cout << "File processing complete!" << std::endl;
    std::cout << "totally has " << processor.size() << " items" << std::endl;

  } else {
    std::cerr << "File processing fail!" << std::endl;
    return 1;
  }

  int minVal = std::numeric_limits<uint32_t>::max();
  int maxVal = std::numeric_limits<uint32_t>::min();

  for (const auto &pair : processor.dataMap) {
    if (pair.second < minVal)
      minVal = pair.second;
    if (pair.second > maxVal)
      maxVal = pair.second;
  }

  std::cout << "Min value: " << minVal << "\n";
  std::cout << "Max value: " << maxVal << "\n";

  int size = 530;
  std::vector<uint64_t> setSize(size, 0);

  std::unordered_map<uint32_t, std::vector<uint64_t>> data;
  for (auto it = processor.dataMap.begin(); it != processor.dataMap.end();
       ++it) {
    int value = it->second / 5;
    if (value > size - 1)
      data[size - 1].push_back(it->first);
    else
      data[value].push_back(it->first);
  }

  for (auto it = data.begin(); it != data.end();) {
    if (it->second.size() == 0) {
      it = data.erase(it);
    } else {
      ++it;
    }
  }

  cout << data.size() << endl;

  int minSize = std::numeric_limits<uint32_t>::max();
  int maxSize = std::numeric_limits<uint32_t>::min();

  for (const auto &kv : data) {
    if (kv.second.size() < minSize)
      minSize = kv.second.size();
    if (kv.second.size() > maxSize)
      maxSize = kv.second.size();
    cout << kv.second.size();
    cout << ", ";
  }
  cout << endl;

  cout << "min set size: " << minSize << endl;
  cout << "max set size: " << maxSize << endl;

  size_t total_elements = 0;
  for (const auto &[key, vec] : data) {
    total_elements += vec.size();
  }
  std::cout << "Total number of values across all keys: " << total_elements
            << std::endl;

  vector<vector<uint64_t>> multi_set(data.size());

  int start = 0;
  for (auto it = data.begin(); it != data.end(); ++it) {
    multi_set[start] = it->second;
    start++;
  }

  total_elements = 0;
  for (const auto &vec : multi_set) {
    total_elements += vec.size();
  }
  std::cout << "Total number of values across all keys: " << total_elements
            << std::endl;

  vector<int> indexes;
  for (int i = 0; i < multi_set.size(); i++) {
    indexes.push_back(i);
  }

  vector<vector<uint64_t>> multi_set_copy = multi_set;

  STEM_Control<uint64_t, uint32_t> stem_control(multi_set.size(),
                                                multi_set_copy, indexes);
  stem_control.treeRoot =
      stem_control.buildPartitionTree(multi_set_copy, indexes);
  cout << "build partion tree successful" << endl;
  stem_control.buildSTEM(multi_set_copy);
  stem_control.createMap();
  STEM_Data<uint64_t, uint32_t> stem_data(stem_control);
  stem_data.buildDataPlane();


  int c = 0;
  for (int i = 0; i < multi_set.size(); i++) {
    int count = 0;
    for (uint64_t key : multi_set[i]) {
      int results = stem_data.query(key);
      if (results == i) {
        count++;
      }
    }
    printf("Set [%2d] | Size: %6zu | Found: %6d\n", i, multi_set[i].size(), count);
    if (count == multi_set[i].size()) {
      c++;
      printf("Set [%2d] achieve 100%% accuracy!\n", i);
    }
  }
  if (c == multi_set.size())
    cout << "Achieve 100% accuracy!" << endl;

  vector<uint64_t> samples;
  samples.reserve(total_elements);
  std::random_device rd;
  std::mt19937_64 gen(rd());
  std::uniform_int_distribution<uint64_t> dis(0, total_elements - 1);

  for (int i = 0; i < total_elements; ++i) {
    samples.push_back(dis(gen));
  }

  unsigned long s = clock();

  for (uint64_t key : samples) {
    int results = stem_data.query(key);
  }

  double update_diff = (clock() - s) / double(CLOCKS_PER_SEC);
  cout << "Time usage: " << update_diff << endl;
  cout << "Lookup throughput: "
       << ((double)(total_elements) / update_diff) / 1000000 << " Mps" << endl;

  uint64_t mem = 0;
  for (auto &dataDASS : stem_data.dataXBSS_Set) {
    mem += dataDASS.getMemoryCost();
  }

  cout << "bits per key: " << float(mem * 8) / total_elements << endl;
  return 0;
}
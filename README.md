# STEM²: Fast and Space-Efficient Multi-Set Membership Queries

> Source code for the research paper *"STEM²: A Fast and Space-Efficient Data Structure for Exact Multi-Set Membership Queries"*, submitted to **VLDB 2026**.

**STEM²** (Set Tree for Exact Multi-set Membership Queries) is a fast, space-efficient data structure that achieves **100% query accuracy** and supports **dynamic key updates** for multi-set membership queries.

---

## 📁 Repository Contents

This repository includes C++ implementations of STEM² and several state-of-the-art baselines:

| Implementation | Description |
|---|---|
| **STEM²** | Our proposed method |
| **BhBF** | $B_h$ sequence-based Bloom Filter |
| **Coloring Embedder** | — |
| **Ludo** | — |
| **MCF** | Marked Cuckoo Filter |
| **SF** | Shifting Filter |
| **TMSQ_DASS** | DASS incorporated into a tree-based multi-set query framework |
| **TMSQ_FC** | Filter Cascade incorporated into a tree-based multi-set query framework |

All implementations can be compiled with a single command and benchmarked for **throughput** and **memory cost**.

---

## 🔧 Build & Run

### Compile
```bash
sudo make
```

### Run
```bash
sudo ./test_stem       # Throughput and memory overhead of STEM²
sudo ./test_ludo       # Throughput and memory overhead of Ludo
# Other binaries follow the same naming convention
```

---

## 📊 Evaluation

### 3.1 Different Distributions

> 📂 The evaluation code for this section is located in the `test/` folder.

`data.h` contains dataset configurations generated under three distribution rules. The naming convention is:
```
<distribution>_<log2(subsets)>_<log2(total_keys)>
```

**Examples:**

| Dataset name | Subsets | Total keys | Distribution |
|---|---|---|---|
| `Zipfian_5_20` | 2⁵ | 2²⁰ | Zipfian |
| `normal_3_24` | 2³ | 2²⁴ | Normal |
| `uniform_5_18` | 2⁵ | 2¹⁸ | Uniform |

You can replace this parameter in the code to benchmark across different distributions and dataset sizes.

### 3.2 Update Efficiency

> 📂 The evaluation code for this section is located in the `test_update/` folder.

Dynamic update tests cover **key insertion** and **key migration** for STEM², Ludo, and Coloring Embedder (CE):
```bash
sudo ./test_stem_insert      # Key insertion for STEM²
sudo ./test_color_migrate    # Key migration for Coloring Embedder
# Other binaries follow the same naming convention
```

### 3.3 BGS vs. FGS Strategy

> 📂 The evaluation code for this section is located in the `test_fgs/` folder.

STEM² defaults to the **BGS** strategy. To evaluate the **FGS** strategy instead:
```bash
sudo ./test_stem_fgs
```

### 3.4 Real Dataset Evaluation

> 📂 The evaluation code for this section is located in the `test_realdata/` folder.

```bash
cd run_test
sudo ./test_stem_real1    # STEM² on the first real dataset
# Other binaries follow the same naming convention
```
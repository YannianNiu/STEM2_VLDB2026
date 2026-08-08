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

## 🔧 Build

### Compile
```bash
sudo make
```

---

## 📊 Evaluation

### 3.1 Query Throughput and Memory Overhead

> 📂 The evaluation codes for this section are located in the `test/` folder and the executable files are located in the `run_test/` folder.
```bash
cd run_test
sudo ./test_stem       # Throughput and memory overhead evaluation of STEM²
sudo ./test_ludo       # Throughput and memory overhead evaluation of Ludo
# Other binaries follow the same naming convention
```

`data.h` contains dataset configurations generated under three distribution rules (Zipfian, normal and uniform distribution). The naming convention is:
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

> 📂 The evaluation codes for this section are located in the `test_update/` folder and the executable file are located in the `run_test/` folder.

Dynamic update tests cover **key insertion** and **key migration** for STEM², Ludo, and Coloring Embedder (CE):
```bash
cd run_test
sudo ./test_stem_insert      # Key insertion evaluation for STEM²
sudo ./test_color_migrate    # Key migration evaluation for Coloring Embedder
# Other binaries follow the same naming convention
```

### 3.3 BGS vs. FGS Strategy

> 📂 The evaluation codes for this section are located in the `test_fgs/` folder and the executable files are located in the `run_test/` folder.

STEM² defaults to the **BGS** strategy. To evaluate the **FGS** strategy instead:
```bash
cd run_test
sudo ./test_stem_fgs            # Throughput and memory overhead evaluation of STEM² with FGS strategy
sudo ./test_stem_fgs_insert     # Key insertion evaluation of STEM² with FGS strategy
sudo ./test_stem_fgs_migrate    # Key migration evaluation of STEM² with FGS strategy
```

### 3.4 Real Dataset Evaluation

> 📂 The evaluation codes for this section are located in the `test_realdata/` folder and the executable files are located in the `run_test/` folder. Since the real datasets are quite large and it cannot be uploaded directly to GitHub, we share the them via Google Drive. Please download the datasets and place it in the `real_data/` folder before running this evaluation. Dataset Link: https://drive.google.com/drive/folders/14w1ruquuLanGFIGfUoFKPrOJQJ_LADDO?usp=drive_link

```bash
cd run_test
sudo ./test_stem_real1    # Evaluation of STEM² on the real dataset 1
sudo ./test_sf_real2      # Evaluation of Shifting Filter on the real dataset 2
# Other binaries follow the same naming convention
```

## ⚠️ Fair Comparison Claim

We emphasize that the comparisons between STEM² and all baselines are conducted fairly. Specifically, all methods employ the same hash function, and we ensure that the synthetic datasets are generated using an identical procedure across STEM² and all baselines.

---

## 👥 Authors

- **Yannian Niu** — [yannian.niu@uconn.edu](mailto:yannian.niu@uconn.edu)
- **Song Han** — [song.han@uconn.edu](mailto:song.han@uconn.edu)
- **Minmei Wang** — [minmei.wang@uconn.edu](mailto:minmei.wang@uconn.edu) (*corresponding author*)

---

## 📖 Citation

If you find this work useful, please cite:

```bibtex
@article{stem2,
  title={STEM2: A Fast and Space-efficient Data Structure for Exact Multi-Set Membership Queries},
  author={Niu, Yannian and Han, Song and Wang, Minmei},
  journal={Proceedings of the VLDB Endowment},
  volume={19},
  number={9},
  year={2026},
  publisher={VLDB Endowment}
}
```
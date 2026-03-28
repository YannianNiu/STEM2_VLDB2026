CFLAGS= -std=c++17 -O3 -DNDEBUG
SIMDFLAGS = -msse2 -mssse3 -msse4.1 -msse4.2 -mavx -mavx2 -march=native
CXX ?= g++
CC ?= gcc
OBJS = $(BUILD_DIR)/farmhash.o $(BUILD_DIR)/common.o $(BUILD_DIR)/helpers.o \
       $(BUILD_DIR)/input_types.o $(BUILD_DIR)/hashutil.o

LDFLAGS = -lssl -lcrypto

BUILD_DIR = build
TEST_DIR = test
TEST_UPDATE_DIR = test_update
TEST_REAL_DIR = test_realdata
TEST_FGS_DIR = test_fgs
RUN_TEST_DIR = run_test

SUBDIRS = utils

all: subdirs test_stem test_bhbf test_ludo test_mcf test_sf test_color test_tmsqdass test_tmsqfc \
	test_stem_insert test_stem_migrate test_color_insert test_color_migrate test_ludo_insert test_ludo_migrate \
	test_stem_real1 test_stem_real2 test_bhbf_real1 test_bhbf_real2 test_ludo_real1 test_ludo_real2 \
	test_mcf_real1 test_mcf_real2 test_sf_real1 test_sf_real2 test_color_real1 test_color_real2 \
	test_tmsqdass_real1 test_tmsqdass_real2 test_tmsqfc_real1 test_tmsqfc_real2 \
	test_stem_fgs test_stem_fgs_insert test_stem_fgs_migrate

test_stem: $(TEST_DIR)/test_stem.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem $(TEST_DIR)/test_stem.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_bhbf: $(TEST_DIR)/test_bhbf.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_bhbf $(TEST_DIR)/test_bhbf.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_ludo: $(TEST_DIR)/test_ludo.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_ludo $(TEST_DIR)/test_ludo.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_mcf: $(TEST_DIR)/test_mcf.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_mcf $(TEST_DIR)/test_mcf.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_sf: $(TEST_DIR)/test_sf.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_sf $(TEST_DIR)/test_sf.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_color: $(TEST_DIR)/test_color.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_color $(TEST_DIR)/test_color.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_tmsqdass: $(TEST_DIR)/test_tmsqdass.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_tmsqdass $(TEST_DIR)/test_tmsqdass.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_tmsqfc: $(TEST_DIR)/test_tmsqfc.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_tmsqfc $(TEST_DIR)/test_tmsqfc.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_insert: $(TEST_UPDATE_DIR)/test_stem_insert.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_insert $(TEST_UPDATE_DIR)/test_stem_insert.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_migrate: $(TEST_UPDATE_DIR)/test_stem_migrate.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_migrate $(TEST_UPDATE_DIR)/test_stem_migrate.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_color_insert: $(TEST_UPDATE_DIR)/test_color_insert.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_color_insert $(TEST_UPDATE_DIR)/test_color_insert.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_color_migrate: $(TEST_UPDATE_DIR)/test_color_migrate.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_color_migrate $(TEST_UPDATE_DIR)/test_color_migrate.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_ludo_insert: $(TEST_UPDATE_DIR)/test_ludo_insert.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_ludo_insert $(TEST_UPDATE_DIR)/test_ludo_insert.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_ludo_migrate: $(TEST_UPDATE_DIR)/test_ludo_migrate.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_ludo_migrate $(TEST_UPDATE_DIR)/test_ludo_migrate.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_real1: $(TEST_REAL_DIR)/test_stem_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_real1 $(TEST_REAL_DIR)/test_stem_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_real2: $(TEST_REAL_DIR)/test_stem_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_real2 $(TEST_REAL_DIR)/test_stem_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_ludo_real1: $(TEST_REAL_DIR)/test_ludo_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_ludo_real1 $(TEST_REAL_DIR)/test_ludo_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_ludo_real2: $(TEST_REAL_DIR)/test_ludo_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_ludo_real2 $(TEST_REAL_DIR)/test_ludo_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_mcf_real1: $(TEST_REAL_DIR)/test_mcf_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_mcf_real1 $(TEST_REAL_DIR)/test_mcf_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_mcf_real2: $(TEST_REAL_DIR)/test_mcf_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_mcf_real2 $(TEST_REAL_DIR)/test_mcf_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)


test_sf_real1: $(TEST_REAL_DIR)/test_sf_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_sf_real1 $(TEST_REAL_DIR)/test_sf_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_sf_real2: $(TEST_REAL_DIR)/test_sf_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_sf_real2 $(TEST_REAL_DIR)/test_sf_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)


test_tmsqdass_real1: $(TEST_REAL_DIR)/test_tmsqdass_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_tmsqdass_real1 $(TEST_REAL_DIR)/test_tmsqdass_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_tmsqdass_real2: $(TEST_REAL_DIR)/test_tmsqdass_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_tmsqdass_real2 $(TEST_REAL_DIR)/test_tmsqdass_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)


test_tmsqfc_real1: $(TEST_REAL_DIR)/test_tmsqfc_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_tmsqfc_real1 $(TEST_REAL_DIR)/test_tmsqfc_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_tmsqfc_real2: $(TEST_REAL_DIR)/test_tmsqfc_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_tmsqfc_real2 $(TEST_REAL_DIR)/test_tmsqfc_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)


test_color_real1: $(TEST_REAL_DIR)/test_color_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_color_real1 $(TEST_REAL_DIR)/test_color_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_color_real2: $(TEST_REAL_DIR)/test_color_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_color_real2 $(TEST_REAL_DIR)/test_color_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_bhbf_real1: $(TEST_REAL_DIR)/test_bhbf_real1.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_bhbf_real1 $(TEST_REAL_DIR)/test_bhbf_real1.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_bhbf_real2: $(TEST_REAL_DIR)/test_bhbf_real2.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_bhbf_real2 $(TEST_REAL_DIR)/test_bhbf_real2.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_fgs: $(TEST_FGS_DIR)/test_stem_fgs.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_fgs $(TEST_FGS_DIR)/test_stem_fgs.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_fgs_insert: $(TEST_FGS_DIR)/test_stem_fgs_insert.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_fgs_insert $(TEST_FGS_DIR)/test_stem_fgs_insert.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)

test_stem_fgs_migrate: $(TEST_FGS_DIR)/test_stem_fgs_migrate.cpp $(OBJS) | $(RUN_TEST_DIR)
	$(CXX) -Ofast -o $(RUN_TEST_DIR)/test_stem_fgs_migrate $(TEST_FGS_DIR)/test_stem_fgs_migrate.cpp $(OBJS) $(CFLAGS) $(SIMDFLAGS) $(LDFLAGS)


$(RUN_TEST_DIR):
	mkdir -p $(RUN_TEST_DIR)

RECURSIVE_MAKE = @for subdir in $(SUBDIRS); \
    do \
    echo "making in $$subdir"; \
    ( cd $$subdir && $(MAKE) all -f Makefile) || exit 1; \
    done

RECURSIVE_CLEAN = @for subdir in $(SUBDIRS); \
    do \
    echo "cleaning in $$subdir"; \
    ( cd $$subdir && $(MAKE) clean -f Makefile) || exit 1; \
    done

subdirs:
	$(RECURSIVE_MAKE)

dclean:
	$(RECURSIVE_CLEAN)

clean: dclean
	rm -rf $(OBJS) $(RUN_TEST_DIR)/test_stem
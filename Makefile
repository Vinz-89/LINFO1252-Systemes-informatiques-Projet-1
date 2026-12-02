# Makefile généré en grande partie par ia pour nous facilité la vie


CC = gcc
CFLAGS = -Wall -Wextra -O0 -pthread
LDFLAGS = -pthread

BUILD_DIR = build
RESULTS_DIR = results
PLOTS_DIR = $(RESULTS_DIR)/plots

# Sources : Partie 1
P1_DIR = src/part1
P1_BINS = $(BUILD_DIR)/philosophes \
           $(BUILD_DIR)/producer_consumer \
           $(BUILD_DIR)/reader_writer

# Sources : Partie 2
P2_DIR = src/part2
TAS_DIR = $(P2_DIR)/tas
TATAS_DIR = $(P2_DIR)/tatas

P2_BINS = $(BUILD_DIR)/compare_lock \
           $(BUILD_DIR)/philosophes_tas \
           $(BUILD_DIR)/producer_consumer_tas \
           $(BUILD_DIR)/reader_writer_tas \
           $(BUILD_DIR)/philosophes_tatas \
           $(BUILD_DIR)/producer_consumer_tatas \
           $(BUILD_DIR)/reader_writer_tatas

ALL_BINS = $(P1_BINS) $(P2_BINS)

.PHONY: all test plots clean

all: $(ALL_BINS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(RESULTS_DIR) $(PLOTS_DIR):
	mkdir -p $(PLOTS_DIR)

# --- Partie 1 ---
$(BUILD_DIR)/philosophes: $(P1_DIR)/philosophes.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(P1_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/producer_consumer: $(P1_DIR)/producer_consumer.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(P1_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/reader_writer: $(P1_DIR)/reader_writer.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(P1_DIR) $< -o $@ $(LDFLAGS)

# --- Partie 2 : TAS & comparatif ---
$(BUILD_DIR)/compare_lock: $(P2_DIR)/compare_lock.c $(TAS_DIR)/tas.h $(TATAS_DIR)/tatas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(P2_DIR) -I$(TAS_DIR) -I$(TATAS_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/philosophes_tas: $(TAS_DIR)/philosophes_tas.c $(TAS_DIR)/tas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(TAS_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/producer_consumer_tas: $(TAS_DIR)/producer_consumer_tas.c $(TAS_DIR)/tas.h $(TAS_DIR)/sem_tas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(TAS_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/reader_writer_tas: $(TAS_DIR)/reader_writer_tas.c $(TAS_DIR)/tas.h $(TAS_DIR)/sem_tas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(TAS_DIR) $< -o $@ $(LDFLAGS)

# --- Partie 2 : TATAS ---
$(BUILD_DIR)/philosophes_tatas: $(TATAS_DIR)/philosophes_tatas.c $(TATAS_DIR)/tatas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(TATAS_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/producer_consumer_tatas: $(TATAS_DIR)/producer_consumer_tatas.c $(TATAS_DIR)/tatas.h $(TATAS_DIR)/sem_tatas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(TATAS_DIR) $< -o $@ $(LDFLAGS)

$(BUILD_DIR)/reader_writer_tatas: $(TATAS_DIR)/reader_writer_tatas.c $(TATAS_DIR)/tatas.h $(TATAS_DIR)/sem_tatas.h | $(BUILD_DIR)
	$(CC) $(CFLAGS) -I$(TATAS_DIR) $< -o $@ $(LDFLAGS)

# Lance l'ensemble des expériences et génère les graphiques
test: all $(RESULTS_DIR) $(PLOTS_DIR)
	@if [ -x ./experiments.sh ]; then \
		BUILD_DIR=$(abspath $(BUILD_DIR)) RESULTS_DIR=$(abspath $(RESULTS_DIR)) ./experiments.sh; \
	else \
		BUILD_DIR=$(abspath $(BUILD_DIR)) RESULTS_DIR=$(abspath $(RESULTS_DIR)) bash $(P2_DIR)/benchmark_compare_lock.sh; \
	fi
	@if [ -f graphes/generate_plot.py ]; then \
		python3 graphes/generate_plot.py --results-dir $(RESULTS_DIR) --out-dir $(PLOTS_DIR) || python3 graphes/generate_plot.py; \
	fi

clean:
	rm -rf $(BUILD_DIR) $(RESULTS_DIR)

# ============================================================
# Verilator 5.x + uvm-verilator build infrastructure for the
# lowRISC core_ibex UVM environment (exp/uvm-verilator-port).
#
# This directory adds the wrapper artifacts around the env:
#   - generated file list out/<CFG>/ibex_dv_verilator.f
#     (envsubst of the original ibex_dv.f, date.c dropped in
#     favour of date_shim.cc - C linkage under the C++ compiler)
#   - cosim_stub.cc  (DPI stub; the real Spike cosim needs the
#     patched vendor/riscv-isa-sim and is out of scope for now)
#   - date_shim.cc   (C-linkage get_unix_timestamp)
#   - sw/build/<TEST>/test.bin (directed test, built with CROSS_PREFIX)
#
# Tool-specific source adaptations required by this port live in the
# env files themselves, guarded by `ifdef VERILATOR where they would
# change commercial-simulator behavior; each one is recorded in
# PORT_NOTES.md with the verbatim original error.
#
# Usage (machine-specific paths are passed on the command line):
#   make build VERILATOR=/usr/local/bin/verilator CFG=small
#   make run VERILATOR=/usr/local/bin/verilator CFG=small TEST=empty \
#     CROSS_PREFIX=<...>/bin/riscv-none-elf-
# ============================================================

SHELL := bash
MAKEFLAGS += --no-print-directory

# ------------------------------------------------------------
# Knobs
#   CFG       : ibex_configs.yaml entry (small|opentitan|maxperf...)
#   TEST      : directed_tests/<TEST> (empty|mcounteren_test|...)
#   RTL_TEST  : UVM test name (directed_testlist: core_ibex_base_test)
#   COSIM     : 0 = stub DPI (default), 1 = not wired yet (errors out)
# ------------------------------------------------------------
CFG          ?= small
TEST         ?= empty
RTL_TEST     ?= core_ibex_base_test
COSIM        ?= 0
SEED         ?= 1
VERBOSITY    ?= UVM_LOW
SIGNATURE_ADDR ?= 8ffffffc
TEST_TIMEOUT_S ?= 300
SIM_PLUSARGS ?=

VERILATOR   ?= verilator
NUM_THREADS := $(shell nproc 2>/dev/null || echo 4)

# ------------------------------------------------------------
# Paths (all derived, nothing machine-specific)
# ------------------------------------------------------------
IBEX_ROOT      := $(abspath ../../../)
PRJ_DIR        := $(IBEX_ROOT)
LOWRISC_IP_DIR := $(IBEX_ROOT)/vendor/lowrisc_ip
CORE_IBEX      := $(IBEX_ROOT)/dv/uvm/core_ibex
UVM_DIR        ?= $(abspath ../uvm-verilator)
UVM_DPI_SRC    := $(UVM_DIR)/src/dpi/uvm_dpi.cc

OUT_DIR   := $(CURDIR)/out/$(CFG)
TRACE     ?= 0
TRACE_FLAGS :=
ifeq ($(TRACE),1)
  TRACE_FLAGS := --trace
  OBJ_DIR   := $(OUT_DIR)/obj_dir_trace
else
  OBJ_DIR   := $(OUT_DIR)/obj_dir
endif
LOG_DIR   := $(CURDIR)/logs/$(CFG)
SW_DIR    := $(CURDIR)/sw/build/$(TEST)
FILELIST  := $(OUT_DIR)/ibex_dv_verilator.f

TB_TOP := core_ibex_tb_top
BIN    := $(OBJ_DIR)/V$(TB_TOP)

LOG      := $(LOG_DIR)/$(TEST).$(SEED).log
TEST_BIN := $(SW_DIR)/test.bin
TEST_ASM := $(CORE_IBEX)/directed_tests/$(TEST)/$(TEST).S

# ------------------------------------------------------------
# ISA config: reuse the upstream util/ibex_config.py. Its vcs_opts
# output is split: +define+IBEX_CFG_* tokens go to the simulator
# as-is; -pvalue+NAME=VAL (VCS-only top-parameter override) is
# translated to -GNAME=VAL (both override core_ibex_tb_top
# parameters only).
# ------------------------------------------------------------
CFG_OPTS    := $(shell python3 $(IBEX_ROOT)/util/ibex_config.py \
                 --config_filename $(IBEX_ROOT)/ibex_configs.yaml \
                 $(CFG) vcs_opts --string_define_prefix IBEX_CFG_)
CFG_DEFINES := $(filter +define+%,$(CFG_OPTS))
CFG_PVALUES := $(patsubst -pvalue+%,%,$(filter -pvalue+%,$(CFG_OPTS)))
CFG_G       := $(addprefix -G,$(CFG_PVALUES))

# ------------------------------------------------------------
# Toolchain for the directed-test build (passed explicitly)
# ------------------------------------------------------------
CROSS_PREFIX ?= riscv-none-elf-
# _zicsr: modern binutils (gcc >= 12) require the explicit extension for
# CSR instructions; the ibex HW config is unaffected (rv32imc implies it)
SW_ISA ?= rv32imc_zicsr
SW_ABI ?= ilp32

# ------------------------------------------------------------
# Cosim DPI sources: stub by default (see cosim_stub.cc header)
# ------------------------------------------------------------
ifeq ($(COSIM),1)
  $(error COSIM=1 (real Spike cosim, dv/cosim/spike_cosim.cc against the \
    patched vendor/riscv-isa-sim) is not wired in this port yet - see PORT_NOTES.md)
endif
DPI_SRCS := $(CURDIR)/cosim_stub.cc $(CURDIR)/date_shim.cc

# ------------------------------------------------------------
# Lint waivers (each waiver is recorded in PORT_NOTES.md; they
# never mask functional checks - the verdict comes from the UVM log)
# ------------------------------------------------------------
WAIVER_FLAGS := -Wno-fatal
EXTRA_VFLAGS ?=
ERROR_LIMIT  ?= 200

CFG_STRING := CFG=$(CFG) TEST=$(TEST) RTL_TEST=$(RTL_TEST) SEED=$(SEED) COSIM=$(COSIM)

.PHONY: all build run sw clean distclean list help filelist uvm_download

all: run

# UVM library: local copy of https://github.com/chipsalliance/uvm-verilator
# (copied from the SCR1 env, NOT commit-pinned - same convention). If the
# directory is missing, clone it:
UVM_REPO := https://github.com/chipsalliance/uvm-verilator.git
uvm_download:
	@if [ ! -d "$(UVM_DIR)" ]; then \
		echo ">>> [uvm] Cloning uvm-verilator..."; \
		git clone --depth 1 $(UVM_REPO) $(UVM_DIR); \
	fi

# ------------------------------------------------------------
# Generated wrapper file list: envsubst of the ORIGINAL
# core_ibex/ibex_dv.f; date.c is dropped in favour of date_shim.cc
# (the C++ compiler would mangle its DPI symbol).
# ------------------------------------------------------------
filelist: $(FILELIST)

$(FILELIST): $(CORE_IBEX)/ibex_dv.f $(firstword $(MAKEFILE_LIST))
	@mkdir -p $(OUT_DIR)
	@echo ">>> [gen] ibex_dv_verilator.f (envsubst of ibex_dv.f, date.c dropped)"
	@sed -e 's|^//.*$$||' \
	       -e 's|$${PRJ_DIR}|$(PRJ_DIR)|g' \
	       -e 's|$${LOWRISC_IP_DIR}|$(LOWRISC_IP_DIR)|g' \
	       $(CORE_IBEX)/ibex_dv.f \
	  | grep -v 'common/date\.c' \
	  | grep -v '^[[:space:]]*$$' > $@

build: uvm_download $(BIN)

# ------------------------------------------------------------
# Directed tests may require rtl_params (directed_testlist.yaml, e.g.
# the riscv-tests config requires PMPEnable:1). Upstream FILTERS such
# tests out for mismatching IBEX_CONFIGs; this wrapper checks the
# combination up front (scripts/check_rtl_params.py) so a mismatch
# fails fast instead of trapping mid-run.
# ------------------------------------------------------------
.PHONY: check_params
check_params:
	@python3 $(CURDIR)/scripts/check_rtl_params.py \
		--ibex-root $(IBEX_ROOT) --cfg $(CFG) --test $(TEST)

# Config stamp: rewritten (triggering a rebuild) only when the
# effective knob/parameter set changes.
CFG_STAMP := $(OBJ_DIR)/.cfg_stamp
FULL_CFG_STRING := $(CFG_STRING) DEFINES=$(CFG_DEFINES) G=$(CFG_G) TRACE=$(TRACE)

$(CFG_STAMP): FORCE
	@mkdir -p $(OBJ_DIR)
	@echo "$(FULL_CFG_STRING)" > $@.tmp
	@if cmp -s $@.tmp $@ 2>/dev/null; then rm -f $@.tmp; else mv $@.tmp $@; fi

FORCE:

$(BIN): $(UVM_DPI_SRC) $(FILELIST) $(DPI_SRCS) $(CFG_STAMP) $(firstword $(MAKEFILE_LIST))
	@mkdir -p $(OUT_DIR) $(LOG_DIR)
	@test -d $(UVM_DIR) || { echo "ERROR: UVM_DIR=$(UVM_DIR) missing (copy of chipsalliance/uvm-verilator)"; exit 1; }
	@echo ">>> [build] $(CFG_STRING) jobs=$(NUM_THREADS) verilator=$$($(VERILATOR) --version)"
	$(VERILATOR) \
		--binary \
		--timing \
		--vpi \
		--timescale-override 1ns/10ps \
		--error-limit $(ERROR_LIMIT) \
		$(TRACE_FLAGS) \
		-j $(NUM_THREADS) \
		--top-module $(TB_TOP) \
		--Mdir $(OBJ_DIR) \
		-o V$(TB_TOP) \
		+define+DM_ADDR=1A11_0000 \
		+define+DM_ADDR_MASK=0000_0FFF \
		+define+BOOT_ADDR=8000_0000 \
		+define+DEBUG_MODE_HALT_ADDR=8000_0000 \
		+define+DEBUG_MODE_EXCEPTION_ADDR=8000_0008 \
		+incdir+$(UVM_DIR)/src \
		$(CFG_DEFINES) \
		$(CFG_G) \
		$(WAIVER_FLAGS) \
		$(EXTRA_VFLAGS) \
		-f $(CORE_IBEX)/ibex_dv_defines.f \
		$(CURDIR)/uvm_compat.svh \
		$(UVM_DIR)/src/uvm_pkg.sv \
		-f $(FILELIST) \
		$(DPI_SRCS) \
		$(UVM_DPI_SRC) \
		-CFLAGS "-std=c++17"

# ------------------------------------------------------------
# Directed test binary (directed_testlist.yaml 'riscv-tests'
# config flags; the toolchain prefix is passed on the command line)
# ------------------------------------------------------------
sw: $(TEST_BIN)

$(TEST_BIN): $(TEST_ASM) $(CORE_IBEX)/directed_tests/link.ld
	@mkdir -p $(SW_DIR)
	@echo ">>> [sw] building $(TEST) ($(CROSS_PREFIX)gcc -march=$(SW_ISA) -mabi=$(SW_ABI))"
	$(CROSS_PREFIX)gcc -march=$(SW_ISA) -mabi=$(SW_ABI) \
		-static -mcmodel=medany -fvisibility=hidden -nostdlib -nostartfiles \
		-I$(IBEX_ROOT)/vendor/riscv-test-env/ \
		-I$(IBEX_ROOT)/vendor/riscv-test-env/p/ \
		-I$(IBEX_ROOT)/vendor/riscv-tests/isa/macros/scalar/ \
		-I$(CORE_IBEX)/directed_tests \
		-T$(CORE_IBEX)/directed_tests/link.ld \
		-o $(SW_DIR)/test.o $(TEST_ASM)
	$(CROSS_PREFIX)objcopy -O binary $(SW_DIR)/test.o $(TEST_BIN)

# ------------------------------------------------------------
# Run (plusargs mirror scripts/run_rtl.py + yaml/rtl_simulation.yaml)
# Verdict: handshake PASS message + clean UVM_ERROR/UVM_FATAL count,
# printed as one full IBEXUVM_RESULT line.
# ------------------------------------------------------------
run: check_params build sw
	@mkdir -p $(LOG_DIR)
	@echo ">>> [run] $(CFG_STRING) bin=$(TEST_BIN)"
	-$(BIN) \
		+verilator+seed+$(SEED) \
		+UVM_TESTNAME=$(RTL_TEST) \
		+UVM_VERBOSITY=$(VERBOSITY) \
		+bin=$(TEST_BIN) \
		+signature_addr=$(SIGNATURE_ADDR) \
		+disable_cosim=1 \
		+test_timeout_s=$(TEST_TIMEOUT_S) \
		+ibex_tracer_file_base=$(LOG_DIR)/$(TEST).trace_core \
		+cosim_log_file=$(LOG_DIR)/$(TEST).cosim_trace.log \
		$(SIM_PLUSARGS) 2>&1 | tee $(LOG)
	@HANDSHAKE=$$(grep -c "Test done due to RISCV-DV handshake (payload=TEST_PASS)" $(LOG) || true); \
	UVM_ERR=$$(sed -n 's/^UVM_ERROR :\s*\([0-9]*\).*/\1/p' $(LOG) | tail -1); \
	UVM_FATAL=$$(sed -n 's/^UVM_FATAL :\s*\([0-9]*\).*/\1/p' $(LOG) | tail -1); \
	UVM_ERR=$${UVM_ERR:-NA}; UVM_FATAL=$${UVM_FATAL:-NA}; \
	if [ "$$HANDSHAKE" = "1" ] && [ "$$UVM_ERR" = "0" ] && [ "$$UVM_FATAL" = "0" ]; then \
		echo "IBEXUVM_RESULT: PASS ($(CFG_STRING) handshake=TEST_PASS UVM_ERROR=$$UVM_ERR UVM_FATAL=$$UVM_FATAL log=$(LOG))"; \
	else \
		echo "IBEXUVM_RESULT: FAIL ($(CFG_STRING) handshake=$$HANDSHAKE UVM_ERROR=$$UVM_ERR UVM_FATAL=$$UVM_FATAL log=$(LOG))"; \
		exit 1; \
	fi

clean:
	rm -rf $(CURDIR)/out $(CURDIR)/logs $(CURDIR)/sw/build

distclean: clean
	rm -rf $(UVM_DIR)

list:
	@echo "CFG_STRING : $(CFG_STRING)"
	@echo "IBEX_ROOT  : $(IBEX_ROOT)"
	@echo "CFG_DEFINES: $(CFG_DEFINES)"
	@echo "CFG_G      : $(CFG_G)"
	@echo "BIN        : $(BIN)"
	@echo "TEST_BIN   : $(TEST_BIN)"
	@echo "VERILATOR  : $$($(VERILATOR) --version)"

help:
	@echo "Verilator build wrapper for the core_ibex UVM env"
	@echo "  make build CFG=small            - elaborate+link the TB"
	@echo "  make run CFG=small TEST=empty CROSS_PREFIX=<riscv-none-elf->"
	@echo "  make sw TEST=<directed_test>    - build the test binary only"
	@echo "  make clean / distclean / list"

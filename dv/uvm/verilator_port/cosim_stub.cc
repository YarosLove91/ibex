// Stub implementation of the ibex cosimulation DPI surface.
//
// NEW FILE of the Verilator port (exp/uvm-verilator-port). The ibex
// environment sources are NOT modified: ibex_cosim_scoreboard always
// imports the DPI functions declared in dv/cosim/cosim_dpi.svh and
// dv/uvm/core_ibex/common/ibex_cosim_agent/spike_cosim_dpi.svh, so a
// linkable implementation must exist even when the real Spike-backed
// cosimulation (dv/cosim/spike_cosim.cc, requires the patched
// vendor/riscv-isa-sim) is out of scope.
//
// Semantics of this stub:
//   - spike_cosim_init() returns a non-null dummy handle (the scoreboard
//     uvm_fatal's on null),
//   - riscv_cosim_step() always reports "match",
//   - no errors are ever accumulated,
//   - tests are expected to run with +disable_cosim=1 (env_cfg
//     relax_cosim_check), i.e. the cosim channel performs NO checking.
// A one-line banner on stderr marks every run that uses the stub.
//
// Prototypes mirror dv/cosim/cosim_dpi.cc and spike_cosim_dpi.cc exactly
// (chandle <-> void*, packed vectors <-> svBitVecVal*).

#include <svdpi.h>

#include <cstdio>

namespace {

int g_stub_dummy_handle;
bool g_banner_printed;

void PrintBannerOnce() {
  if (!g_banner_printed) {
    g_banner_printed = true;
    std::fprintf(stderr,
                 "[cosim_stub] SPIKE cosim DPI stub active: step() always "
                 "matches, no checking is performed.\n");
  }
}

}  // namespace

extern "C" {

void *spike_cosim_init(const char *isa_string, svBitVecVal *start_pc,
                       svBitVecVal *start_mtvec, const char *log_file_path_cstr,
                       svBitVecVal *pmp_num_regions,
                       svBitVecVal *pmp_granularity,
                       svBitVecVal *mhpm_counter_num, svBit secure_ibex,
                       svBit icache, svBitVecVal *dm_start_addr,
                       svBitVecVal *dm_end_addr) {
  (void)isa_string;
  (void)start_pc;
  (void)start_mtvec;
  (void)log_file_path_cstr;
  (void)pmp_num_regions;
  (void)pmp_granularity;
  (void)mhpm_counter_num;
  (void)secure_ibex;
  (void)icache;
  (void)dm_start_addr;
  (void)dm_end_addr;
  PrintBannerOnce();
  return static_cast<void *>(&g_stub_dummy_handle);
}

void spike_cosim_release(void *cosim_handle) { (void)cosim_handle; }

int riscv_cosim_step(void *cosim_handle, const svBitVecVal *write_reg,
                     const svBitVecVal *write_reg_data, const svBitVecVal *pc,
                     svBit sync_trap, svBit suppress_reg_write) {
  (void)cosim_handle;
  (void)write_reg;
  (void)write_reg_data;
  (void)pc;
  (void)sync_trap;
  (void)suppress_reg_write;
  return 1;  // always "match"
}

void riscv_cosim_set_mip(void *cosim_handle, const svBitVecVal *pre_mip,
                         const svBitVecVal *post_mip) {
  (void)cosim_handle;
  (void)pre_mip;
  (void)post_mip;
}

void riscv_cosim_set_nmi(void *cosim_handle, svBit nmi) {
  (void)cosim_handle;
  (void)nmi;
}

void riscv_cosim_set_nmi_int(void *cosim_handle, svBit nmi_int) {
  (void)cosim_handle;
  (void)nmi_int;
}

void riscv_cosim_set_debug_req(void *cosim_handle, svBit debug_req) {
  (void)cosim_handle;
  (void)debug_req;
}

void riscv_cosim_set_mcycle(void *cosim_handle, svBitVecVal *mcycle) {
  (void)cosim_handle;
  (void)mcycle;
}

void riscv_cosim_set_csr(void *cosim_handle, const int csr_id,
                         const svBitVecVal *csr_val) {
  (void)cosim_handle;
  (void)csr_id;
  (void)csr_val;
}

void riscv_cosim_set_ic_scr_key_valid(void *cosim_handle, svBit valid) {
  (void)cosim_handle;
  (void)valid;
}

void riscv_cosim_notify_dside_access(void *cosim_handle, svBit store,
                                     svBitVecVal *addr, svBitVecVal *data,
                                     svBitVecVal *be, svBit error,
                                     svBit misaligned_first,
                                     svBit misaligned_second,
                                     svBit misaligned_first_saw_error,
                                     svBit m_mode_access) {
  (void)cosim_handle;
  (void)store;
  (void)addr;
  (void)data;
  (void)be;
  (void)error;
  (void)misaligned_first;
  (void)misaligned_second;
  (void)misaligned_first_saw_error;
  (void)m_mode_access;
}

int riscv_cosim_set_iside_error(void *cosim_handle, svBitVecVal *addr) {
  (void)cosim_handle;
  (void)addr;
  return 1;
}

int riscv_cosim_get_num_errors(void *cosim_handle) {
  (void)cosim_handle;
  return 0;
}

const char *riscv_cosim_get_error(void *cosim_handle, int index) {
  (void)cosim_handle;
  (void)index;
  return "";
}

void riscv_cosim_clear_errors(void *cosim_handle) { (void)cosim_handle; }

void riscv_cosim_write_mem_byte(void *cosim_handle, const svBitVecVal *addr,
                                const svBitVecVal *d) {
  (void)cosim_handle;
  (void)addr;
  (void)d;
}

unsigned int riscv_cosim_get_insn_cnt(void *cosim_handle) {
  (void)cosim_handle;
  return 0;
}

}  // extern "C"

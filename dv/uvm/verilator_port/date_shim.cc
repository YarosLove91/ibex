// C-linkage shim for the get_unix_timestamp() DPI import
// (dv/uvm/core_ibex/common/date_dpi.svh, used by core_ibex_base_test
// for the wall-clock timeout).
//
// NEW FILE of the Verilator port. The original implementation lives in
// dv/uvm/core_ibex/common/date.c and is NOT modified; it is simply not
// fed to Verilator, because Verilator passes every .c/.cc source to the
// C++ compiler and the resulting mangled symbol would not satisfy the
// extern "C" DPI import. This shim provides the identical symbol with
// C linkage; date.c stays out of the generated file list.

#include <ctime>

extern "C" long long get_unix_timestamp() {
  return static_cast<long long>(std::time(nullptr));
}

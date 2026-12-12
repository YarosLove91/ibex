// UVM-1.2 macro compatibility shim for the Verilator port (NEW FILE,
// exp/uvm-verilator-port). Compiled as the FIRST source file: Verilator
// keeps `define state across the sources of one invocation.
//
// The updated vendored lowrisc_ip (OpenTitan snapshot 1e06199738) uses the
// UVM-1.2 macro `m_uvm_get_type_name_func` (dv_base_reg_block.sv:7), which
// uvm-verilator (IEEE 1800.2) does not provide. Definition below mirrors
// the UVM-1.2 uvm_object_defines.svh semantics verbatim. Guarded with
// `ifndef so a future library that ships the macro wins.
// PORT_NOTES.md records this as blocker B11 / workaround W-B11.

`ifndef VERILATOR_PORT_UVM_COMPAT_SVH
`define VERILATOR_PORT_UVM_COMPAT_SVH

`ifndef m_uvm_get_type_name_func
`define m_uvm_get_type_name_func(T) \
  static function string type_name (); \
    return `"T`"; \
  endfunction : type_name \
  virtual function string get_type_name (); \
    return `"T`"; \
  endfunction
`endif

`endif  // VERILATOR_PORT_UVM_COMPAT_SVH

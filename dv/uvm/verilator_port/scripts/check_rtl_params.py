#!/usr/bin/env python3
"""rtl_params compatibility check for directed tests (Verilator port wrapper).

Mirrors the upstream filtering semantics of
dv/uvm/core_ibex/scripts/ibex_cmd.py:get_tests_for_config - a directed test
specifying rtl_params must only run on an ibex_configs.yaml configuration
whose parameter values satisfy them. Exits non-zero with a message when the
selected CFG cannot run the selected TEST (upstream would simply not list
the test for that config).

NEW FILE of the exp/uvm-verilator-port line; ibex sources are not modified.
"""

import argparse
import sys

import yaml


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument('--ibex-root', required=True)
    ap.add_argument('--cfg', required=True)
    ap.add_argument('--test', required=True)
    args = ap.parse_args()

    with open(f'{args.ibex_root}/ibex_configs.yaml', encoding='utf-8') as f:
        configs = yaml.safe_load(f)
    with open(f'{args.ibex_root}/dv/uvm/core_ibex/directed_tests/'
              'directed_testlist.yaml', encoding='utf-8') as f:
        testlist = yaml.safe_load(f)

    if args.cfg not in configs:
        print(f'ERROR: CFG {args.cfg} not in ibex_configs.yaml')
        return 2
    cfg_params = configs[args.cfg]

    cfgs_by_name = {c['config']: c for c in testlist
                    if 'config' in c and 'test' not in c}
    test = None
    for entry in testlist:
        if entry.get('test') == args.test:
            test = entry
            break
    if test is None:
        # riscv-dv tests are not described by the directed testlist; the
        # upstream filter for those lives in riscv_dv_extension/testlist.yaml
        # and is out of scope for this wrapper - accept and warn.
        print(f'WARNING: directed test {args.test!r} not found in '
              'directed_testlist.yaml; skipping rtl_params check')
        return 0

    merged = {}
    if 'config' in test and test['config'] in cfgs_by_name:
        merged.update(cfgs_by_name[test['config']].get('rtl_params') or {})
    merged.update(test.get('rtl_params') or {})

    for param, required in merged.items():
        if isinstance(required, (str, int)):
            required = [required]
        if param not in cfg_params:
            print(f'ERROR: rtl_params requires unknown parameter {param}')
            return 2
        if cfg_params[param] not in required:
            print(f'ERROR: test {args.test!r} requires rtl_params '
                  f'{param} in {required}, but CFG={args.cfg} has '
                  f'{cfg_params[param]!r} - upstream would reject this '
                  'test/config combination (pick a matching IBEX_CONFIG)')
            return 2
    return 0


if __name__ == '__main__':
    sys.exit(main())

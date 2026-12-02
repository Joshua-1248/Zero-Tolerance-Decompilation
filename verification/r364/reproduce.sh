#!/usr/bin/env bash
# Run from source root with your original ROM. No ROM is included.
set -euo pipefail
rom=$(realpath "$1"); logs=$(realpath -m "$2"); mkdir -p "$logs"
make -j2 build/test_r364_mixed_edges_{gcc,clang} >"$logs/build.log" 2>&1
bash verification/r364/run_cases.sh "$rom" "$logs"
python3 tools/r364_edge_sweep.py "$logs" build/native_game_r362_hooks.c >"$logs/observed_edges.json"
python3 -c 'import json,sys; r=json.load(open(sys.argv[1])); assert r["cases"]==96 and not r["missing"] and not r["failed"]' "$logs/observed_edges.json"
python3 tools/r364_observed_tail_audit.py build/native_game_r362_hooks.c "$logs/observed_edges.json" verification/r361/indirect_sites.json >"$logs/call_graph.json"

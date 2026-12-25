#!/bin/sh
# Stands in for `wasmtime` in ci/benchmark.mjs, so that hosts that are not WebAssembly run in the same benchmark:
# a .wasm goes to wasmtime with all the arguments, anything else is started itself, as a browser would.
for host; do :; done
case "$host" in
  *.wasm) exec wasmtime "$@" ;;
  *) exec "$host" chrome-extension://abc/ ;;
esac

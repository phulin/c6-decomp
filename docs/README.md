# XP2 research notes

For the current library, start with the [source tree](../README.md),
[build guide](../tools/reconstruction/README.md) and
[machine-code comparison](../tools/reconstruction/matching.md).

- [Function records](functions/) collect addresses, tests and observed behavior.
  [data/ports.tsv](../data/ports.tsv) identifies the source files and symbols
  checked by the current archive build.
- [Graph research](graph.md) covers the original binary, virtual dispatch,
  Lua entry points and the evidence used to decide scope.
- [Template notes](templates/) explain how shared source definitions
  represent multiple instantiations in XP2.

# Signal callbacks and collectors

The [address map](templates/signals/addresses.tsv) covers 530 scaffold entries
and 330 matching lambda call operators. Run `python3 tools/signal_assembly.py`
to check the pinned GNU objdump listings and emit the original owners,
normalized variants and exemplars under `target/templates/signals`.
The [digests](templates/signals/archetypes.tsv) cover the addresses,
signatures and normalized instructions. The general inline assembly audit
also checks these digests.

* 304 factories bind a pointer and 26 bind a reference. Each factory copies
  a receiver address and the two-word member pointer into a closure. The
  verifier pairs each ELF signature with its exact std::function constructor
  and lambda operator, and checks the receiver class against DWARF. The 25
  callback variants include virtual member lookup, argument copies and
  cleanup. The receiver must outlive calls through the binding.
* 185 invocation methods have 46 instruction variants. DWARF identifies six
  value returns and 179 void callbacks in Shared/Signals.h. Each invokes
  the callback before the collector and returns the collector's continuation
  flag. By-value parameters are passed on as lvalues, including the off-turn
  continuation. This preserves the native copy boundary.
* The 15 collector methods include three player policies in Player_Signals.h.
  First-valid keeps the earliest valid plot and visits later listeners.
  Vector concatenates the results in callback order. Off-turn accumulates
  whether any listener processed work and stops at PROCESSED_STOP.
  Boolean OR always continues. Dispatch copies reference results before
  the local collector dies.

The [tests](../tests/GameCore/Message/collectors.cpp) exercise representative
signatures and live signal subscriptions, including unwind paths. They do
not execute XP2. The simulator uses its PlotCoord, std::vector and the host
std::function implementation. Native container layout and allocator behavior
remain unverified. The separate player signal destructor at 0x2b4d1d0
retains its pending listing. DoTurn and YieldBonus still use callback storage
without a reconstructed collector.

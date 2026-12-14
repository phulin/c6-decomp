# Reconstructed Linux XP2 functions

Each row links a module-relative address in the pinned `libGameCore_XP2.so` to the C++ code that models it, a test and any limits. For example, [building completion](building_completion.tsv) traces the construction plot getter to `GameCore::City::BuildQueue::GetConstructionPlot` and the partial completion path to `GameCore::City::BuildQueue::CheckIfBuildingFinished`.

* **Implemented** means the identified behavior is present and unit tested. A function may call a supplied dependency. Some older reconstructions combine several native methods in one C++ function.
* **Partial** means some behavior or direct test coverage is missing. The final column describes the gap.

Count each address once. Combat and victory both model `IsDead` and `GetMaxDamage`. The same address can have different test references in those components. When records disagree, count the address as partial. Run this from the project root to count distinct addresses by status.

```sh
awk -F '\t' 'FNR > 1 && $1 ~ /^0x/ {
    if (status[$1] != "partial") status[$1] = $4
  }
  END {
    for (rva in status) count[status[rva]]++
    for (s in count) print s, count[s]
  }' docs/functions/*.tsv
```

The [inventory](../inventory.md) identifies functions relevant to simulation. Its evidence and the implementation records answer different questions. Neither unit tests nor an inventory match alone establish agreement with the original engine. See the [handoff](../../HANDOFF.md) for recorded and live comparisons.

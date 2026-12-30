---
name: msvc2015-match
description: Diagnose and fix Windows x64 VS2015 code generation differences in the XP2 reconstruction while preserving Linux Clang 6 matches. Use for near matches, inlining differences, object comparisons, or unexpected call and data references in the 2024 DLL.
---

# Matching XP2 with VS2015

Use the [XP2 workflow](../../../tools/xp2/README.md) and the unit keys in
[data/xp2/units.json](../../../data/xp2/units.json). The Windows comparison
target is the 2024 DLL. The older map helps with names and source ownership.
Linux DWARF can establish argument types, definitions and file boundaries even
when MSVC inlines the function.

## Keep the experiment small

Run from the checkout root. Substitute the actual unit name and source path.

~~~sh
python3 -B tools/xp2/xp2.py pch
python3 -B tools/xp2/xp2.py ub focus '^Player_Influence$'
python3 -B tools/xp2/xp2.py winfocus focus/Player_Influence.cpp.obj
python3 -B tools/xp2/xp2.py build_linux --unit Player_Influence
python3 -B tools/xp2/xp2.py linmatch Civ6/Src/GameCore/XP2/Common/Player_Influence.cpp
~~~

Refresh the precompiled header after changing its inputs. For ordinary source
edits, reuse it. Keep the project flags in tools/xp2/run.py, including /O2 and
/Ob2. Use a separate output directory per worker. For fast trials,
ub.compile_unit accepts an absolute path to a temporary source copy.
Changing that path can change anonymous namespace and lambda names. Compare
a control at the same path and rebuild winners at the real path.

Start with the first meaningful difference in the disassembly. Match call
targets and data references before interpreting register changes. Masked bytes
can shortlist candidates. A mask also hides calls to the wrong overload,
references to the wrong global and wrong string literals. Count a win only
after the normal comparator accepts the addresses. A smaller difference in
an unmatched function is still a mismatch.

## Choose an edit from the instructions

These are observed patterns in this project. Try them where the source and
the observed data flow support them.

| Observation | Source experiment |
| --- | --- |
| After a getter call, the moves into edx and rcx are reversed | Bind the getter result to a local reference before calling the member. Try the reverse for an existing local. This fixed GetDiplomaticActionCost at 0x370fb0 and SetStartEra at 0x165b70. |
| A member is loaded before the definitions getter but the game loads it afterwards | Retrieve the collection in a separate statement before reading the lookup key. See Belief::GetName at 0x952f90 and Improvement::GetName at 0x953450. |
| A signal dispatch moves the argument out of rax too early | Give the result of the nested call a named local before Dispatch. See Buildings::CheckForThemedBuilding at 0x10a2c0. |
| Extra test al,al and a branch selecting 0 or 1 | Try guard clauses followed by a direct bool return. In the opposite direction, branch on the predicate and return true or false explicitly. Inlining can expose this difference in callers even when the helper itself matches. |
| The game branches directly after cmp while the object emits seta, test and a branch | Express the last validity condition as a failing guard and return true at the end. Both HashTable and HashMap CanSet use this shape. |
| Same comparison with reversed registers or a different signed jump | Check operand order, the original signedness, and whether the bound is inclusive. For equality and pure comparisons a reversal may suffice. Preserve negative sentinels and bounds. |
| Two zeroing instructions or constant loads appear in different places | Check where the locals first become live relative to the intervening call. In GetBestFakePlayer the assignment order inside the best-score branch changed register allocation. |
| Switch-like code differs only in case order | Recover the order of independent enum tests from the original jumps. GetMilitaryStrength at 0x32bb70 tests land, sea, then air. Preserve the fallback. |
| The ratio is equivalent but multiplication and division constants differ | Recover the actual units and operations. GreatPeople::GetRejectCost uses cost times 20 divided by 100. Check overflow and truncation in the original type. |

## Patterns observed across independent batches

- When several event subscriptions differ at their first receiver load,
  bind `auto& signals = Context::Globals::GetGame()->GetSignals();`
  before subscribing. This recovered five quest handlers, including
  ClearBarbarianCamp at 0x5a4650 and SendTradeRoute at 0x5a55d0.
- When a string emptiness check has a scan loop in the DLL and a single
  byte load in the object, try `std::strlen(name) == 0` on a known
  null-terminated string. Both FormArmy and FormCorps use the scan in Start
  at 0x658ab0 and 0x659510.
- If a reset has a different set of stores, compare individual member
  assignments with aggregate initialization. The same explicit field
  assignments restored Archaeology::Initialize and Reset at 0x394f30 and
  0x394fc0. Check every member, including defaults, before changing a reset.
- In a loop selecting a best candidate, inspect the assignment order for the
  score and the selected item. Two conditional expressions may have come
  from a single update block. Check whether ties replace the incumbent.
- When a Windows edit loses a Linux match, split the experiment by source
  change. In GetTurnsSinceOpenBordersEnded at 0x2a6790, guard clauses and a
  cached end turn matched Windows. Keeping the guards and repeating the
  original read also preserved the Linux match at 0x2aaa550.

Keep side effects and null safety intact. Avoid swapping calls to mutating
getters, introducing an invalid dereference or changing signed bounds purely
to get a shorter diff. A difference in compiler output alone does not justify
a platform conditional.

## Look beyond one body

- Check declarations when copies or destructors differ. Importing a whole
  polymorphic class can change the virtual table MSVC installs on a copy.
  Localization::String imports its public methods individually.
- An empty user-provided destructor can change how a class is passed by value
  compared with a defaulted destructor. HeroDiscoverySourceData affected the
  discovery methods, Lua bindings and the combined game effects unit.
- If a standalone body is absent, inspect inline callers and linkage. An
  inline definition in a source file may disappear when unreferenced.
  Confirm whether the original symbol was strong or weak before moving it.
- Recheck other methods in the object, especially callers of small helpers.
  Check affected instantiations for templates. Compare the tracked Linux
  functions as well as Windows. Keep existing scope exclusions.
- For cumulative Windows totals, supply winfocus one version of every changed
  object since the last full coverage report. A focused snapshot starts from
  that report each time. Compare address sets for losses as well as net gains.

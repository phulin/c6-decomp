---
name: msvc2015-match
description: Match XP2 functions against the 2024 Windows DLL (VS2015 x64) and the 2022 Linux library (Clang 6) with one C++ source. Use for any function that differs from the DLL, for inlining, register or branch differences, for unresolved call targets, and for choosing what to work on next.
---

# Matching XP2 with VS2015

The goal is the original source. Write the C++ a person would have written and that both compilers turn into the
original code. Three files help:

- [PLAYBOOK.md](PLAYBOOK.md) maps what the assembly shows to what the source said. Search it by instruction.
- [clang6-isel](../clang6-isel/SKILL.md) and [clang6-regalloc](../clang6-regalloc/SKILL.md) explain the Linux side.
- [tools/xp2/README.md](../../../tools/xp2/README.md) covers setup and full comparisons.

## Work in this order

1. **Shared causes.** One header, template or helper can hold back dozens of functions. Rank the unmatched functions and
   group them by object, by difference and by the callee that only one side calls.
2. **Functions written without the line table.** If the body doesn't follow the original lines, rewrite it from the
   outline. This has the best first-try rate, including for functions with a hundred differences.
3. **Small differences.** Look each one up in the playbook.

After two or three failed ideas, write down what you tried and move on. Come back to it later with new evidence.

## The loop

Run from the checkout root. Addresses are Linux addresses for `outline` and DLL addresses for `windiff`.

~~~sh
python3 -B tools/xp2/xp2.py windiff --rank 40                 # unmatched functions, smallest difference first
python3 -B tools/xp2/xp2.py windiff 0xfca00                   # T = only in the DLL, O = only in our object
python3 -B tools/xp2/xp2.py windiff --listing 0xfca00         # the DLL function with callee names and strings
python3 -B tools/xp2/xp2.py windiff --references 0xfca00      # same instructions, but not a match
python3 -B tools/xp2/xp2.py outline 0x2854870                 # locals, calls and columns on each original line

python3 -B tools/xp2/xp2.py pch                               # after any header change
python3 -B tools/xp2/xp2.py ub focus '^City_BuildQueue$'
python3 -B tools/xp2/xp2.py winfocus focus/City_BuildQueue.cpp.obj
python3 -B tools/xp2/xp2.py build_linux --unit City_BuildQueue
python3 -B tools/xp2/xp2.py linmatch Civ6/Src/GameCore/XP2/Common/City_BuildQueue.cpp
~~~

Compile only the units you changed. To compare several wordings of one function, compile temporary copies of the file and
keep the best one. A full comparison takes about an hour, so save it for a large batch of changes.

## Rebuild a function from its outline

`outline` lists each original line with its locals, types and scopes, and the calls and tests with their columns.

1. Declare exactly the listed locals, at the listed line and depth. A missing local may only mean that it was optimized away.
2. Use the columns. A tab counts as one column, so a statement at depth two starts at column 3. For a member call the
   column is that of the member name. For a comparison or arithmetic it is that of the operator. This gives the length of
   the text in front of it, and so the operand order, the nesting and whether calls were chained.
3. Two operations with the same line but distant columns were one expression. A call without a local was not named.
4. A line that appears in two places was duplicated by the compiler.
5. `begin()` and `end()` on a line that declares `const T & x` are a range-for.
6. Write the function, compile both platforms, then use the playbook on what remains. MSVC usually decides between an
   early return and a nested `if`.

## Read the remaining difference

- Start at the first difference in a **call or a branch**. Register changes that follow usually come from it.
- If only registers differ, find the value whose register is wrong, where it is defined and which calls it must survive.
  Then look at the declaration order, at named locals and at which expression is evaluated first.
- If our object calls a small helper that the DLL expands, or the reverse, look at the helper. An extra wrapper, lambda or
  template layer stops MSVC from inlining. The outline shows which layers existed.
- If the 2024 DLL tests or calls something that Linux lacks, it may be a change in the patch. Check the surrounding
  code first. Use `#ifdef _MSC_VER` only when no shared source explains both.

## When the instructions agree but it is not a match

`--references` lists the calls and data whose address isn't known under our symbol.

- The linker folds identical functions, so a different name at the address is often harmless. Compare the two bodies.
- A target without a name usually means the callee doesn't match yet. Match the callee and its callers follow.
- A wrong string, global or overload is a real difference even if every instruction agrees.
- `winfocus` learns some names from the last full comparison. If a callee has changed since, the function can stay
  unconfirmed until the next one.
- Lambda names depend on the source path and on earlier lambdas in the file. A renamed lambda is not a loss.
- The table may have the wrong name or range for an address. Check the strings and callees in the DLL before you
  rewrite a function that looks nothing like its source.

Do not fill an unknown target from a guessed address, and do not relax the matcher.

## Before you commit

- Check the other functions in the unit on both platforms. After a header change, check every unit that uses it.
- Keep a change that gains on one platform without losing on the other.
- Keep the `// Linux XP2 RVA 0x...` comment directly above each definition.
- Remove wording that had no effect. Don't leave casts, temporaries or attributes that a person would not have written.
- If you learned something that will apply again, add a line to the playbook: the symptom, then the source. Correct or
  delete entries that turn out to be wrong.

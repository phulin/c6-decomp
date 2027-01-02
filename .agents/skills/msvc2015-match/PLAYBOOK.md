# From assembly to source

Each entry gives what the **DLL** shows and the source that produced it. Our object shows something else for the same
operation. Unless an entry says otherwise, Clang 6 accepts the same source. Addresses are examples in the 2024 DLL.

The entries are strong hints, not proofs. The same instructions can have other causes, so confirm with the comparison.

- [Artifacts of decompiled source](#artifacts-of-decompiled-source)
- [Calls and inlining](#calls-and-inlining)
- [Evaluation order](#evaluation-order)
- [Saved registers and early returns](#saved-registers-and-early-returns)
- [Booleans and flags](#booleans-and-flags)
- [Comparisons and constants](#comparisons-and-constants)
- [Conditional values](#conditional-values)
- [Arithmetic and FixedPoint](#arithmetic-and-fixedpoint)
- [Loops](#loops)
- [Pointers, references and null checks](#pointers-references-and-null-checks)
- [Objects and copies](#objects-and-copies)
- [Lua bindings](#lua-bindings)
- [GameEffects](#gameeffects)
- [Containers](#containers)
- [Logging and source positions](#logging-and-source-positions)
- [Where Clang and MSVC disagree](#where-clang-and-msvc-disagree)

## Artifacts of decompiled source

Much of the source was first written from the Linux binary and carries Clang's own simplifications. Undo these first.

| In our source | Original |
| --- | --- |
| `(x \| 1) == 41` | `x == 40 \|\| x == 41` |
| `(x & ~1) == 8` | `x >= 8 && x < 10` |
| `0u - x`, `static_cast<int>(unsigned(x) + y)` | plain signed arithmetic |
| `count += a > b` | `if (a > b) ++count;` (`jle; inc` against `setg; add`) |
| `(raw >> 8) + ((raw & 255) != 0)` | `int whole = raw >> 8; if (raw & 255) ++whole;` |
| `n > 0 ? n : 0` after `n = m - 1` | a macro: `m - 1 > 0 ? m - 1 : 0` |
| `do { } while (++it != end)` | range-for |
| One merged `return` after nested conditions | separate `if (...) return ...;` statements |
| Named locals the outline does not list | the expression written in place |

## Calls and inlining

| The DLL shows | Source |
| --- | --- |
| A helper expanded where ours calls it | Remove a wrapper, lambda or template layer between caller and helper. Calling `DoReset<T>()` directly instead of through a generic `C6If` lambda matched 13 `IndexList` functions |
| A helper called where ours expands it | The body is not visible in that file, or it is a larger body. Move it out of the header if Linux agrees |
| A call through the vtable | `object->F()`. A qualified `Base::F()` is a direct call |
| A direct call in place of the vtable call | Qualified call, or an object held by value |
| The wrong overload called | Static type or constness of the receiver or argument (`GetPlayer` or `EditPlayer`, `begin` const or not) |
| A compile-time choice that routes operands through a closure | Two overloads chosen by `C6Bool<true>` and `C6Bool<false>` instead of a generic lambda |
| `jmp f` at the end | `return f();` |
| `call f; mov al,1` in both branches | The statement appears in both branches |
| Missing argument, or an extra `xor r9d,r9d` | Use the default argument of the declaration |

MSVC decides inlining by the size of the callee and what the caller has already used up. If a helper is expanded
everywhere except in one long function, match the rest of that function first.

Virtual functions with the same name are laid out in reverse order by MSVC. A call at different slots on the two platforms
usually means overloads in the interface (`LoadSymbols()` and `LoadSymbols(void*)`), not a different method.

## Evaluation order

| The DLL shows | Source |
| --- | --- |
| The last argument's call comes first | Calls written directly in the argument list. MSVC goes right to left, Clang left to right |
| Arguments loaded before the receiver's call, Clang the other way | One chain: `GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID())` |
| Both compilers call the receiver first | A named reference to the receiver |
| Both compilers load the argument first | A named local for the argument |
| `mov edx,index` before `mov rcx,rax` after a getter | `const auto& all = GetXDefinitions(); all.Find(index)` |
| `mov rcx,rax` directly after a getter | The chained call |
| A hash reloaded from the stack after the collection getter | The collection was named first, then `Find(hash)` |
| The signal loaded before its handler is built | `auto& signals = ...GetSignals();` above the lambda |
| The handler built before the signal is loaded | `const auto handler = [...]` above the signal |
| A call result compared with memory, call first | `const auto id = view->GetPlayerId(); if (id == city->GetOwner())` |
| `Edit()` called before the argument is computed | The result of `Edit()` in a named reference |
| An operand read twice from memory | Separate statements. One expression reuses the first load |

Read-only getters in one expression can come out in the original order on both platforms when named locals fix the wrong
order on one of them. Never reorder calls that affect each other.

## Saved registers and early returns

| The DLL shows | Source |
| --- | --- |
| Few registers saved at entry, the rest after the first test, a short exit near the top | `if (!x) return ...;` |
| Everything saved at entry, failure exit at the very end | The body nested in `if (x) { ... }` with one `return` after it |
| A separate `return false` block for each test | One `if` statement for each test |
| One shared failure block | Conditions joined with `\|\|` |
| The guard block directly after its test | `if (!a \|\| !b) { ... } else { ... }` |
| Identical tails merged into one | The statement in each branch. Merging needs identical types |
| A constant zero set up before the first call | The variable declared above that call |
| A constant set up only after a call | The variable declared below it |
| Two values in each other's registers | Swap their declarations, or name a value both lines use. Declaration order decides |
| A value kept in a stack slot instead of a register | Same: compare the order of declarations with the outline |

An extra alignment pad, or a register stored late, comes from a different guess about the likely branch. Try the nested
`if` against the early return.

## Booleans and flags

| The DLL shows | Source |
| --- | --- |
| `cmp al,1` after a bool call, `cmp byte,1` for a flag | `X() == true` |
| `test al,al` | `X()` |
| `test al,al; setne al` before `ret` | `if (X()) return true; return false;` |
| `sete al` | `return !X();` |
| `mov eax,1` / `xor eax,eax` joined | an inlined `return a && b;` |
| `mov al,1` with its own exit | `if (...) return true; return false;` |
| `and al,1` after the last call of a chain | `bool ok = true; ok &= F(); ok &= G();` |
| `cmove` with a zeroed register | `flag = !a ? false : b;` rather than `a && b` |
| `cmp; setne` into a wider value | `b ? 1 : 0` |
| The flag set before a call, not after | The assignment comes first in the branch |
| Flags in the wrong byte registers | Order of the `bool` declarations. Declare an iterator above them if the outline does |

`if (a || b) return true; return false;` is the form that usually satisfies both compilers where `return a || b;` matches
only Windows and two `if` statements match only Linux.

## Comparisons and constants

MSVC keeps the constant and the operand order from the source. Clang normalizes both, so Linux gives no sign of it.

| The DLL shows | Source |
| --- | --- |
| `cmp x,1; jg` or `cmp x,2; jge` | `x > 1` or `x >= 2`, exactly as written. Also `< 18` and `<= 17` |
| `test x,x; js` | `x < 0` |
| `cmp x,-1; jle` | `x > -1`, or an enum test such as `eResource > NO_RESOURCE` |
| `cmp` with swapped operands | Swap the operands of `==` |
| `lea ecx,[x+1]; cmp ecx,1; jbe` | `x != -1 && x != 0` |
| `lea; cmp 2; jbe` or `add -7; cmp 2; ja` | Consecutive enum values joined with `\|\|` |
| `sub eax,3; cmp eax,1` | An explicit range test on an unsigned value |
| `cmp 1`, `cmp 2`, `cmp 3` in a fixed order | An `else if` chain in that order |
| `sub 1; je` repeated, or hashes compared in sorted order | `switch` |
| A single unsigned compare rejects negatives too | `static_cast<uint>(index) > 21`, common in 2024 bounds checks |
| A parameter reloaded where ours has a literal | The inline wrapper uses its parameter, or the reverse |

Load version checks (`version < 9`) come in sets. Changing one bound of several often has no visible effect. Read all the
immediates from the DLL and change them together.

## Conditional values

| The DLL shows | Source |
| --- | --- |
| `cmovcc` and one return | `auto state = A; if (x) state = B; return state;` |
| A branch past a second load | `if (x) return A; return B;` |
| The failure value in the middle | `return x ? a[i] : nullptr;` |
| The failure value at the end | `if (x) return a[i]; return nullptr;` |
| A compare kept in the caller after inlining | A nested conditional in the helper: `return A ? X : (B ? Y : Z);` |
| `jmp; or eax,-1; cmp eax,-1` | The failure value passes through a conversion, or through a definition reference held by value |
| The pointer's register reused for the value | `int value = p ? int(*p) : 0;` |
| A separate register, zeroed before the test | `int value = 0; if (p) value = int(*p);` |
| A virtual call in each arm | The call written in each arm. One call at the join means the pointer was chosen first |
| An address selected by `cmov`, both values in stack slots | `std::min(a, b)` or `std::max(a, b)` on named values |
| `cmp; cmovg; cmp; jge` | A clamp macro that repeats its operands |
| A sum stored in the field, then reloaded and clamped | `field += delta;` first, then `field = field < 0 ? 0 : ...` |
| `if (d >= x) d = x;` against `>` | As written. `jl` and `jle` tell them apart |

`lea` does not set flags. In `test eax,eax; lea edx,[rax+rcx]; cmovle edx,ecx` the move tests `eax`.

## Arithmetic and FixedPoint

| The DLL shows | Source |
| --- | --- |
| Two separate `shl 8; add` steps | `value + int` with the integer operator, not `value + FixedPoint(a + b)` |
| `add reg,100; shl reg,8` | `iModifier += 100;` before it becomes a `FixedPoint` |
| `shl; add 0x6400` | `FixedPoint(100) + iModifier` |
| The result stays in the parameter's register | `amount += old;` on the parameter itself |
| `inc [mem]; cmp [mem],n` | The increment used as a value: `++m_n >= n` |
| `lea r,[count-1]` and a later `inc` | `++count; if (count == 1)` |
| `add` followed directly by `jne` | Separate steps. One expression folds into a compare with a negated term |
| `xmm` operations in another order | Named `float` locals in the order of the outline |
| `cmovg` against `INT_MAX` | `value /= 1000; if (value > INT_MAX) return INT_MAX; return int(value);` |

`x + 100` and `100 + x` can compile differently. Use the outline's operator column.

## Loops

| The DLL shows | Source |
| --- | --- |
| `begin`, then `end`, then `cmp it,end; jne` | `for (const auto& item : items)` |
| `sub; add 7; shr 3; cmova` before the loop | The element is taken by value: `for (const auto item : items)` |
| `[it]` read again after a call | The element is a reference: `auto* const& unit` |
| The end read again on each pass | `it != items.end()` in the condition |
| An element copied once from the iterator | `const auto& x = *it` or a value, as the outline declares |
| A byte offset compared with a constant on the back edge | `i < 64 && i < count`. The first test is the one on the back edge |
| The index in its own register beside the iterator | `int index = 0;` above the loop, with `index++` inside the call that uses it |
| A counter that starts at its limit | `for (int i = GetCount(); i--;)` |
| The index set to the limit | That assignment in place of `break` |
| `do`-style loop on a count | `while (count--) ++it;` |
| A flag tested on each pass before output | `bool bNeedsHeader = true;` above the loop, cleared inside it |
| Extra lifetime for the iterator | `auto it = ...begin();` above the flags, then `while (it != end())` |

## Pointers, references and null checks

MSVC keeps a null check on an address that cannot be null. Clang drops it, so Linux gives no sign of it.

| The DLL shows | Source |
| --- | --- |
| `test rax,rax` after a call that returns a reference | `auto* p = &GetPlayer(id); if (p && ...)` |
| `test rdx,rdx` on a container element | `const auto* unit = &*it; if (unit && ...)` |
| A null test in Windows only, near player or city lookups | Often a real 2024 addition. Use `#ifdef _MSC_VER` |
| A check that one platform drops | Order of the conditions. The first use that proves the pointer valid removes later tests |
| `x->F()` result zero when `x` is null | `x ? x->F() : false` and `x && x->F()` differ |
| The accessor called separately in each branch | `object->EditX().ChangeY(...)` repeated, no shared reference |
| A raw pointer zeroed right after a lookup | It was declared above the lookup |
| A 64-bit ID compared in the other order | The getter form, `GetBits() < rhs.GetBits()`, loads the left side first |
| A global address loaded above `new` | A named reference to the manager before the allocation |
| `new` followed by unconditional work on the pointer | `if (!p) p = new T; if (p) { ... }` |

## Objects and copies

| The DLL shows | Source |
| --- | --- |
| Result buffer written only on success | Build and return the result inside the successful branch, then return a default after it |
| A struct copied from one stack slot to another before a call | A named local passed by value |
| The call's result slot passed on | The call written as the argument |
| A copy, then two scalar stores | Assignment member by member |
| A copy that includes the tail padding | Assignment of the whole object |
| A vtable pointer stored in a destructor | An empty body `{}`. `= default` in the class does not store it |
| Two temporaries in one stack slot | Separate `{ }` scopes, or a conditional used directly as the argument |
| Stores in another order in a constructor | The order of the members or statements |
| `m_x` read through the container's slot after a getter | `const auto all = GetAll(); all.size()`. `GetAll().size()` reads through `rax` |
| A store that nothing reads | A named result that the source ignores |

MSVC 2015 builds a returned local directly in the result slot only if every `return` returns that local.

## Lua bindings

- Write the binding with the locals that the outline lists. They match almost every time.
- Arrays: range-for with `lua_rawseti(L, -2, index++)`.
- `lua_createtable(L, a, b); ::Lua::Table t(L, -1);` and `::Lua::Table::Create(L, a, b)` differ. The outline shows which
  one was called.
- Nested table:
  `::Lua::Table inner(L, -1); inner["Key"] = x.AsFloat(); outer.SetField(index++, inner); lua_pop(L, 1);`
- Some helpers use the literal stack index 2 where others use their parameter. Check the immediate.
- `strlen(text) == 0` and `*text == 0` differ, and so do `String::Append(const char*)` and `operator+=`.
- The DLL expands `hksi_lua_settable` wherever `lua_setfield` is expanded in a loop, and ours calls it. About 15
  functions depend on this (0x692340, 0x6b3c10). The inline size is slightly above the limit. Still unsolved.

## GameEffects

- **Tests.** Nest the success path and end with one `return NotMet;`. Keep special results such as `NeverMet` in place.
- **Initialization.** Requirements use a state variable: `auto state = NeverMet; ... if (x) state = AlwaysMet; SetState(state);`.
  Declare it above the interface query (`mov ebx,3 ... mov ecx,2; cmove`).
- **Subscriptions.** Compare where the signal owner is loaded with where the weak pointer and the closures are built, and use
  the same order in the source. Name both handlers (`added`, `removed`) before `GetSignals()` if they are built first.
- **Callbacks.** A `std::function` table is confirmed only after the handler's body matches. Fix the handler first.
- **Views.** Declare `view` above the `if`. Declaring it in the condition adds a landing pad on Clang.
- **Values per level.** `i < m_A.size() ? m_A[i] : m_A[0]` with `unsigned int i`.
- **Empty checks.** `size() <= 0` gives `cmp; ja`, `size() > 0` gives `cmp; jbe`, `!empty()` gives `cmp; je`.
- Test the combined unit. A file compiled alone inlines differently and reports false differences, such as an extra
  `mov rdi` before `GetSignals()`.

## Containers

The 2024 DLL uses older EASTL bodies than the public 3.05 release. Follow the DLL. To test a change, instantiate the
container for a few element types in a small file and compare each instance.

- `vector::DoInsertValues` reads `mpEnd` and `position` directly, without local copies.
- `vector::DoAssignValues` allocates and fills directly, without a temporary.
- `vector::operator=(this_type&&)` is an ordinary function, not force-inlined.
- `move` on scalars calls `memmove` without an empty check. `fill` on 16-bit and wider integers uses the generic loop.
- Hinted tree inserts take `iterator`, which is passed by hidden reference.
- `hashtable::DoInsertValue` holds the whole insertion. Buckets come from `allocate(n, flags)` without an alignment.
- `ListNodeBase::remove` relinks `mpPrev` first.
- A size test with `sar; test` is `!(size() > 0)`, a masked byte difference is `size() == 0`, and `cmp 1` is `size() < 1`.
- `std::memset` stays a call, and `std::fill_n` is expanded.
- Name the iterator returned by `remove_if` before `erase`.

## Logging and source positions

- `LOG_EVENT` in `Platform_Log.h` is the one logging macro. Don't expand it by hand. Windows has an extra test for a failed
  length (`cmp eax,-1; je`).
- Allocation calls contain the source line and path. Use `C6_SOURCE_LINE(windows, linux)` and the path macros in
  `Platform_Memory.h`.
- A template's static constant read from memory is explicitly instantiated in another file
  (`Base<ASCII>::Terminator`).
- A constant load that moves above an unrelated store has internal linkage: a namespace-scope constant, not a
  `static const` inside an inline function.

## Where Clang and MSVC disagree

If a wording matches one platform only, one of these usually explains it:

- **Order of arguments and receiver.** See [evaluation order](#evaluation-order).
- **Constants and operands of comparisons.** Only MSVC keeps them.
- **Null checks on references.** Only MSVC keeps them.
- **Separate statements.** Clang may turn a chain of independent `if`s into a binary search.
- **Landing pads.** A local with a destructor moved across a call changes Clang's cleanup code only.
- **Patch differences.** Linux is from 2022 and Windows from 2024. Real changes are mostly added null checks, bounds checks
  and new game rules.

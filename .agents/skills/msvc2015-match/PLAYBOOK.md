# One C++ source for MSVC 2015 and Clang 6

Start with the first differing **value, call or decision** in each build.
Predict what one edit will do to both outputs. A matching build tells you
which details the new source must preserve. These examples describe observed
XP2 builds. The compilers can make different choices in another context.

| What you see | First thing to investigate |
| --- | --- |
| The bytes line up except for a call address | [Overload and receiver type](#check-the-callee) |
| A getter call seems to be missing | [Inline field accesses](#look-for-the-effect-of-a-missing-call) |
| Two tests branch to a single true return | [Boolean result or control flow](#keep-a-boolean-branch-explicit) |
| The originals evaluate two values in opposite orders | [Independent operands](#leave-independent-operands-together) |
| A value survives a call in a saved register | [Where the value is first needed](#shorten-the-time-a-value-must-survive) |
| A sign test became a comparison with −1 | [Signed boundary](#recover-the-signed-boundary) |
| A small comparison changes a long stretch of branches | [Related version checks](#reconstruct-the-whole-set-of-version-checks) |
| Two loop limits appear in opposite places | [Follow the backward jump](#identify-which-loop-bound-controls-repetition) |
| A loop differs in the compare or the saved iterators | [Iterator order and lifetime](#separate-three-loop-decisions) |
| One target keeps a null check and the other drops it | [Short-circuit order](#follow-the-first-use-of-the-pointer) |
| A mutable accessor is hoisted before a flag branch | [Branch before the selected accessor](#branch-before-the-selected-mutable-accessor) |
| Copies or zero stores appear on the wrong return path | [Result construction](#construct-the-result-on-the-path-that-returns-it) |
| A clamp spills an update temporary | [Keep clamped field updates in place](#keep-clamped-field-updates-in-place) |
| The same instructions use different registers | [Work backwards through Clang](#find-the-decision-that-fixed-the-register) |

## Check the callee

Follow the branch destination on Windows and read the corresponding Linux
call symbol. Check the static type at the call site, including constness and
base-class conversions. Two overloads can have identical call instructions
and different effects.

In `ScriptSystemUtility::GetPlot`, both originals called the constructor
taking a cached plot. The rebuilt call selected the base plot overload.
The cache API supplied a cached object through a base pointer. Recovering
that type fixed Windows (`cd3c1ceca8`). Require evidence for the actual
object type before downcasting. A matching instruction with an unresolved
target is still unresolved.

### Virtual overload order can differ by ABI

When a virtual call lands at different byte offsets on the two platforms,
inspect the complete interface order, including destructor entries and
same-name overloads. A small natural interface probe with a virtual
destructor, the Linux method prefix, and `LoadSymbols()` followed by
`LoadSymbols(void*)` emitted the Windows call through `vptr + 0x48` and the
Clang 6 call through `vptr + 0x58`. This matches the observed XP2
`IDebugHelper` targets: the destructor slot count plus MSVC's reversed
same-name overload order accounts for the offset difference. Keep both
overloads in the typed interface; do not replace the call with a numeric
vtable offset. Confirm the declared sequence against actual target vtables
and compile a caller for both ABIs before adding a recovered interface.

## Look for the effect of a missing call

Find the standalone getter or the same operation in another caller. Track
which field supplies the value, which condition guards the update, and
where the result goes. Follow the receiver if a base pointer changes the
offset. Match that sequence inside the caller before inferring a patch change.

In `DoTurnActivate`, Windows had neither of the two science victory calls
visible in Linux. It read the same per-turn field, tested it for zero,
added it to the same total and sent the same notification. Both operations
were inlined. The shared comparison could therefore change the Linux call
order while leaving the Windows output alone.

## Keep a boolean branch explicit

When two jumps share a true return in the target, distinguish these
equivalent spellings of a built-in boolean test.

| Source in the `IsKindOf` trial | MSVC | Clang 6 |
| --- | --- | --- |
| Two separate `if` statements returning true | Different | Match |
| `return a || b;` | Match | Different |
| `if (a || b) return true;` followed by `return false;` | Match | Match |

The last form makes the shared success path explicit. Preserve the test
order, short-circuit behavior and return type. Check both destinations of
each branch. An overloaded `operator||` has different evaluation rules.

For a test with a valid-context guard and a `NotMet` fallback, try putting the
success work inside a positive guard and keeping the fallback return after it:

```cpp
if (context && subject) {
    if (passesTest()) return RequirementState::Met;
}
return RequirementState::NotMet;
```

This form matched `TeamDiplomaticVictory::Test`, `PlayerReligionReceived::Test`
and `CityLiberated::Test` on Windows, while their Linux target bodies stayed
exact after relocation. It changed the branch layout MSVC emitted for the
valid-context and success paths. Keep each guard in its original order, retain
short-circuiting, and preserve any distinct sentinel result such as
`NeverMet` on a special ID. Use this only when target evidence shows a
branch-polarity or shared-fallback difference; it does not justify adding,
removing or reordering validity checks.

When a switch target uses a fixed sequence of comparisons, reordering the
case labels may not change MSVC's lowering. Try equivalent explicit `if`
guards in the observed target order, keeping each case's result with its
condition and preserving the final fallback. Check Linux too: an explicit
chain can preserve a relocated exact body in one order while the opposite
order changes its branch layout. Use this only when the target's comparison
sequence is clear.

## Schedule signal lookup before weak callback closures

For an initializer that creates a `weak_ptr` to itself, builds lambdas capturing
that weak pointer, and then subscribes through `GetSignals()`, compare when the
signal object is loaded in both targets. In `PlotHasAnyResource`,
`PlotAnyAdjacentResource`, `PlotHasAnyFeature` and
`PlotResourceClassTypeMatches`, moving the existing
`auto& signals = parameters.GameEffects.GetSignals();` before weak-pointer and
closure construction produced exact isolated bodies on both Windows and Linux.
Keep any existing argument processing before the signal lookup, as in
`PlotResourceClassTypeMatches`. Windows loaded the signal manager before the
callback closures; Clang 6 accepted the same early read while keeping each Linux
target exact. Preserve the weak capture and the number and order of
subscriptions.

For lambdas stored in `std::function`, an isolated zero-difference body is not
enough to claim a full-object match. The function body can be exact while its
lambda-vtable relocation is still unknown. Run the callback-aware one-object
`winfocus.py --save` path and use only the closure table mapping that passes the
existing descriptor, unique installation, and other virtual-method checks.
Propagating that verified table symbol to its table address lets the unchanged
`check_body` validate callers; do not infer aliases from lambda spelling alone.
The 2450 full object had exact bodies at 0x7fb1e0 and 0x847b60 but initially
omitted them until this table binding was propagated. A normal focus inventory
must also be current before treating its result as final.

This does not transfer to every `OnInitialize` or subscription method. A WMD
initializer without weak-pointer closure construction did not match from similar
pre-subscription `GetSignals()` locals. Require the weak-pointer/closure ordering
in both target bodies before trying this form, then screen both platforms and
resolve the callback relocations in the full object.

## Leave independent operands together

Two named temporaries can impose one order on both builds. For independent,
read-only getters, try a direct expression. Keep argument positions intact.
For a symmetric comparison, use the Linux operand order as a first hypothesis
and check which operand MSVC actually evaluates first.

| City ownership comparison in `OnNationalParkBuilt` | Windows | Linux |
| --- | --- | --- |
| Read city ID, then owner into locals | Different | Match |
| Read owner, then city ID into locals | Match | Different |
| Compare the city ID getter directly to the owner getter, in that order | Match | Match |

The arithmetic equivalent worked in `GetExperienceForNextLevel`
(`259d6a6226`). Moving the integer multiplier getter to the left of
`*` put the read before the power calculation in Clang and kept the MSVC
body unchanged. The same edit worked in `GetExperienceForLevel`. In both,
the order was already visible in Clang's intermediate representation.
Preserve conversions and grouping. Avoid reordering
interacting calls, overloaded operations with side effects or floating-point
arithmetic on the assumption that it behaves like integer multiplication.

### Independent pointer stores in inline templates

Equivalent pointer clears can still be emitted in source order. When both
originals show the same independent stores in a different order, reorder only
those stores and confirm they have no intervening use or side effect. For an
inline template header, enumerate concrete instantiations and their callers,
then compare every affected function on both platforms; one recovered
instantiation does not establish the others. Use existing dependency evidence
to check whether the header is part of a PCH, and verify inlined instances by
their enclosing function bodies and call/reference sites rather than expecting
a standalone callee. Keep the full scoped match set checked for losses.

### Materialize value results before a mutating call

In `AdjustAlliancePlayerStrengthModifier::Apply` and `Remove`, the target
calls `GetAlliance()` before `EditCombat()`, then uses the returned player IDs
for `HasPlayer` and the selected strength update. Bind both tuple elements to
`PlayerTypes` locals immediately after `GetAlliance()` so their loads happen
before `EditCombat()` and the scalar values are reused by the later calls.
This made both Windows methods exact; Clang 6 kept both Linux methods
relocated-exact (`a618e47130`).

Check aliasing before moving a value across a call. Here `GetAlliance()` returns
`AllianceReference` by value, a tuple of two player IDs and an alliance type;
`EditCombat()` operates through a separate interface. The copied IDs therefore
cannot be changed by the combat edit. Keep the existing interface queries,
null guards, call count, and branch order. Do not apply this form to references
or to values whose producing call can observe mutations made by the intervening
operation.

### Check subset context before diagnosing code generation

An isolated source can inline a callee that the full unity object calls, or
keep a call that the full object expands. Compare the same function in the
target, the full-object baseline, and the full-object trial; inspect the call
site and callee body before interpreting changed size, registers, or a subset
distance as a source effect. Use `compiler_passes.py --source` with the trial
file to trace the mapped function under XP2's Linux flags, then compare it with
the baseline trace. Confirm that the candidate reproduces in the full object
and resolves its call/data references before counting a match.

## Shorten the time a value must survive

If both originals need the collection first, but the rebuild saves a hash
across the collection getter, try the opposite of the previous technique.
Bind the stable collection to a reference, then call `definitions.Find(hash)`
in the next statement. Look for the hash load *after* the call and for a
saved register disappearing from the prologue. Check that the collection
stays alive and that the getter cannot change the hash.

## Recover the signed boundary

Follow both exits of the comparison. For a signed `int` rejecting negative
values, `x < 0` and `x <= -1` describe the same set. MSVC kept a compare
against −1 with the second spelling. Clang chose the same sign test for
both before register allocation. This matched three climate notification
methods (`20b56301b2`). Check promotions first. An unsigned comparison
with `-1` can have a completely different meaning.

## Reconstruct the whole set of version checks

Read the immediate and the taken branch at each gate. For a signed integer
version, `v <= 8` and `v < 9` accept the same inputs. Check that the next
boundary is representable and that the same fields are read in the same order.

In `Player_DiplomacyBlackboard::operator>>`, converting two of three gates
barely helped Windows. Changing all three upper bounds from inclusive
8, 12 and 11 to exclusive 9, 13 and 12 matched the entire Windows function.
Linux kept all 791 bytes after accounting for relocations (`9936bd044a`).
Collapsing the nested version check to equality had lost the Linux match.
Try the observed set together before abandoning the idea.

## Separate three loop decisions

1. Which of `begin()` and `end()` is called first? Check which returned value
   must survive the second call.
2. Does the loop reload its bound after the body calls out? A range-for saves
   the bound. An explicit condition can read it again. Check mutation and
   iterator invalidation before changing this.
3. Which operand is on the left of the comparison? If the iterators are
   already available and equality is symmetric, try swapping the operands.
   This preserved Windows and recovered Linux in `City_Buildings`
   (`70cd098999`).

These decisions can interact. In a diplomacy loop, calling `begin()` first
and writing `it != end` matched Linux but moved Windows further away.
Keeping that call order and writing `end != it` brought Windows closer
to its starting point and left two Linux bytes different. The Clang
trace showed why. The compare inputs were already reversed before
scheduling. The iterators stayed in the same registers, so the final
`cmp rbx, r15` became `cmp r15, rbx`. Check the comparison again after
changing how the iterators are initialized.

### Use a range-for with a reference element

If both originals read `begin()` then `end()` and compare the iterator with the
bound, write `for (const auto& item : items)`. Thirteen Linux functions and five
Windows functions matched together after replacing hand-written iterator loops
(`SendAutoNotify`, `ApplyTourism`, `GetNumAlliances`). Keep the reference even
for pointer or enum elements. With `const auto item`, VS2015 loads the element
once and may turn the loop into a trip count: look for `sub`, `add 7`, `shr 3`,
`cmova` before the loop. The reference form reloads `[iterator]` at each use.
Reversing the comparison to `end != it` hides only the first instruction
difference and loses Linux.

## Identify which loop bound controls repetition

If MSVC keeps a byte offset alongside a counter, follow the backward jump.
Read the comparison before that jump and the one where it lands. A fixed
limit in bytes can be an element count multiplied by the stride. Check this
before changing the iterator type or adding a second pointer.

In `Notification::Manager::Read` (`8d41438ce7`), the original compares the
offset with `0x200` after each read, then jumps back to test the loaded count.
That is 64 entries of 8 bytes each. The first reconstruction tested the loaded
count on the backward jump and checked 64 at the destination. Moving the
constant comparison first in the source restored both the branch order and
the byte offset in MSVC 2015. Clang 6 retained the exact Linux method.

```cpp
for (int i = 0; i < int(PlayerTypes::MAX_PLAYERS) && i < playerCount; ++i)
    loadFrom >> EditPlayerNotifications(PlayerTypes(i));
```

Try this only when both tests are independent and safe in either order.
Keep the loaded bound inside the loop if a call can modify it. Moving a
comparison out of the loop or caching the array base can change which
values are read on later iterations.

## Branch before the selected mutable accessor

If each flag branch edits one object field, check whether the target tests the
flag before loading that field. A shared reference declared before the branch
can make MSVC hoist the accessor and compute one field address for both paths.
Keep the accessor in each selected branch when the target loads it there:

```cpp
if (enabled == true) object.EditResources().Change(1);
else object.EditResources().Change(-1);
```

This matched both `Apply` and `Remove` for
`AdjustPlayerPreventHarvestResource` and
`AdjustPlayerSkipFreeCityStepModifier` on Windows and preserved all four
Linux bodies. The targets used different bool tests: `m_bEnable == true`
matched a compare with 1, while `if (m_Skip)` matched a compare with 0.
Follow each target's observed spelling; do not add an explicit bool
comparison by default. The selected branch still calls its accessor once.
Only move the accessor behind the test when the flag read and accessor have
no interaction that would change behavior.

## Follow the first use of the pointer

Track which branch establishes that a pointer is valid. In two captured-city
callbacks, checking player identity before the city pointer let MSVC omit a
redundant check while Clang retained it (`11b6cdc219`). Preserve every
necessary guard and the order of observable effects. Never introduce a
dereference of a possibly null pointer to influence optimization.

## Preserve a target null test on a reference address

A C++ reference cannot be null, but a Windows target can still contain a
null test on the pointer returned through an out-of-line reference-returning
call. If the corresponding Clang target omits that test, try storing the
address of the returned reference in a local pointer and testing that pointer:

```cpp
auto* player = &Globals::GetPlayer(id);
if (player && player->GetDiplomacy().IsAtWarWithAnyMajorCiv()) { /* ... */ }
```

This preserves the reference API and does not make dereferencing a null
reference valid. In `CityOwnerAllyIsAtWar::Test`, MSVC retained the target's
check and matched the Windows body; Clang folded the redundant local-pointer
test and kept the Linux body exact. Apply this only when the paired original
targets show the Windows address check and the Clang omission, and the call
really returns a reference. The CityOwnerAllyIsAtWar example matched in its
isolated subset, but the 2444 full-context Windows focus did not register that
RVA, so it is not a validated source win. Treat an isolated result as
provisional until the relevant full-context check confirms it. Compare both
original bodies and all affected callers before the edit, then verify both
candidate objects and check for losses to other exact functions afterward.

## Construct the result on the path that returns it

Look for stores to the caller's result buffer before the handler test. If the
target starts writing only on success, construct and return the populated
object inside the successful branch and return a default afterward.
This matched three `MakeRequest` implementations on Windows and preserved
Linux (`86460f232d`). An early failure return alone was insufficient.
Check default values and constructor, copy and destructor effects on both paths.

## Find the decision that fixed the register

For a proposed pointer, counter or saved temporary, check which locals
the Linux debug information actually describes. Use the Linux address
of the enclosing function. A missing entry can also mean the compiler
optimized a variable away. Compare the real branch destinations on both
platforms before tracing a register swap.

~~~sh
python3 -B tools/reconstruction/dwarf_locals.py 0x2d2f820
python3 -B tools/xp2/compiler_passes.py 0x2d2f820 \
  --stage schedule --stage greedy --stage physical
~~~

Repeat the second command with `--source PATH` for the proposed translation
unit. These traces show how Clang compiled each candidate. They cannot tell
you directly which pass made a decision in the original MSVC build.

Identify the target value by its producer and last use. In the rebuilt
[Clang traces](../../../tools/xp2/README.md), check for a different call order,
branch or copy **before** allocation. If one is present, start there.
Include calls hidden in expressions. In `DoTurnActivate`, constructing
`FixedPoint(0)` was a separate call. Reversing a symmetric comparison
moved it across a getter and matched the Linux argument setup without
changing the Windows result, which still differed from its target.

When comparing Clang dumps, strip only the debug annotation after an
instruction. Dropping every line that contains `; dbg:` can hide the
very instruction that changed.

Otherwise trace the desired register backwards through the greedy allocator.
Which other value occupies it at that point? Must this value survive a call?
Did a copy favor another register? Use that answer to predict a change in
the lifetime or copy, then check the same source against the MSVC target.
The [allocation guide](../clang6-regalloc/SKILL.md) covers spills and
coalescing. The [instruction selection guide](../clang6-isel/SKILL.md)
covers earlier decisions.

## Keep clamped field updates in place

When the target updates a field and then clamps it, preserve that dataflow
before changing the clamp spelling. `std::clamp(field + delta, 0, limit)` can
leave MSVC with a register sum and extra temporary stores. For a signed
addition with the same overflow behavior, try updating the field first, then
reading and clamping it:

```cpp
field += delta;
const int value = field;
field = value < 0 ? 0 : (limit < value ? limit : value);
```

This matched both `Apply` and `Remove` in
`AdjustUnitStrengthReductionForDamageModifier` on Windows and preserved both
Linux bodies. The target added or subtracted directly in the field before
loading it for the clamp. The explicit ternary also avoided the temporary
layout produced by `std::clamp` in this case. Keep the field update before
any call that could observe it, and preserve the original integer signedness
and overflow behavior; this shape is not a safe replacement for defined
unsigned wraparound arithmetic.

## Infer a shared noinline annotation from paired callers

If two or more original callers each make a direct call to the same helper,
check the current MSVC and Clang bodies for inlining before changing the
caller. A shared `__declspec(noinline)` on the helper can preserve the direct
calls in both builds. This is an inference from paired target evidence, not a
general preference: reject it if either original inlines the helper, or if
the annotation changes an existing exact caller. Verify the compiler and
project already support the annotation, then check every tracked caller in
the affected object on both platforms.

In `Quests::Manager::AttemptNewQuests`, the Windows targets for both era
callbacks and the Linux targets call the helper directly, while current MSVC
had expanded it into each callback. Adding the shared annotation matched both
Windows callbacks and left Linux statuses unchanged (`c1e1a8051b`). This
changes the helper's inlining policy; unlike the member-pointer technique
below, it does not alter the call expression at individual sites.

## Preserve a direct member call when MSVC inlines it

When the Windows target has a direct call to a helper but the current MSVC body
contains that helper's expanded instructions, compare the same call in the Linux
target first. If Linux is already an exact direct call, try taking the address of
the member function in the caller and invoking that constant pointer:

```cpp
const auto check = &BuildQueue::DoNewFrontCheck;
(this->*check)();
```

In `PopFront`, this made MSVC emit the Windows target call (distance 134 to 0).
Clang folded the constant pointer back to its direct call and kept Linux exact.
Taking the address also changed inlining in sibling MSVC callers, so inspect all
tracked functions in the object and reject the form if it loses an existing exact
match or if the helper has observable behavior that differs by call form. Use this
only when paired target evidence identifies the direct-call versus inline-body
difference; do not add it as a general style preference.

Keep this experiment isolated when checking the other compiler. A trial that also
reordered a separate fixed-point multiplication changed Linux
`UpdateBuildingProgress` from byte-exact to a different body; the PopFront-only
edit did not. Check the final combined source, since unrelated edits can change
inlining and register allocation in the same object.

## Trace flags through conditional moves

Before reading `cmovcc` as a source-level comparison, identify the instruction
that last wrote EFLAGS. `lea` does not set flags. For example, in
`test eax,eax; lea edx,[rax+rcx]; cmovle edx,ecx`, the move tests whether
`eax` was nonpositive; it does not test the sum in `edx`. Confusing the `lea`
with a flag-writing add can make equivalent clamp code look like a game
behavior change. Confirm the same flags path in the target and rebuilt bodies
before proposing a source or version-specific change.

## Record the next useful case

Use the [paired workflow](../../../tools/xp2/README.md) on the affected
objects. Check both original targets, including call and data references,
before and after the edit. Reserve platform conditionals for demonstrated
changes in game behavior. Add a case here when it teaches a reusable decision.
Give the distinguishing symptom, the shared source change, why each compiler
can accept it, a safety condition, and a checked example or counterexample.

## Dispatch on tags instead of generic lambdas

`C6If` with `[&](auto id)` lambdas makes MSVC build a closure and route every
operand through it, which changes evaluation order even after inlining. When a
template needs a compile-time choice, use two overloads selected by
`C6Bool<true>`/`C6Bool<false>`. Both compilers then see the plain statement
(`ReadVersioned`, 0x245b30 and 0x340bc0).

## Test EASTL bodies in a small source file

The 2024 DLL uses older container bodies than the public 3.05 release. Match
its bytes, not the release and not the 2020 map (names and signatures only).
Explicitly instantiate the container for a few element types, compile only
that file and compare each instance with the DLL. Findings so far:

- `vector::DoInsertValues` reads `mpEnd` and `position` directly. A local copy
  lets MSVC relate source and destination and merges the loop pointers.
- `vector::DoAssignValues` allocates and fills directly, without a temporary.
- `move` on scalars passes the byte distance to `memmove` with no empty check.
- `fill`/`fill_n` on 16-bit and wider integers use the generic loop.
- Hinted tree inserts take `iterator`, which is passed by hidden reference.
- `hashtable::DoInsertValue` holds the whole insertion; bucket arrays come from
  `allocate(n, flags)` without an alignment.
- `ListNodeBase::remove` relinks `mpPrev` first, and `list::operator=` contains
  the assignment loop itself.
- `vector::operator=(this_type&&)` is an ordinary function. Forcing it inline
  moves an alignment pad in every `FAutoVariable<vector>::reset`.

## Read alignment pads and register saves as branch estimates

An extra pad before a join label, or a callee-saved register stored late, means
MSVC guessed a different likely path. Compare `if (x) { ... } return` with an
early `return` before looking for other causes (`ReflectedIDContainer::AddAt`,
0xb1450). In an `if`/`else if` chain, the branch laid out last usually came from
an outer `else` (`Lua::Table::SetField`, 0xa0690).

## Name a returned container before asking for its size

After `const auto all = GetAll(); all.size()` MSVC reads the local's stack slot.
After `GetAll().size()` it reads through the returned pointer in `rax`.

## Read one-instruction differences as source clues

- `and al,1` after the last call of a chain: the source starts from
  `bool bResult = true;` and uses `&=` for every call, including the first.
- `add reg,100; shl reg,8` against `shl; add 0x6400`: the percentage is updated
  in place (`iModifier += 100;`) before it becomes a `FixedPoint`.
- `mov reg,100` before a test: the default is assigned at the declaration, not in
  an `else`.
- `mov edx,arg; mov rcx,rax` against the reverse order: the object is a named
  reference in one form and a chained call in the other.
- A null test on `&container.at(i)`: MSVC keeps it, Clang drops it, so test the
  pointer even though it cannot be null.

### Declarations and conditions visible in the schedule

- A load of a constant that moves above an unrelated store through a pointer
  means the constant has internal linkage and its address never escapes. A
  function-local `static const` in an inline function has external linkage, so
  the compiler assumes that the store can change it. The interface type IDs
  were namespace-scope constants. Each object that uses them has its own copy.
- `js`/`je` to a failure value at the end means `if (index >= 0) return
  table[index]; return NONE;`. A conditional expression or an early return puts
  the failure value first. The build-type lookups show both forms.
- `sar rax,n; test rax,rax` is `!(size() > 0)`. `size() == 0` tests the byte
  difference with a mask, and `size() < 1` compares with 1.
- An event signal loaded before its handler is constructed was bound to a
  reference first. Linux needs the same form.
- A 12-byte ID copied into a new slot before a call was a named local passed by
  value. Passing the call result directly reuses the returned object.
- A store to a member that follows the load of `this->m_subject` means that the
  subject was not first bound to a named reference.
- A defaulted in-class destructor doesn't restore the vtable pointer. An empty
  body or an out-of-class default does.

### Expressions that hide the original type or shape

Decompiled source often keeps artifacts that Clang accepts and MSVC exposes.
Remove these before trying anything else.

- `static_cast<int>(static_cast<unsigned>(x) op y)` and `0u - x` are plain signed
  arithmetic. The order of the operands matters: `x + 100` and `100 + x` differ.
- `const auto n = m_n - 1; m_n = n > 0 ? n : 0;` with a value computed twice in the
  DLL is a `max` macro: `m_n - 1 > 0 ? m_n - 1 : 0`.
- `x > 0 ? x : 1` against `cmp x,1` is `x > 1 ? x : 1`. Integer forms that give the
  same value still compare with the constant in the source. The same applies to
  `size() > 1` against `size() >= 2`, and `version < 18` against `<= 17`.
- `inc [mem]; cmp [mem],n` is an increment used by value: `++m_n >= n`, `m_n++` or
  `m_n += 1`. A separate load and `lea` is `++` on a wrapper.
- `cmp al,1` after a call that returns bool is `X() == true`. `test al,al; setne al`
  at the end is `if (X()) return true; return false;`, and `sete` is `return !X()`.
- Hand-expanded `do { } while (++it != end)` loops are range-for loops. When the
  element is reloaded, bind it as `auto * const & x`; otherwise use `const auto * x`.
- A copy followed by two scalar stores is a member-by-member assignment.

### Failure values that are not threaded away

`jmp; or eax,-1; cmp eax,-1` or `jmp; xor eax,eax; test eax,eax` means that MSVC
could not see that the failure value reaches the test.

- A conversion can stop it. `return row ? row->GetCollectionIndex() : UINT32_MAX;`
  in a function that returns `int` keeps the join, and a signed `-1` removes it.
- A definition reference held by value, such as `const Definition::CivicReference
  info = definitions.At(index);`, keeps the join. A pointer removes it. A reference
  held by value also explains a null that is stored from a register on one path.
- An accessor written `if (i < n) return a[i]; return nullptr;` puts the null at
  the end. `return i < n ? a[i] : nullptr;` puts it in the middle.

### Return blocks

- Each `if (...) return false;` statement contributes a jump to a shared failure
  block. Joining the conditions with `||` changes which block is shared, and there
  is one block for each set of saved registers. In command handlers, the null and
  charge tests are joined and each later test has its own statement.
- `call f; ...; mov al,1` in both branches means that the statement appears in both
  branches of the source. A tail call `jmp f` means `return f();` inside the
  condition, with `return false;` after it.

### Order of arguments and object expressions

MSVC evaluates simple arguments before the object expression of a call, and Clang
evaluates the object first. An ID loaded before `GetPlayer` is called, with Clang
loading it afterwards, is one chain:
`GetPlayer(id.GetOwner()).GetUnits().Find(id.GetID())`. A named reference makes both
compilers load the ID afterwards, and a named ID makes both load it before.

`mov rcx,rax` directly after a singleton getter is also a chained call.

### Comparisons

The operand order of `cmp` normally follows the source, so swap `a == b` when only
the operands differ. A getter that wraps a union member or a 64-bit ID can reverse
the order: `GetBits() < rhs.GetBits()` loads the left side first, and
`m_bits < rhs.m_bits` loads the right side first.

### Constants read from memory

A template's static constant is folded unless an `extern template` declaration
covers it. String buffers read `Base<ASCII>::Terminator` from the DLL's data because
that member is explicitly instantiated in another file. Clang folds it in both cases.

## Guards, null checks and argument evaluation

Each entry below was confirmed by matching the same source on both platforms.

- **Where registers are saved shows whether a guard returned early.** With
  `if (!owner) return true;`, MSVC saves only what the guard needs, stores the
  other registers after the test, and duplicates the epilogue. With
  `if (owner) { ... } return true;`, it saves everything at entry and has one
  epilogue. Clang usually emits the same code for both. This pattern fixed the
  GameEffects collection functions as a family.
- **`test rdx,rdx` on an element read from a container** comes from a pointer
  with a check: `const auto* unit = &*it; if (unit && ...)`. Clang drops the
  check because a reference cannot be null, so Linux gives no sign of it.
- **A struct copied from one stack slot to another before a call** is a named
  local passed by value. A direct call expression reuses its result slot.
- **A constant zero set up before a test** shows where the variable was
  declared. `int count = 0;` before the lookup differs from after it.
- **`[r14]` read again after a call** means the loop variable is a reference
  (`auto* const& player`). `const auto* const&` over a list of mutable pointers
  makes a temporary on Clang, so it does not reload there.
- **`mov eax,1` / `xor eax,eax` instead of `mov al,1` or `setb`** comes from an
  inlined `return a && b;`. Two return statements give `mov al,1`.
- **Arguments are evaluated right to left.** If the last argument's call comes
  first, the calls were written directly in the argument list.
- **The result in the wrong register for `cond ? &*it : nullptr`** is often
  `if (cond) return &*it; return nullptr;`.
- **`sub eax,3; cmp eax,1`** is an explicit range test on an unsigned value.
  A `switch` gives `add eax,-3`.
- **`cmp byte,1; jne`** is `flag == true`, also for captured flags in lambdas.

### Named collection references

`mov edx,<index>` before `mov rcx,rax` after a definition getter means that the
collection was a named reference:

~~~cpp
const auto& civilizations = Definitions::GetCivilizationDefinitions();
const auto* civilization = civilizations.Find(type);
~~~

The chained call `GetCivilizationDefinitions().Find(type)` sets `rcx` first.

### One expression for accessor chains

When the receiver is an accessor call and the arguments read other objects,
MSVC evaluates the arguments first, from right to left, and Clang evaluates
the receiver first. If the two builds show these opposite orders, write one
expression, such as `Religion::Edit().AddBelief(player.GetID(), belief)`,
rather than named locals.

### Name the call result in comparisons

In `view->GetPlayerId() == city->GetOwner()`, MSVC loads the plain member into
a saved register before the call. If the original calls first and then compares
`eax` with memory, the result was a local:

~~~cpp
if (view) {
    const auto id = view->GetPlayerId();
    if (id == city->GetOwner()) Invalidate();
}
~~~

Swapping the operands does not change the evaluation order.

### Result variables and early returns

A result constant loaded into a saved register at function entry, followed by
`cmovcc` and one shared return, is a result variable initialized to the default:

~~~cpp
auto state = RequirementState::NotMet;
if (district && district->IsDefensible()) state = RequirementState::Met;
return state;
~~~

A `cmovcc` in our output where the original branches past a second `lea` is
`if (condition) return A; return B;`, not a conditional expression.

### Callback bodies

A `std::_Func_impl::_Do_call` whose jump goes to an unnamed body and the
matching `_Target_type` row are confirmed only after the handler matches. Fix
the handler first. Order in a handler lambda often comes from locals: read the
location or manager into a local before the call that uses it.

### Shapes seen repeatedly in game effect code

- **One failure return at the end.** When MSVC saves `rbx`/`rsi` at entry and
  every failed test shares one exit, nest the success path in `if`s and end
  with a single `return false`, instead of returning early from each test.
- **No named references for one-line accessors.** Repeat
  `object->EditX().ChangeY(...)` in each branch. A chain of `if`/`else if` on
  an enum member compiles differently from a `switch`.
- **Empty checks.** `if (m_X.size() <= 0) return false;` gives `cmp 0; ja`.
- **Per-level arrays.** `i < m_A.size() ? m_A[i] : m_A[0]` selects an lvalue;
  `i` is `unsigned int`.
- **Clamp macros.** A nested conditional that repeats its operands,
  `((v > -m ? v : -m) < m ? (v > -m ? v : -m) : m)`, gives
  `cmp; cmovg; cmp; jge`.
- **Erase after `remove_if`.** Name the returned iterator before `erase`.
- **Count loop from an index loop.** `sub; add 7; shr 3; cmova` means MSVC
  counted the elements first: use a range-for over the container.
- **Pointer selected by `cmov`.** `std::min(a, b)` on two named integers keeps
  both in stack slots and selects an address.
- **Two tests or one.** Split `a || b` guards into separate `if`s when the
  target reloads a value or repeats an accessor between the tests.
- **Callbacks.** If the target builds the closure before it loads the signal's
  owner, name the lambda first (`const auto handler = [...]`), then take the
  signal reference, then subscribe.

A Clang trial of one file can show an extra `mov rdi, [...]` before calls such
as `Instance::GetSignals()`. In the combined GameEffects unit Clang knows the
callee ignores `this`. Check the combined unit before treating this as a real
difference.

### More game effect shapes

- `OnInitialize` requirements use a state variable: `auto state = NeverMet; ... if (cond) state = AlwaysMet; SetState(state);`.
  MSVC shows `mov ebx,3 ... mov ecx,2; cmove`. Declare it before the interface query.
- Declare `view` outside the `if`. `if (const auto* view = ...)` matches MSVC as well, but adds a Clang landing pad.
- When MSVC tests a pointer first and Clang tests the other operand first, write one condition:
  `if (death && type != UINT32_MAX && death->GetType() == type)`. Clang folds the first two and splits them again in its own order.
- A zero-valued local set early on MSVC but costing Clang a landing pad: declare it after the container and name the
  following test (`const bool leading = Contains(...)`).
- A tree of `sub eax,1; je` over `GetLexicalType` is a `switch` returning from every case, with `default: return false`.
- `size() > 0` gives `cmp; jbe`; `!empty()` gives `cmp; je`.
- Name both handlers (`added`, `removed`) before `GetSignals()`. Clang alone reports a `GetSignals` difference in a
  single-file trial; check it in the combined unit.
- An early `if (amount == 0) return false;` and a nested `if (amount != 0) { ... return true; } return false;` choose
  different saved registers on MSVC. The nested form lets it delay the saves.
- If helpers such as `SubRequirementStateIcon` are inlined in the DLL, include their source file in a single-file trial.
- Counting in ranking loops: `if (x > y) ++ranking;` compiles to `jle; inc`. `ranking += x > y` compiles to `setg; add`.
- `a * 2 + b * 3 == 0` in one expression folds to a compare with `-3 * b`. An `add` followed directly by `jne` means separate
  steps, such as two named locals or `strength += 3 * b`.
- `x->GetStats()` read again from memory for each call means separate statements. One expression reuses the first load.
- `lea r, [count - 1]` with a later `inc` means the count was raised before the test: `++count; if (count == 1) ...`.
- `cond ? 1 : 2` on `size() == 0` may become `neg; sbb`. If the DLL has `sete; inc`, write `size() > 0 ? Tied : Completed`.

## Clang folds copied into source

Source written from the Linux binary can carry Clang's own simplifications. Undo them; the encoding says which original was used:

- `(x | 1) == 41` was `x == 40 || x == 41`; `(x & ~1) == 8` was the range `x >= 8 && x < 10`.
- `count += a > b` was `if (a > b) ++count`; `-` written as `0u - x` was plain negation.
- `(raw >> 8) + ((raw & 255) != 0)` was `int whole = raw >> 8; if (raw & 255) ++whole;` (MSVC: `lea eax,[rcx+1]; cmove`).
- `cap = need > twice ? need : twice` in an inlined allocator was an `if`/`else`; MSVC then folds the known-empty case (no `cmovne` before `MallocAligned`).
- A helper written `return p ? X(int(*p)) : Default;` merges both paths. With `if (p) return X(int(*p)); return Default;` MSVC threads the default into each caller. Vary short same-file helpers when several callers miss by the same shape.

## Rebuild the original statement layout from the Linux line table

This method has the best first-try rate. The Linux library's line table gives the original line and column of every
instruction, and its DWARF names the locals and their scopes.

1. List the function's instructions grouped by original line, in address order.
2. A column is `tabs + 1` for a statement, and the member name's position for a member call. Use it to work out the text before it.
3. Declare exactly the named locals the DWARF lists, in the scope it gives them.
4. A line that appears in two places was duplicated by the compiler, or the statement was written in both branches.
   An `always_inline` helper shows as an inline frame without a symbol.
5. Write the function from that outline, then compare on both platforms. The MSVC layout usually settles what remains,
   such as an early return against a nested `if`.

What the MSVC layout says about the remaining choices:

- **Early return.** `if (!x) return false;` has its own short epilogue near the top. If the failure block is at the very
  bottom and restores fewer registers, the whole body was nested in `if (x) { ... }`.
- **Guard block placed first.** `if (!a || !b) { flag = true; } else { ... }` keeps the guard block next to its test; with
  `return` in the guard MSVC may move it to the end.
- **Chains.** `cmp ecx,1`, `cmp ecx,2`, `cmp ecx,3` is an `else if` chain; `sub; je` is a `switch`. Sorted `cmp hash; je` is a `switch`
  on hashes. `add -7; cmp 2; ja` is a grouped `||`; one compare per value means separate branches.
- **Flags.** The position of `mov sil,1` relative to a call shows whether the flag was set before or after it.
- **Ternary against `if`.** `int value = p ? int(*p) : 0;` lets MSVC reuse the pointer's register. `int value = 0; if (p) value = ...` does not.
- **Parameters changed in place.** If the result stays in the parameter's register, the source wrote `amount += old;`.
- **Pointer loops.** `const auto* const& turn` gives `cmp ptr,end; jne`. A by-value pointer gives a counted loop with `cmova`.
- **Integer tests.** `x != -1 && x != 0` gives `lea ecx,[x+1]; cmp 1; jbe`. `x > -1` gives `cmp -1; jle`, `x < 0` gives `js`.
- **Clamps.** `value /= 1000; if (value > INT_MAX) return INT_MAX; return int(value);` gives `cmovg`.
- **Returned locals.** MSVC 2015 gives up constructing a local in the return slot when it is returned from more than one
  `return`. Clang does not.
- **Argument order.** MSVC evaluates arguments right to left and Clang left to right. A temporary written inline as an
  argument therefore moves on one platform only.
- **Memory helpers.** `std::memset` stays a call; `std::fill_n` is expanded.
- **Out-of-order loads.** A register zeroed right after a lookup means a raw pointer was declared before the lookup.

## Logging blocks

Every timestamped log entry comes from one macro, `LOG_EVENT` in `Platform_Log.h`. The 2024 Windows release adds a test for a
failed length computation (`cmp eax,-1; je`). Do not expand the block by hand: the format arguments are evaluated once per
branch, and the line number passed to `Malloc` differs between releases (`C6_SOURCE_LINE`).

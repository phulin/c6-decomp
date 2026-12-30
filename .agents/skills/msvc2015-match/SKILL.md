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

Start with the [paired matching playbook](PLAYBOOK.md) for source changes
that explain both compiler outputs and cases where those changes fail.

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
Anonymous namespace and lambda names can differ across source revisions, so
compare a control at the same path before treating a missing generated name as
a loss. In a controlled comparison, identical source compiled from a temp
path and the repository path emitted the same lambda names. Source-line
insertions or removals before later lambda expressions can rename those
entities even when their bodies are unchanged. Check for line movement as well
as path changes before diagnosing name churn; use the changed-object check's
unchanged and uncertain-linkage counts to separate surviving methods from
missing generated names. Rebuild winners at the real path.

Start with the first meaningful difference in the disassembly. Match call
targets and data references before interpreting register changes. Masked bytes
can shortlist candidates. A mask also hides calls to the wrong overload,
references to the wrong global and wrong string literals. Count a win only
after the normal comparator accepts the addresses. A smaller difference in
an unmatched function is still a mismatch.

## Work backwards from the first difference

The same assembly can come from many source expressions. Use the first
difference to choose a small experiment. Check the resulting instructions
before attributing a change to a particular optimization. The observations
below apply to this project's optimized VS2015 x64 build.

### Decide whether a boolean is used as a value or a branch

A callee returning a C++ bool already supplies the result in `al`. When the
caller just returns that result, MSVC can leave it there or tail-call the
callee. In a short-circuit condition it can instead test `al`, branch, and
construct a fresh true or false value at a shared exit.

- If the rebuild has an extra `test al, al` and a constant return after the
  last call, try returning that call directly after the failure checks.
  Preserve which paths actually make the call.
- For a comparison, `cmp` sets flags. A conditional jump can consume them
  immediately. A `setcc` followed by a test first converts them to a byte.
  If the target jumps directly but the rebuild converts to a byte, try
  making the comparison a separate failure check with a constant success
  return. Try a single predicate for the reverse difference.
- If the DLL compares a returned byte with one and the rebuild tests it
  against zero, check the type and both branch destinations first. For
  a C++ `bool`, try an explicit `value == true` in the condition. VS2015
  sometimes retains `cmp al, 1` for this spelling, particularly in a chain
  of comparisons. It can also simplify both forms to the same test.
  For a byte or an integer, two is nonzero but unequal to one. Preserve
  that distinction when reading a flag or an enum.
- Inlining can turn a returned boolean into a branch in the caller. Check
  both the helper and its callers before keeping this change.

### Distinguish counting from adding a boolean

If a loop has the same comparison in both builds, follow its flags through
the update of the counter. In VS2015, `count += (a == b)` can produce
`sete`, a zero extension and an unconditional add. Writing
`if (a == b) ++count;` can produce a jump over the increment instead.
Try the form that expresses how the target consumes the flags. Check that
the predicate really is boolean and the accumulator is an ordinary integer.
A conditional update can skip an observable write to a volatile or atomic
counter.

### Follow each successor of a branch

In an optimized build, MSVC can merge identical returns and move a block
out of line. An inverted jump alone rarely identifies a reversed source
comparison. First label the destination and the fall-through path by what
they do. Compare the location of the common exit and register restores.

When a null or range test skips a loop or several calls, changing an early
return into a positive conditional block with a common return can alter
block layout and the lifetime of the value used inside. Try this when both builds
perform the same operations but differ in jumps, saved registers or the
epilogue. Preserve the fallback value,
scope of destructors, and any side effects on the skipped path.

### Locate the join in a conditional member call

If two paths obtain an object and invoke a method, locate the first
instruction they share. When the paths meet before a single dispatch,
try selecting the pointer first and calling the method on that pointer.
When each path dispatches separately and only the result is shared, try
an explicit branch with a return in each arm. VS2015 can merge common
instructions, so compare the resulting calls, argument preparation and
fallback path after the edit.

Check the static types of the two receivers. Selecting a common pointer
type can change overload resolution or which calls can be devirtualized.
Preserve the order of the null checks and the result when neither pointer
is present. For indirect calls, compare the table slot and the object
supplying the table on each path. Two wrappers may compile to the same
instructions while forwarding different source-level operations.

### Trace values across calls before changing local variables

For ordinary integer and pointer arguments, the Windows x64 calling
convention uses `rcx`, `rdx`, `r8` and `r9` for the first four positions.
A member receiver normally occupies `rcx`. Account for hidden return
storage first. A returned pointer arrives in `rax`. These registers are
volatile across calls.

- If the target loads an argument after a getter call, but the rebuild
  saves it before the call and carries it in a nonvolatile register, try
  evaluating the getter in its own statement before reading the argument.
  This shortens the interval for which the argument must survive. It can
  also remove a push and pop far from the first differing load.
- If the only difference is the order of moves into `rcx` and `edx`, try
  binding the receiver to a reference before the member call, or folding
  an existing reference into the expression. A local can separate two
  evaluations without occupying a stack slot. Move order alone does not
  establish source evaluation order.
- For independent, side-effect-free getters used as operands, compare the
  target's load timing with the current object's timing before editing. Named
  locals can constrain when a value is materialized; a direct comparison can
  leave each compiler room to choose its own schedule. In one paired city
  callback, reversing the direct getter operands matched both MSVC and Clang 6
  even though reversing the named-local order matched only MSVC. This is not a
  guaranteed evaluation order: use the direct form only when the getters do not
  interact or have observable side effects, then check both complete targets.
- When a sequence of calls repeatedly obtains the same receiver, check
  whether the target retains one pointer across those calls. An intervening
  call can modify memory, so MSVC may have to reload a global or member.
  Only reuse a reference if the receiver stays valid and repeated retrieval
  has no observable effect.
- If a nested call returns a value that is immediately passed onward, try
  naming the result before the outer call. A different lifetime can change
  which argument is prepared first. Never reorder side effects to reproduce
  a register choice.

### Check where a loop reads its end iterator

If the target compares against a container field after a call inside a
loop, check whether the rebuild saves the end pointer before entering the
loop. A range-based loop evaluates its end once. An explicit iterator loop
with `it != items.end()` in the condition evaluates it each time. MSVC can
hoist that read only if it can prove the intervening operations leave the
bound unchanged. An opaque call with access to the container can prevent
hoisting even when it never changes the container in practice.

When the DLL reloads the bound, try moving `end()` into the loop condition.
When the DLL keeps it across calls, try a saved end iterator. First establish
whether the loop is supposed to see changes to the container and whether
any call invalidates iterators. Check the back edge and the saved registers
in the prologue after changing the loop.

### Locate the first assignment that matters

When a call is followed by a conditional choice of constants, look for the
first instruction that puts either candidate value into a register. In
several VS2015 builds, moving the default initialization past the call
changed the saved registers and dozens of later instructions, even though
both versions selected the same constant.

- If the target loads the constant after the call, compute the predicate
  into a local boolean first, then initialize the result and apply the
  conditional update. A value initialized earlier may have to survive the
  call. Check for a saved register or a stack slot in the rebuild.
- If the target zeros a register before a sequence of calls and later uses
  it as a loop counter or accumulator, try initializing the counter before
  acquiring the inputs. Trace its first use to distinguish an accumulator
  from a zero argument to the call.
- A compiler may move a constant load freely. Test one initialization at
  a time and compare the whole function, including the prologue. Only move
  initializers that have no observable effect or dependency on the call.

### Place aggregate return construction on the selected path

For a nontrivial aggregate returned by value, compare where each path constructs
its result. In three verified operation-request factories, the target matched
when the source built and returned the populated result inside the positive
handler branch, then returned a default result after that branch. The earlier
shape that initialized a conditional result before the branch did not match;
an early null return improved one case but still left a substantial difference.
This suggests VS2015 can construct the selected aggregate directly in the ABI
return slot when construction is placed in the branch that supplies it.

Try this only when the branch conditions and fallback value are unchanged. Keep
all field writes and calls on the same path, and compare the entire function,
including hidden return storage, initialization, cleanup and copy operations.
The source layout is a candidate compiler-shape clue, not a guarantee; verify
both the exact target match and other methods in the object.

### Reconstruct a comparison from its flags

In Intel syntax, `cmp a, b` sets flags for `a - b`. For equality, swapping
pure operands preserves the zero flag but can change the encoding. For an
ordered comparison, track which operand is on the left and which successor
is taken. Signed jumps such as `jl` and unsigned jumps such as `jb` use
different flags. Check operand width and sign extension before editing types.

An unsigned upper-bound check can also reject negative indices in a single
branch. Use this form only when every negative value must fail, the limit
is in range, and the conversion preserves the intended width. Check zero,
the last valid value, the limit and negative sentinels. A signed jump by
itself does not establish the declared type of a variable.

### Try equivalent signed sentinel spellings

Equivalent boundaries on a signed integral can lower to different branches in
VS2015 x64. In verified cases, `x < 0` / `x >= 0` used `test reg, reg` with a
sign jump, while `x <= -1` / `x > -1` used `cmp reg, 0xffffffff` with a signed
jump. Try the alternate spelling only when the operand remains the same signed
integral type and the conditions are mathematically equivalent. Check integer
promotions, width, sign extension and both branch destinations; do not change
an enum's or unsigned value's type to force this shape. Compare the complete
function and recheck Linux.

A paired compiler check can explain when this is safe across platforms. For the
Drought notification at Linux XP2 RVA `0x296f3c0`, Clang 6 represented `x < 0`
as `icmp slt i32` and `x <= -1` as `icmp sle i32`, then selected the same
`TEST32rr` / `JS_1` and kept the value in `eax` without a spill. VS2015
selected different compare forms; the `<= -1` spelling matched its target, and
the Linux matcher reported no changed status. Prefer this source spelling only
after confirming the operand is the same signed `int` and both compiled sides
preserve the intended boundary.

### Separate layout and ABI differences from local optimization

- Unexpected copy calls, destructor calls, temporary storage or shifted
  arguments can come from a nontrivial parameter type. An empty user-provided
  destructor can make a type nontrivial. Compare the original declarations
  and by-value call sites before changing the body.
- When a structure copy differs only in the width of its last load and
  store, compare the last field's end offset with the size of the whole
  type. VS2015 can include tail padding when it lowers a trivial structure
  assignment. A byte copy ending at the last field can force a narrower
  transfer. For example, a 12-byte structure with 10 bytes of fields can
  produce an 8-byte copy followed by 4 bytes for assignment or 2 bytes for
  a 10-byte copy. Try assigning the complete object when both operands
  are the same type and the original operation copies the whole value.
  Check for custom assignment, overlapping subobjects and serialized
  buffers before changing the copy. Padding contents are unspecified.
- If a copy installs a different virtual table or references a different
  import symbol, check whether the class or individual methods were declared
  with `dllimport`. A class-level declaration also applies to generated
  members. Check the actual import and ownership of each affected symbol.
- If a standalone body is absent, inspect inline callers and linkage.
  An unreferenced inline definition may have no emitted copy. Confirm the
  original symbol binding and source ownership before moving it.

## Keep changes that survive integration

- Recheck other methods in the object, especially callers of small helpers.
  Check affected instantiations for templates. Compare the tracked Linux
  functions as well as Windows. Keep existing scope exclusions.
- For cumulative Windows totals, supply winfocus one version of every changed
  object since the last full coverage report. A focused snapshot starts from
  that report each time. Compare address sets for losses as well as net gains.
- If Linux loses a match, split expression changes from changes to evaluation
  order or caching and test each separately. Clang and MSVC can make different
  choices about whether a repeated read is redundant. Reserve platform
  conditionals for demonstrated differences in game behavior between patches.


### Check bool-return tail calls before matching a wrapper

A direct `return otherBoolCall(...);` can be emitted as a tail jump, while a
VS2015 target may call the function, canonicalize the result in `AL`, then run
its epilogue. A useful target cue is `test al, al; setne al` before the
stack cleanup and `ret`, where the rebuild ends in `jmp`. This is a compiler
shape difference; do not infer a behavior change from it.

For a call whose declared result is `bool`, both
`return call(...) ? true : false;` and `return !!call(...);` produced the
caller-side bool normalization in tested cases. Prefer the conditional form
when it reads more clearly. A `static_cast<bool>` did not produce the same
shape in one checked case, so verify the emitted code. Try this only when the
call already returns `bool` and the target shows the normalization pattern;
other return types, proxy conversions, or targets that tail-call may need a
different explanation. Check the whole function and Linux status after the
edit.

### Check implicit wrapper conversions around constructor arguments

When an `FAutoVariable` constructor receives a small wrapper object built only
from a string literal, compare passing the wrapper with passing the literal
directly. If the wrapper has a non-explicit converting constructor and the
callee accepts the wrapper by `const&`, the direct literal can select the same
conversion and preserve the runtime value while changing how VS2015 lowers the
argument. In verified XP2 constructor cases, replacing `AutoVariableString("name")`
with `"name"` changed scale-1 address formation (including a one-byte LEA
encoding difference) and matched the target. The source change also matched
other constructors using the same wrapper pattern.

Use this only after checking the exact overload and conversion path. It does
not generalize to wrappers with state or behavior, explicit conversions,
different overload sets, or call sites where the wrapper affects lifetime or
side effects. Confirm the full function match and Linux status for each use;
similar syntax alone is not evidence of a win.

### Let each compiler schedule independent call arguments

When adjacent argument setup differs, check whether the callee's arguments can
be supplied directly by independent, side-effect-free getters. C++ does not
specify the evaluation order of function arguments, so VS2015 and Clang 6 can
schedule such calls differently while preserving behavior. In verified XP2
cases, passing two independent getters directly to the call matched Windows
and retained the Linux match; binding them to locals forced an order that
matched one target and regressed the other.

Use this only when both expressions are independent and have no side effects.
Compare the instructions that prepare the argument registers and the actual
getter call order on both targets; do not infer source evaluation order from
register moves alone. Never use this to reorder stateful calls or dependencies.

### Split collection lookup from a later hash argument

When a function calls `GetXDefinitions().Find(hash)`, inspect whether the
rebuild saves `hash` in a nonvolatile register across the collection getter
while the target reloads it from its stack argument slot after that call. In
verified cases, naming the collection first and calling `Find` in the next
full expression changed this spill/reload schedule:

~~~cpp
const auto& definitions = Definitions::GetXDefinitions();
if (const auto* definition = definitions.Find(hash)) {
    // use definition
}
~~~

Try this in each branch when several definition collections are searched with
the same hash. Check the actual call and argument loads, not just the shorter
body distance. This is useful when the collection getter is pure and returns a
stable reference. Do not apply it to accessors with side effects, temporary
collections, or arguments whose evaluation depends on the getter; changing the
expression boundary can change runtime behavior. Recheck inlined callers,
other functions in the object, and Linux after every edit.

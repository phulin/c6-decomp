---
name: clang6-isel
description: Diagnose XP2 Clang 6 instruction selection for x86-64 comparisons, conditional moves, branches, addressing modes, tail calls and exception cleanup. Use for differing opcodes or jump targets in native matcher output.
---

# Instruction selection in XP2

Start with the first different branch or computed operand. Follow both successors to the next effect, including an early return. A changed displacement can simply reflect instruction length. A branch to a different call can change gameplay even with an identical opcode sequence. At `0x2d1a4e0`, check whether an existing pathfinder skips initialization after reset.

## Locate the change

From the slot root capture a **registered** method. Supply the same `--tree PATH` as the matcher for shared generated headers. The helper uses the default O1-dwarf matcher options and automatic includes. Each label denotes the input to a pass.

~~~sh
python3 -B tools/reconstruction/compiler_passes.py 0x2d1a4e0 \
  --stage ir --stage isel --stage fold --stage layout --stage late > target/cpp/branch.mir
rg '===|icmp |fcmp |br i1|select |Successors according|J[A-Z]+_|CALL|TCRETURN' target/cpp/branch.mir
~~~

For XP2, use the mapped source and compiler flags from the XP2 entrypoint.
It resolves a Linux RVA through `data/ports.tsv`; `--source PATH` captures a
temporary trial file with the same XP2 compile context.

~~~sh
python3 -B tools/xp2/compiler_passes.py 0x2d2f820 \
  --stage ir --stage isel --stage fold --stage layout --stage late
python3 -B tools/xp2/compiler_passes.py 0x2d2f820 \
  --source /tmp/Notification_Manager.cpp --stage isel --stage late
~~~

Do not use the generic reconstruction helper for an XP2 source when its
include context differs; it can fail to resolve XP2 headers or trace the
wrong source mapping.

Compare two candidate versions at the same stages, using XP2 assembly for the desired final result. `ir` is optimized LLVM IR late in the pipeline. `isel` shows machine instructions immediately after DAG selection, before pseudo expansion. `fold` precedes the control flow optimizer, `layout` precedes block placement, and `late` shows the machine code near emission. The compiler may still shorten jumps or insert padding. Confirm with the grouped matcher.

## Pick the relevant mechanism

- **Wrong test, width or constant.** In `ir` check signed versus unsigned predicates, zero/sign extension, enum underlying types, conversions and exact comparison limits. For `x <= 99` versus `x < 100`, verify both promoted types and boundaries before trying a different spelling. A literal replacing a GOT load can freeze a configurable ID. Trace loads to the member or global. See [Clang scalar comparisons](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/clang/lib/CodeGen/CGExprScalar.cpp#L3145), [X86 SETCC](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86ISelLowering.cpp#L18099) and [BRCOND](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86ISelLowering.cpp#L19138).
- **Branch versus conditional move.** Check for `select` versus `br` in IR. Trace the comparison through `isel`, `cmov` and `copies`. A select may turn back into a branch. For min/max follow which operand wins a tie, whether it is a reference, and whether either side can trap or call code. Test the source order supported by DWARF. See [DAG combines](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/SelectionDAG/DAGCombiner.cpp#L6461), [X86 select lowering](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86ISelLowering.cpp#L18203) and [cmov conversion](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86CmovConversion.cpp#L166).
- **LEA, ADD or folded load.** Check base, index extension, scale, displacement and flag users. Separate a reused pointer from an address recomputed on one edge. Check whether a call can invalidate a loaded value. Compare `isel` and `late` before changing the source. See [address selection](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86ISelDAGToDAG.cpp#L922) and [late LEA fixups](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86FixupLEAs.cpp#L193).
- **Entry push moves below a guard.** Compare `ir` function attributes, then `frame` and `fold`. Without a frame pointer, [X86FrameLowering](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86FrameLowering.cpp#L2775-L2785) requires `nounwind` for [shrink wrapping](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/ShrinkWrap.cpp#L451-L550). Check the **caller’s** XP2 symbol binding and DWARF location before editing a container getter. [Clang](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/clang/lib/CodeGen/CodeGenFunction.cpp#L1180-L1195) checks the body at emission. Later [PruneEH](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Transforms/IPO/PruneEH.cpp#L83-L103) needs an exact definition for inference. At `0x26b8400` and `0x2715d10` restoring an inline caller fixed the prologue. Confirm the weak symbol is still emitted by a real user. Check the owner and its other callers for regressions.
- **Tail jump versus call and return.** Inspect remaining work after the call, including temporaries, result conversion and by-value arguments. Check for `tail call` in IR and `TCRETURN` after selection. Verify the original callee declaration and visible definitions, including complete return types. See [X86 tail-call eligibility](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Target/X86/X86ISelLowering.cpp#L4047).
- **Extra jumps near cleanup.** In IR pair each `invoke` with its unwind label and destructor sequence. Check which calls occur while each object is alive. Inspect getter, iterator and template visibility before moving a local across a call. If cleanup agrees, compare `fold`, `layout` and `late` for shared tails and fall-through order. See [Clang cleanup scopes](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/clang/lib/CodeGen/CGCleanup.cpp#L640), [tail merging](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/BranchFolding.cpp#L1033) and [block chains](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/MachineBlockPlacement.cpp#L2300).

If selection agrees and only live ranges or storage move, use [register allocation](../clang6-regalloc/SKILL.md). Preserve defined behavior, real call order and cleanup. Do not force code generation with attributes, fake uses or changed compiler flags.

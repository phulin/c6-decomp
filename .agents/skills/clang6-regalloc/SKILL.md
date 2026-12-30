---
name: clang6-regalloc
description: Diagnose XP2 Clang 6 x86-64 register swaps, spills, stack slot order and scheduling mismatches after the calls and control flow align. Trace virtual registers through greedy allocation and frame layout.
---

# Register allocation in XP2

Start with the first changed **value**. Trace its definition to its last use, including calls, loop backedges and unwind paths. At a call, identify the receiver and each argument on both sides. A consistent register permutation can be harmless. Two swapped moves into argument registers can reverse an influence transfer even if every opcode and call target matches (`0x2b24160`). For stack addresses, recover the base of the object and the member offset separately. Two accesses inside one stationary `Requirements::Results` can select different fields (`0x1fd9e00`).

For stack mismatches, run `python3 -B tools/reconstruction/dwarf_locals.py --frame 0x21a7a80 0x2842cd0`. It batches requests for original local sizes and offsets. Check the frame base before comparing with `rsp`. A dash means no fixed location was reported. Use the same command without `--frame` for types and scopes. At `0x21a7a80` the 16-byte `tempField` holds a single 4-byte word. Its member DIE `0x0170b1f8` specifies 16-byte alignment. Verify the DIE before changing a shared declaration.

## Capture one method

From the slot root, use its own compiler and native paths. Pass the same `--tree PATH` as the matcher when using shared generated declarations. For a registered RVA, the helper applies the default O1-dwarf flags and automatic includes. It emits the input to each named pass. It does not run tests or update the matching cache.

~~~sh
python3 -B tools/reconstruction/compiler_passes.py 0x20c4c10 \
  --stage schedule --stage greedy --stage physical > target/cpp/before.mir
rg '===|Successors according|COPY|CALL|%stack|fi#' target/cpp/before.mir
~~~

For XP2, use the repository-backed entrypoint instead of the generic helper.
It resolves a Linux RVA through `data/ports.tsv` and uses `build_linux.FLAGS`
and the XP2 source mapping. `--source PATH` substitutes a temporary trial
translation unit while keeping the target symbol filter and compile context.

~~~sh
python3 -B tools/xp2/compiler_passes.py 0x2d2f820 \
  --stage isel --stage copies --stage schedule --stage greedy --stage physical
python3 -B tools/xp2/compiler_passes.py 0x2d2f820 \
  --source /tmp/Notification_Manager.cpp --stage schedule --stage greedy
~~~

The generic reconstruction helper uses different flags and include paths; it
can fail to resolve XP2 headers or produce a trace from the wrong context.

Repeat after one meaningful change with `after.mir`. Compare the same basic blocks by callee, condition and successor. Virtual IDs and block numbers can change. XP2 provides final assembly and DWARF, so compare the **two candidate traces** to see which stage your edit moved. Use the regular grouped matcher for acceptance.

## Choose the first relevant stage

- **One register pair swaps throughout a loop.** In `greedy`, compare successor probabilities, the live ranges crossing calls and the copies to fixed argument registers. Try the guard polarity and nesting supported by XP2 source lines. In commit `5ca353001`, keeping the null check and entering on player plus zero discount changed the loop entry probability from 37.5% to 62.5% and matched three boost methods. Preserve short-circuit effects and floating-point unordered cases. See [branch probabilities](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/Analysis/BranchProbabilityInfo.cpp#L649-L684) and [spill weights and copy hints](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/CalcSpillWeights.cpp#L244-L301).
- **Different order before allocation.** Compare `copies` to `schedule` for merged copies, then `schedule` to `greedy` for changed ordering. Check where a getter result is first bound, whether an expression is evaluated again and the lifetime of a loop end iterator. Verify DWARF scopes before moving a declaration across a call. Read [joinCopy](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/RegisterCoalescer.cpp#L1568) or [scheduler candidate choice](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/MachineScheduler.cpp#L2892) as needed.
- **Extra spill or callee-saved register.** Compare `greedy`, `rewrite` and `physical`. The first two can still show virtual registers. Look for new short intervals or reloads, then read the assigned physical registers. Global ranges generally get priority by size, local ones by position. Spill weight matters for eviction. A call clobber can make an otherwise free register unusable. Check whether XP2 actually retained the value across that call. See [priority](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/RegAllocGreedy.cpp#L670-L735), [register order](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/RegisterClassInfo.cpp#L90-L140) and [assignment, eviction and splitting](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/RegAllocGreedy.cpp#L2902-L2970).
- **Only stack offsets differ.** Compare `ir` lifetime markers and `locals` frame objects with `greedy`, then `physical`, `frame` and `fold`. Distinguish address-taken [local storage reuse](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/StackColoring.cpp#L1130) from [spill slot reuse](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/StackSlotColoring.cpp#L452) and [final offsets](https://github.com/llvm/llvm-project/blob/llvmorg-6.0.0/llvm/lib/CodeGen/PrologEpilogInserter.cpp#L688). Check construction order, temporary materialization, block scope and destruction order. For `0x2842cd0`, DWARF showed an integer percentage. Materializing the fixed-point argument at the call instead of binding it to a named local corrected the stack offsets. Avoid padding or artificial lifetimes.

If the mismatch is already a different predicate, addressing mode or call in `isel`, use [instruction selection](../clang6-isel/SKILL.md). Record the earliest change and its effect on the actual matcher. Never accept a register-normalized diff as proof.

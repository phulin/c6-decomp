# XP2 simulation worklist

The current queue is [runtime_worklist.tsv](runtime_worklist.tsv), generated
from the address audit, runtime and callback evidence, scripts, rules and
current function markers. The `scaffold` column describes how the generator
located each candidate.

* `pending` pairs the source and test stub markers.
* `partial` links a partial function record to a tagged C++ definition. The
  test column points to the recorded C++ test file if present. These functions
  remain pending in the [address audit](classification.md). See the
  [tree execution records](functions/tree_execution.tsv) for examples.
* `missing` means the generator found neither kind of source home. Search the
  function records and source tree before adding a definition.

A row is a lead to inspect. Check the
live caller, actor type, mode, registration and existing implementation before
extending the simulator.
Keep major-civilization policy and orders external.

Use the TSV as the current queue. Counts in the original
[sampling and expansion analysis](sampling.md),
[runtime audit](runtime_effects.md) and [NPC analysis](npc.md) describe their
recorded inputs and revisions; they are historical snapshots, not current
pending-function totals.

## Inspect a row

The first columns identify its tier, area, RVA, owner and method. Evidence,
probe counts, source, test and related RVAs follow. Probe hits can overlap, and
a recorded path does not prove that every descendant or branch executed.

~~~sh
rg -n '0x206d490' docs/runtime_worklist.tsv
rg 'XP2 .* 0x206d490' include src tests
python3 -B tools/xp2.py 0x206d490
~~~

Consult [NPC evidence](npc.md#autonomous-barbarians-and-city-states),
[callback evidence](runtime_effects.md), and the [whole-image accounting](classification.md)
for the limits of each signal. Runtime reachability, rule data, registrations
and address classification answer different questions; none alone proves
gameplay equivalence.

## Regenerate

Refresh the graph and runtime evidence inputs first. With the matching local
analysis artifacts available, run from the repository root:

~~~sh
python3 -B tools/unvisited.py
python3 -B tools/lua_scope.py
python3 -B tools/npc_scope.py
python3 -B tools/sampling.py
python3 -B tools/runtime_worklist.py
python3 -B tools/test_runtime_worklist.py
~~~

The runtime_worklist tool rewrites the TSV; the final command checks its
selection and row construction. The historical sampling notes preserve the
original snapshot and limitations. Do not use their old totals as a substitute
for this generated queue.

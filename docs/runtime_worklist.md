# XP2 simulation worklist

[Open the worklist](runtime_worklist.tsv). Each row names a distinct
native function without a complete record. The expanded list has **2,916
owners**, including 250 pending entries from the previous 330-row queue.
The other 80 have records, including 72 DLC entries and all eight victory
entries from the [callback audit](runtime_effects.md). The [stock walk](graph.md)
has no pending owners under its original filters. That result says little about disabled rules, scripts,
unresolved calls or autonomous NPCs.

For stock gameplay, start with the 93 `class-stock-path` rows. These
functions were already reachable. The old role screen filtered out
shared templates and script operations even when the native method
changes gameplay state. For instance, follow the city build queue from
`0x285a7c0` to `PushBack` at `0x285ed30`. Check ordering, capacity and
rejection against the existing caller before adding a standalone method.

For NPCs, start with the eight `npc_root=recorded-caller` rows for city-states and
the 45 `configured-node` rows for the barbarian and minor trees. For
example, follow city-state construction from `0x1fd3c40` and barbarian
raid checks from `0x26b2e20`. Record the input state, order of actions,
RNG draws and rejected actions for the player type in question. For a
non-AI example, check whether the team captured cities collection
`0x2342a40` attaches its listener `0x2342b00` in the intended ruleset.

## Tiers at expansion

| Filter on tier | Owners | Evidence and next check |
|---|---:|---|
| class-stock-path | 93 | Stock path through a previously filtered role. Compare the function to its caller. |
| sample | 16 | Reviewed [sample findings](sampling.tsv) with a concrete follow-up. Check for a live caller or equivalent logic. |
| npc-direct | 574 | Specific roots and direct calls or jumps. Check player-type guards before implementing a branch. |
| npc-virtual | 130 | Additional paths with typed virtual dispatch. Verify the active receiver and slot. |
| npc-callback | 9 | Additional paths after registrations. Check that the signal fires. |
| npc-stack | 186 | Additional paths after sampled descendants. Check intermediate calls and the player type. |
| dlc | 34 | Ordinary DLC files. Check XP2 overrides and attachments. |
| expansion1 | 21 | Verify the earlier rule survives in XP2. |
| mode | 154 | Enable the matching mode, including Heroes, Clans, Apocalypse or Zombies. |
| scenario | 41 | Check scenario registration, boost or script use. |
| lua | 11 | Script name matches. Confirm receiver, script selection and whether the call affects gameplay. |
| class-conditional | 245 | Check active configuration and whether the simulator supplies the input. |
| class-review | 251 | Verify matching Lua receiver types and sibling vtable slots. |
| unvisited | 740 | No stronger lead in these inputs. Check callers, overrides, registrations and data before scheduling. |
| listeners | 334 | Additional general AI listener paths. Require evidence of barbarian or minor use. |
| lua-review | 77 | Broader native bindings. Require a gameplay script call. |

These counts measure candidates for inspection. A shared owner may include
major-player policy, logging or presentation. Keep major-player choices
external. Omit display, editor, diagnostics and other branches with no
simulation effect. Check the player type and game mode before following
a general AI listener or a WorldBuilder binding.

## What the class scan added

The [systematic follow-up](sampling.md) selected 1,445 addresses.
Of these, 1,011 overlap other screens, including 155 promoted from
the broad unvisited review. The scan adds 434 distinct owners beyond
the 2,482 selected by the other screens after diagnostic exclusions.
Filter `families` for the selected group even when a more specific tier
already covers the task.

* The stock paths cover 36 rule argument conversions, 21 queue operations,
  15 diplomatic deal specializations, 14 script operations and seven hex
  helpers. A static path establishes a possible call, without proving
  the specific state change or the need for a separate port.
* Most conditional work concerns loading rules. The 202 catalog builders
  and eight rule loaders matter if the simulator replaces externally supplied
  definitions. Keep that choice separate from running the turn loop.
* Lua mutation bindings can affect gameplay even when their destination
  functions already have records. Verify the script, arguments and
  target before adding a binding. A sibling slot without a matching live
  registration is a weaker lead than a probed call.

## Reading one row

* `rva` selects the listing with `python3 tools/xp2.py RVA`. Search for
  `XP2 pending` in `source` and `XP2 test` in `test`. All 2,916 rows have
  both locations. The test markers reserve space for direct checks. See [stitching](stitching.md).
* `confidence` labels the class scan only. For a `class-*` tier, `example`
  gives the entry evidence and one address path. Filter `evidence` to
  distinguish an earlier role rejection (`role`), an exclusion
  (`boundary`), a path requiring recorded roots (`record-only`) or an
  unreachable address in that walk (`outside`). For overlapping rows,
  match the RVA in `target/graph/sampling_expansion.tsv` for this path.
* `npc_root` identifies the starting function itself. A recorded caller
  has an archived caller PC inside this function. A configured node has
  database selection and registration evidence. A listener is a general
  dispatch root. For descendants, `example` gives one root and address
  path. A trace of the root cannot confirm execution of every descendant.
  For example, `0x28c6a40` has 37 entry hits and a city-state path
  through city knowledge. The probes alone cannot identify the player.
* `barbarian`, `city_state` and `listeners` give the earliest cumulative
  [NPC walk](npc.md#autonomous-barbarians-and-city-states) reaching the owner or a folded
  helper. Of 899 specific owners, 596 are shared, 89 appear only for
  barbarians and 214 only for city-states. General listeners include
  the specific roots. Only the extra owners use the `listeners` tier.
* `entry_hits` and `dispatch_hits` are exact probe counts for the row
  address. They can overlap. Zero means no recorded hit in the available
  probes. `slot+xml` combines sibling dispatch evidence with XML use,
  `xml-class` adds class-local methods and `trigger` links to
  [specific registrations and scripts](runtime_triggers.tsv). XML Row
  elements omit SQL, updates, deletions and load order. `direct-callee`
  lists callers in `related_rvas`. Other rule rows list selected callees.
* `lua`, `unvisited` and `sample` retain overlapping evidence. For
  example, four scenario triggers also appear in the non-UI script walk.
  The sample column holds positively reviewed RVAs. Of 49 such addresses,
  18 were already queued, 15 are NPC roots and 16 use the sample tier.
  `role` combines graph classifications for the owner and its helpers.
* `folded_rvas` lists 293 helpers across the queue. Lambda and local class
  bodies use explicit [owner mappings](scaffold_outside.tsv) or a unique
  matching enclosing signature, including overloads. Verify their behavior
  in the enclosing function. The byte count covers only the row address.

## Accounting and regeneration

The local `target/graph/runtime_accounting.tsv` maps each raw address in
the additional screens to an owner and disposition. Inputs overlap.

* The specific NPC screen has 1,025 addresses. The broader listener
  screen has 1,433, including those 1,025. Folding 184 helpers yields
  1,258 distinct owners. Four have records and 21 diagnostic routines
  remain only in the accounting table. The retained 1,233 include
  `MayhemTracker::LogCapture` at `0x20f5870`. It adds the civilian
  capture value to the tracker at `0x20f58a6` before consulting the
  logger. The general roots also include two library wrappers outside
  the role screen.
* The broad [Lua walk](graph.md#lua-entry-points) adds 102 candidate
  addresses. Eight helpers fold into enclosing functions, six with
  complete records. Of 94 pending owners, four already have scenario
  triggers and two also occur under general listeners.
* The [unvisited screen](unvisited.md) takes all 1,430 runtime-role
  addresses plus another 124 behavior, access or unconfigured rule
  entries. Of 1,554, 27 fold into recorded owners, 201 bindings or
  output entries and five archive entries lack stronger evidence, and
  seven were set aside by sampling. The rest map to queued owners.
  A blank caller screen differs from a search finding no direct caller.
  The independent callback review in `runtime_review.tsv` accounts for
  excluded sibling targets and probe hits outside the queue.

Refresh the [graph](graph.md) and [runtime evidence](runtime_effects.md)
first. The [sampling tool](../tools/sampling.py) reads the original queue
and markers from Git at the baseline revision. Use the corresponding
graph inputs when reproducing the expansion.
Run from the repository root with the pinned assets available.

```sh
python3 -B tools/unvisited.py
python3 -B tools/lua_scope.py
python3 -B tools/npc_scope.py
python3 -B tools/sampling.py
python3 -B tools/runtime_worklist.py
python3 -B tools/test_runtime_worklist.py
```

Regenerate the TSV after moving files or adding records. The counts
above describe the expansion snapshot. Keep the audit inputs and their
limitations separate from proof of gameplay parity.

The [definition property assignment review](property_assignments.md) lists
four pending reference assignments outside this queue and the data needed
to connect each to gameplay.

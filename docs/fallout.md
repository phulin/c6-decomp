# Plot fallout and reactor counters

The [function records](functions/fallout.tsv) cover Linux XP2 code reached from
the world turn path described in the Linux turn progression research. Branches,
event arguments and sentinel values come from the pinned library disassembly.
The tests use synthetic inputs. No engine comparison was run.

Bind one `world::Fallout` to the world turn manager. Supply the global damage
parameter and call `OnMapInitialized` after creating the dense map. The map
callback recreates plot records. The separate `Reset` clears the reactor list.
Plots remember whether they prevent work even after their countdown expires.
Only an active countdown makes that restriction observable to callers.

At `0x29a8690` active plots lose one turn in map index order. Each changed
plot sends the signal and report before querying the local observer. The
visibility report includes zero on a hidden plot. Adding turns only emits the
visibility report when fully visible. Direct setters and removals skip that
report. Subscribers receive the saved countdown and work flag.

The unit end pass at `0x2ba79e0` reads the current map and damage override.
The plot's separate event-turn property remains a supplied input. The test
`test_bound_fallout` follows a unit through creation, exposure and expiry.

Reactor records keep insertion order. Removal, accident stamps and age resets
affect the first matching plot. Building lookup uses supplied XP2 rows with
resolved base indices. The host supplies district and city queries, resolves
the owning city for repair and consumes reports. Disaster selection and
population of the city worker's plot view are separate calls.

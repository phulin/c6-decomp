# Storms, droughts and one-off events

Gameplay uses one RNG stream for site selection, names, effects, movement and the next event.

## Inputs

Optional subscribers receive immediate notifications, reports, feature and improvement changes, yield changes and per-player damage. The callee receives the same gameplay RNG. Site IDs index append-only collections. A triggered drought projects its plots and active flag into the yield map and stores that index for expiry.

## Weather history and active lists

* Construction sets event type and severity to −1 and start turn to zero. Storms and droughts start active. XP2 leaves those fields unwritten until event setup. Copying a site duplicates its name and vectors. Moves use standard C++ storage transfer.
* Active lists contain indices into the full history. A list rebuild walks each history in insertion order. Storms and droughts keep their active flags. A one-off requires a definition and a signed 32-bit `start_turn + duration` strictly greater than `turn + 1`. This rebuild uses raw definition duration.
* First and next return the listed ID, with -1 for an absent entry or successor. An active index resolves the listed ID before returning a site. Unfiltered active counts use list size.
* Plot queries take the first matching active footprint. A storm computes its footprint from the current plot. Droughts require an active flag and use their stored plots. Plot-list lookups by ID clear the output on a missing record. The drought and one-off copies preserve duplicates and order.
* The inner-disk visitor records each eligibility result and appends only accepted plot indices. The outer-ring visitor records both arrays in full. The ring search can then distinguish invalid positions from a clipped map edge.

## Selection and lifetime

* Otherwise positive scores admit plots in ascending index order. Choice uses the 16-bit candidate count, ignoring the relative scores. A storm with fewer than three hexes asks for zero required tiles and cannot start automatically. Three through eighteen ask for one, and larger storms ask for two.
* The footprint search validates complete inner disks and a contiguous clockwise run on the outer ring. The branch at `0x29717e4` compares the result size including the disk to the remaining ring count, then appends at most one prefix plot. Droughts exclude previous storm hits even after deactivation.
* A storm's first direction draw precedes its name. The initial registration copies the storm before effects mutate the temporary hit list. Later moves update the stored list. Movement chooses fresh weighted neighbors, spending one movement point on valid terrain and two otherwise. A failed cost check still consumes the choice. The final turn uses half strength. The saved direction is rolled separately after the endpoint is appended. Only the first matching start turn, type and start plot in history receives the updated endpoint, direction and totals.
* Drought damage runs once. Speed scaling applies to the drought end turn. Expiry notifies before clearing active state. Storm movement follows expiry, then active one-offs apply or retire in a snapshot of ID order. A one-off's repeated effects leave its original history totals unchanged.
* Damage windows include both endpoints. Storm lowland overrides replace the scaled chance. One-off yields accept equality with the draw, then apply damage and the first resolved improvement placement. Global footprints contain every plot in index order. Positive extra yields subject to removal each consume a roll, even at 100 percent.
* Storm and drought notices test whether any footprint plot is revealed. One-offs combine into the **last** pending entry of the same rule within the compilation radius. The first plot of each group stays fixed. Global messages reach all living majors without a location. Other groups test revelation of their stored plot. The queue clears after delivery.

## Evidence

The local research under `c6-re/evidence/linux` includes the round random-event trigger and storm exports, positive-storm lifetime, model and dependencies, and drought-dependency-source1 through source4. Disassembly clarifies the different selectors at `0x264cda0` and `0x263ce80`, the copied storm at `0x296d2fe`, the one-off effects at `0x296faf0`, notification grouping and flushing at `0x2970410` and `0x29724d0`, and yield removal at `0x2dd39d0–0x2dd3dcc`.

The active-list queries and counts follow the matching ELF at `0x29691f0–0x296a894`. The operator-specific predicates and visitors are at `0x2972da0–0x29733b8`. The native reconstruction includes the direction label lookup at `0x29719e0` only because storm notification at `0x296e330` depends on it. Presentation and logging are excluded.

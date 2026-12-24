# City commands

The command manager uses a registry shared across
cities.

## Registration and dispatch

The XP2 initialization calls at `0x2d77d86` through `0x2d77da9` give this
order. The table uses the hashes in the request constructors and handlers.

| ID | Hash | Handler | Coverage |
| --- | --- | --- | --- |
| 0 | 0x58dbb288 | XP2 Purchase | Existing purchase paths |
| 1 | 0x8abcccc1 | RangeAttack | [City and district ranged strikes](city_range_attack.md) |
| 2 | 0x8d20552a | SetFocus | Both modes |
| 3 | 0x2b759233 | ManageCitizen | Plot locks |
| 4 | 0x7b72d9ea | XP1 Destroy | [Keep, Raze, both liberation choices and Reject](city_transfer.md) |
| 5 | 0x28a1a8d9 | WMDStrike | Slot only |
| 6 | 0xb894d3b7 | SwapTileOwner | Same-player annexation |
| 7 | 0xd79111d4 | NameCity | Slot only |

A new registration takes the next vector index. Replacing a handler with the
same hash retains the index. GetHash checks the index first, then accepts a
known hash passed as the 32-bit argument. Unregistered hashes return
0xffffffff.

CanStart checks for an active owner, strategic phase permission and a paused
human before resolving the request ID. Preview skips those gates. Start
looks up the ID independently, calls the handler and asks it whether to update
the owner's end-turn blockers. The local boolean returned by Start conveys
execution or creation success. The native method returns void. A handler can
request a blocker update even after a local failure. The Destroy handler can
retire the city during a transfer. In that case the update uses the saved
owner.

The three citizen and tile handlers return false for the blocker query.
Their base completion event 0x1d103404 only goes to the local owner.

## Workers and focus

Each write reallocates workers and reports 0xe808a01e even if the value stayed
the same. The [city AI](ai_cities.md) makes a mode-zero request only when
its desired food focus changes and invokes Start directly.

ManageCitizen requires kind 5. Admission asks for the center and all
workable plots, independent of the requested location. The result contains
parallel lists of map indices, total workers, capacity and forced workers
under keys 0x7341ab55, 0xe0f3226c, 0x21864f9f and 0x1e46e15e. Preview
can populate all four. Execution converts the plot to a city index. The
inverse index recognizes four rings, while the ordinary worker array holds
only three and the center.

`GameCore::City::Citizens::GetPlotWorkers` reads the parent city's current location
and the map's wrap flags. Its coordinate overload goes straight to the
inverse index, even if the target lies outside the map. Its plot overload
uses the resolved plot's location. Missing worker slots give zero.
`IsPlotWorked` tests whether the sum of ordinary and forced workers is
positive. `IsPlotForceWorked` tests the forced count alone. The preview
queries both counts by plot. On a narrow wrapped map, two visits to the
same plot read the same worker slot.

Subtract forced workers on other present plots from population. With no
population left for the target, leave workers alone. Otherwise increment
the forced count or cycle to zero at capacity or the available population. Reallocation compares
new totals with the previous ordinary counts, so a plot can report twice.
The handler reports 0xc2f385c0 / 0x15d11e18 at the city center even if a
resolved plot was outside the worker array.

## Tile swaps

Kind 6 admission scans the city rings. Preview stops at the first eligible
tile and leaves the result untouched. Normal validation collects all
eligible indices under 0x7341ab55. Start checks the requested location and
the culture component checks it again before calling
[AnnexPlot](found_city.md). Start itself does not check the kind.

The donor must be another city of this player, without a pending conquest
or raw occupation. A district or one-per-city improvement blocks the swap.
The plot must be within three tiles, next to the receiving city's territory
and away from every other city center. When the economic mode allows this
player, industries and corporations are excluded.
The founding world applies the ownership and working-city changes, updates
the acquisition counts and reallocates workers in both cities.

## Evidence

The command flow and constants come from the pinned Linux XP2 ELF with
SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The archived action under
`c6-re/artifacts/native-small-citizen-assignment-1/action` includes
`citizens-setup.json`, `citizens-result.json` and phase 1, 3 and 4 snapshots.

# Culture, civics and tourism

`Simulation::Civics` takes a resolved civic graph and independent player culture records. IDs are signed collection indexes. One culture is 256 signed Q8 ticks. The `CultureTurn` overload of `DoCulture` takes yield sources, optional policy state and a tourism world for majors. The integer overload retains the earlier civic-only path with final yield and resolved transitions. Use `CanProgress` separately from direct queue edits.

## Linux XP2 evidence

The entries below are module-relative addresses in Steam build 15296837 of `libGameCore_XP2.so`, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. They identify the disassembly used for this implementation.

| Operation | RVAs | Observed behavior |
| --- | --- | --- |
| Game availability, lookup, count and prerequisites | `0x2978310`, `0x2978330`, `0x29783c0`, `0x29785a0` | Prefer a positional match, then the first matching node. Inactive nodes retain prerequisites. Missing nodes give an empty range. The definition count sizes the player vectors in reset at `0x2a6f5e0`. |
| Game and player cost, maximum era | `0x29783d0`, `0x2a73d00`, `0x26ade70` | Whole node cost of −1 falls back to the definition. Apply era change by chronology, then speed. Clamp nonpositive Q8 before whole conversion. A missing node returns −1. |
| Ownership, progress, boost reads and acquisition | `0x2a73e70`, `0x2a73d20`, `0x2a76710`, `0x2a764b0` | Reads mask inactive nodes. SetCivic writes the raw bit before the activity test. Repeat counts increase only for active repeatable reacquisitions. |
| Counts, percentages and remaining choices | `0x2a77590`, `0x2a77500`, `0x2a77ee0`, `0x2a7d540` | Completed count checks ownership across definitions. Percentage counts the game iteration vector over the definition count. Skip absent definitions. Repeatable entries keep the tree open. |
| Visibility, eligibility, current choice and queue changes | `0x2a773d0`, `0x2a77300`, `0x2a72420`, `0x2a73c00`, `0x2a73ed0`, `0x2a74130`, `0x2a80560`, `0x2a80730` | One known prerequisite reveals a hidden civic. All are needed to progress. A single front insertion removes the first match. Bulk insertion removes all overlaps on the lower priority side. |
| Turns left and path estimate | `0x2036610`, `0x2a73c40`, `0x2a73c60`, `0x2d57990`, `0x2a73d90` | The current query returns −1 for an empty queue. A specific target reads culture yield before testing its ID. Include signed overflow, even if negative. Sum each prerequisite path, counting common ancestors again. Negative turns use ten times the whole cost. |
| Current and targeted progress changes | `0x2a774c0`, `0x2a72450` | Unavailable targets bank the delta. Strict excess replaces prior overflow. |
| Stored culture and tourist counts | `0x27cb400`, `0x203f060` | GetLifetimeCulture copies all 32 Q8 bits via the fixed-point copy constructor and assignment. GetStaycationers reads the signed count without recomputing it. |
| Absolute progress, lifetime culture and domestic tourists | `0x2a76d90`, `0x2a77240` | Cap at cost, store, then credit only a positive difference to lifetime culture. Recompute staycationers from whole lifetime culture divided by the parameter, minus outgoing tourists computed after the lifetime gain when a tourism world is present. The older path uses a supplied count. A nonpositive divisor gives zero. On completion acquire, reset progress, set flag and ID, and remove the acquired prefix if current. |
| Turn state queries | `0x27cb5b0`, `0x27cb5c0`, `0x27cb5d0` | The completion flag, signed civic ID and government consideration flag are independent reads. The ID remains readable after the flag clears. |
| Culture phase and end turn | `0x2a71e10`, `0x2a736c0` | Culture resets the completed ID and government consideration, then consumes overflow once. No selection banks the total and sets the completion flag. Ending anarchy or starting a dark or golden age also sets it. End turn clears only the flag. |
| Inspiration eligibility | `0x2a77600`, `0x2842910` | First matching definition checks referenced object prerequisites. A boosting technology must be unknown with its prerequisites known. Otherwise boost kind 33 checks available unique districts. |
| Inspiration award and reversal | `0x2a76770`, `0x2842cd0`, `0x1fe55e0`, `0x1fe7310`, `0x2a776e0` | Direct triggering has independent guards. Mark before definition lookup. Convert the whole nominal award to a Q8 ratio, multiply by 100, add the modifier, scale and truncate again. Limit to remaining cost. Reversal clears the boost and all progress without reducing lifetime culture. |
| Random grants and removal | `0x2a77740`, `0x2a779e0`, `0x2a77cc0`, `0x2a77e50`, `0x28428c0`, `0x2a81180`, `0x2a9b3b0` | Build the pool once. Villages choose earliest eligible chronology using game iteration, then draw from era reference order. Each removal draws once with a 16-bit bound and preserves order. Free civics use currently eligible unowned choices. |
| Acquisition listener | `0x2a794e0` | A major's completion can set nonmajor, nonbarbarian progress to cost minus one. At least half of alive majors must own the civic, rounded up with minimum one. |

## Player initialization and reset

`GameCore::Player::Culture::Initialize` at `0x2a71d60` binds a live player before assigning
the archive ID. Participants use component type `0x17` with instance zero
and the low 16 bits of the player ID. Other players get `0xffffffff`.
Both paths call reset. The parent and archive ID survive reset. At
`0x2a71e00`, uninitialization clears only the archive ID. Keep the player
alive while accessing it through `GetPlayer` or `EditPlayer`. The host
invokes initialization and owns the policy state. The convenience
constructor taking a civic graph still allows unbound synthetic fixtures.

`GameCore::Player::Culture::Reset` at `0x2a6f5e0` takes the player's separate
[policy state](policies.md) and the two definition sets. The culture
constructor's archive field registrations identify the purchased policy
flags, the two alliance caches and the other reset fields. The adoption
turn starts at zero. The anarchy end turn and policy change turn start at
−1. Government and policy flags clear except for bans. At `0x2a6f850`
the ban vector is resized without first clearing, retaining the common
prefix when the definition count changes.

Reset also clears the civic queue, progress and completion state, initializes
64 tourism records and sets all dominance forecasts to −1. Each supplied
great work object index receives a zero modifier and a clear no-tourism
flag in collection order. The intolerance multiplier starts at 256 Q8 ticks
and both automatic theming slot thresholds start at the maximum signed
32-bit value. The simulator keeps its owner and external manager bindings.
The reset and repeat-reset tests derive from disassembly.

The explicit completion setter at `0x2a75230` writes the flag and sends
event `0x0a981150` every time, preserving the completed civic ID. A policy
slot addition or current-government modifier adjustment uses this setter.

## Queue reports and grants

Both queue setters mutate the queue before calling the player observer. A changed selection sends progress event `0xc5613042` with the front ID, then queue event `0xac2769a3` for the player. Clearing the queue reports −1. Replacing the same front to drop a tail sends only the queue event. Identical batches are silent. For different batches, the append path at `0x2a7424b` always jumps to the progress report at `0x2a74330`, even when overlap removal leaves the original queue intact. [Technology research](research.md) checks the front on append.

Bind `GameCore::Player::Culture::effects` and `owner` to each player for acquisition effects. At `0x2a764b0`, active grants send the player and AI signals, request unit and district cost updates, then share inspirations with other alive majors on the same team in manager order. The global acquisition signal follows the team pass. The AI signal is an external subscriber boundary. No strategy is chosen. Keep the borrowed roster and effects alive during nested callbacks.

At `0x2a76770`, the first matching definition sends event `0x3feaad02` and notification `0xf94c970d` with the civic, pre-trigger whole progress and source. The game signal follows when a game is present. Use the saved Q8 progress to cap the award, even when a callback changes current progress. Modifier changes wrap at 32 bits (`0x2420870`, `0x2a81170`). Team awards use source 6, random era grants use 2 and [village effects](village.md) supply their own source.

The village scan counts null row references for the earliest era, then requires a live reference for pool membership. Supply `boost_refs` for explicit row collections or omit it to infer references from matching definitions. Random removal ignores weights and moves full records on erase. Grant callers stop at exhaustion. Empty direct draws are rejected locally before consuming RNG. At `0x2a77e00`, free civic grants run policy obsolescence once after the whole batch, including zero draws. Pass the same paired policy bindings as for a culture turn.

## Prerequisites and culture bomb triggers

For units and improvements, supply the ordered nullable prerequisite names
in `GameCore::Game::Culture::unit_civics` and `improvement_civics` plus each civic's
type hash. At `0x2a77f50` and `0x2a78150` an absent unit or improvement
fails. A null prerequisite or unmatched hash succeeds. The first matching
civic is checked through `HasCivic`, including its graph activity.

Building and district queries at `0x2a78050` and `0x2a78250` read the
current context's definition repository and registered game Culture component.
A missing target fails. A null prerequisite or unresolved name passes. The
first matching civic hash in insertion order supplies its collection index
to `HasCivic`. Feature unlocks at `0x2a783c0` also take the first match and
return -1 when absent. Both government and policy lock checks return true,
including for -1.

The three culture bomb trigger types share one ordered list. Additions
preserve duplicates. Removal erases the first entry with the given raw type
and capture flag. District lookup at `0x2a78aa0` resolves each row through
`GetBuildDistrict`, including the player's replacements. With an output
pointer, a match allowing capture takes precedence over an earlier match
that disallows it. A miss leaves the output untouched. The conversion
flag is independent. [Builders and construction](builder.md#culture-bombs)
read these triggers at the time of the action.

The [single-trigger effect](../tests/GameEffects/Effects/Culture.cpp) at `0x2343a00` accepts the argument processor's
indices for `BuildingType`, `DistrictType` and `ImprovementType`, in that
order of precedence. `CaptureOwnedTerritory` defaults to true. Applying an
empty selection succeeds. The effect does not support removal. The
all-districts effect walks definitions on both apply and remove, skipping
internal rows and city centers. Supply both flags on each `ZoningDefinition`.
Each eligible type contributes one trigger allowing capture of owned tiles.

## Activation and tourism

The activation sites at `0x2a71e3b`, `0x2a71e84`, `0x2a71ee7`, `0x2a71f99` through `0x2a71fc3` and `0x2a7208b` through `0x2a720f0` establish the order below. The local XP2 inventory identifies each callee. The tests in `CheckActivation` observe the state between calls.

1. Majors save their domestic tourists. All players reset the completed ID and the government consideration flag. A nonnegative anarchy end turn means anarchy is active. At or after that turn, clear the end turn, report the transition, set the completion flag and install the pending government. The existing policy module handles rebuilding and signals. The same setter used by [queued commands](civics_commands.md) sends the government event and prompts after successful installation.
2. `CalculateCultureYield` at `0x2a736e0` returns zero during anarchy. Otherwise it adds the city, belief, token and tributary yields, whole delegation and embassy totals and the rate change. The tributary and Great Person percentages apply first. With a nonzero result, divide 100 times the alliance amount by that result using Q8 division. Add this percentage to the modifier. `GetCultureYield` at `0x2a723d0` applies the combined modifier to the original base.
3. Apply overflow and civic progress. For a completion, the event and notification precede the flag, completed ID and queue removal. A valid progress update also checks government notifications. An unavailable target banks the delta and sends the same event as a changed culture rate.
4. Majors record tourism in city order, then parks. They apply tourism, distribute tourists and check dominance before saving the new visitor total. Those operations are `0x2a725c0`, `0x2a726a0`, `0x2a727f0` and `0x2a72a70`.
5. If the completion flag is still clear, a dark or golden age on the first turn of the era sets it. Remove obsolete policies and report each removal after its signal. Then check [government notifications](blocking.md), send the choose-civic notification and dispatch the final event. Repeated prompts are intentional. The recipient decides which notifications to keep.

`TourismWorld` borrows the active major and the manager's ordered alive majors. The ever-alive count is separate. The contact mask belongs to each major. Trade route and open border queries are relative to the active player. Each record points at a live culture object so a visitor change alters the origin's domestic tourist count immediately.

- At `0x2a78be0`, religious tourism can be reduced twice, truncating each whole percentage calculation. The full-religious override skips the target's reduction only. An enhanced city's minimum era is compared to the target's chronology. Trade, borders, conflicting government, monopoly and overall changes apply to the positive Q8 city sum with a −100% floor. The stored alliance amount is added last. The contact loop refreshes it for each met major. Only IDs 0 through 21 can receive accumulated tourism although reset allocates 64 slots.
- `0x2a79960` sums theoretical demand from each destination the origin has met. Divide each destination's accumulated whole tourism by the movement parameter and the ever-alive count before summing. `0x2a791b0` scales an individual count down proportionally when demand exceeds citizens. `0x2a79140` writes the new count and credits the origin with the old count minus the new one. `0x2a77240` recomputes these counts when lifetime culture rises.
- Plot totals accumulate across records. Distribution first clears old visitors, includes all foreign alive majors regardless of contact, and sorts plots by descending tourism. Above 28 entries, median partitions can reorder equal totals. The depth-limit heap chooses the right child on ties. Each plot receives a rounded proportional share with a minimum of one while tourists remain. The first receives any remainder. The native anonymous visitor entry has player ID −1.
- Victory counts only visitors from met foreign majors. Ties against a rival's domestic count preserve both dominance and turns. For a deficit, `0x2a792e0` requires previous visitors and a positive net rate. It divides the deficit plus one by that rate, then adds one. `0x2a79360` takes the maximum for other teams, returning −1 if any rival has an unknown forecast. With culture victory enabled and no winner, forecasts from zero through ten trigger notifications.

The counter at `0x2421950` uses signed 32-bit wrapping, consistent with
`c6-re/docs/linux-civic-research-effects.md`. The religious, overall and
extra trade route modifiers feed `ComputeTourismOn`. The separate
government intolerance adjustment at `0x2a7c630` compares the **number
of slot rows** for two distinct governments, regardless of each row's
slot count. Its multiplier at `0x24217c0` adds a whole change in Q8.
The tourism path reads the government definitions directly. See
[tourism](tourism.md) for live Great Work and favor calculations.

## Archived observations

Tests encode selected field values from original player streams. Both local gameplay catalogs have SHA-256 `c880adaedcfd6da7808302b3b76bb9cad7d3188b35ae78e780cff7b56e04477e`. The defaults for later and earlier eras are +20% and −20%, and culture per citizen is 100. Each player record had 61 entries per civic array. The read-only catalog at `c6-re/artifacts/linux-village-research-boost/native-3/rules/gameplay.sqlite` supplies the tourism defaults of 200 per movement, 50% different religion reduction, 25% each for trade and open borders and a conflicting government multiplier of one. Its `Types` rows identify the notification hashes.

- `c6-re/evidence/linux/civic-native-batch-28119.json` identifies the Code of Laws captures. In the archived action directory, player 0's acquisition, inspiration and progress arrays start at byte offsets 14486, 14795 and 15104. The two direct changes of 2560 Q8 advance progress from zero to 2560 and, in a separate case, from 3840 through completion. The latter leaves zero progress, 5120 lifetime culture, 1280 overflow, the acquisition bit and completion markers set, and an empty queue. Player 62 gains 4864 progress and lifetime culture. Tests invoke that listener separately. The four gameplay random records are identical.
- In `c6-re/artifacts/linux-village-research-boost/native-3/action`, compare player 0 between `village-entry-before` and `village-entry-completed`. State Workforce, index 4, gains the inspiration flag and 6912 Q8 progress and lifetime culture. Code of Laws stays selected. The 40% award on cost 70 becomes 27 whole culture after ratio conversion.
- Gameplay RNG changes from seed `0x2b40c539` at call 614 to `0x997a752c` at call 617. The test conditionally uses the final draw, starting from `0x882344df` at call 616 with Ancient references in definition order. Both the second and third draw select index three with a bound of six. The endpoints alone cannot identify the reward draw or establish the pool order.

## Limits

The rest of the tests use instruction-derived cases. No engine ran for this work. The model assumes valid resolved references, aligned definition arrays and positive costs for inspiration calculations. A zero-cost inspiration only marks the flag locally to avoid division by zero. Invalid reversal indices, inconsistent storage on progress writes, cyclic estimates and unsupported speeds are local input errors.

The activation and tourism cases are instruction-derived unit tests. They have no new live or archived state comparison. No RNG call was identified in these player functions. Supplied callees may have additional effects. Bind live city tourism through `TourismCity::live` or supply city values and a recording callback. Bind `TourismWorld::parks` for [live park recording](culture_operations.md) or supply the `record_parks` callback. City yield views, religion, diplomacy, government intolerance, economic and victory queries remain inputs. Supply government and yield values as of their use after any transition. Policy state and context must be supplied together, with turn and age flags from that context. Omitting them bypasses government changes and cleanup. Omitting the tourism world selects the nonmajor path. Zero tourism cost is guarded in the visitor calculation. A direct theoretical-demand division by zero is rejected locally.

[New-game construction](research_init.md) builds the graph and registers the two research-related boost listeners. Unit and district cost handlers, localized reporting and general event subscribers remain external. The caller invokes the acquisition listener independently. The tests do not replay full turns, all village effects or complete player streams.

The [research and civic modifiers](research.md#research-and-civic-modifiers)
bind boost adjustments, random civic grants and era effects to the live
culture component. Pass the same `CultureTurn` policy and tourism bindings
used during activation for random civic grants.

# Victory manager

`GameCore::Game::VictoryManager` owns two enablement bit vectors, a winning
team and type, ordered subscriptions sharing their requirement sets, and
an ordered vector of saved progress. The host owns the definitions, player
roster, game signals and gameplay effects. Call `Initialize` before registering
global defeats or players. The host must keep definition order stable and
allow a running signal callback to unsubscribe itself.

## Linux XP2 evidence

The addresses below are module-relative in the supplied Steam build
15296837 of `libGameCore_XP2.so`. The inspected file's SHA-256 was
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
These are instruction-derived observations of `GameCore::Game::VictoryManager`.

| Entry | RVA | Observed behavior |
| --- | --- | --- |
| Move defeat and victory requirements | `0x2a35400`, `0x2a356d0` | Copy the owner and type, plus the team constraint for victories. Transfer the shared requirement set and signal handle, leaving the source detached. |
| Constructor, IsInitialized | `0x2a31aa0`, `0x2a31db0` | Initially uninitialized with both winner fields set to −1. |
| Destructor | `0x2a31af0` | Release each handle and set together in reverse registration order, victories first. The player subscription goes last. |
| Initialize, Uninitialize | `0x2a31b30`, `0x2a31dc0` | First initialization hooks the player signal, resets winners and applies configuration over defaults, defeats first. Teardown clears flags and snapshots, then releases defeat and victory bindings. Winner fields survive until initialization. |
| InitializeGlobalDefeats, InitializePlayer | `0x2a31f00`, `0x2a32420` | Global entries use owner −1. World builder, barbarians and free cities return success before the validity test. A major adds victory subscriptions only for an unrepresented team before a winner exists. Non-global defeats follow for every accepted player. Missing sets are skipped. |
| Registration callbacks | `0x2a34340`, `0x2a34420`, `0x2a34540`, `0x2a34650` | Initialize a player or handle global defeat, team victory or player defeat. A changed set must be present and report that it is met. |
| CullRequirements | `0x2a32320`, predicates `0x2a346d0`, `0x2a346f0` | Unsubscribe state 3 and check state again during stable removal. Finish defeats before starting victories. |
| IsDefeatEnabled, IsVictoryEnabled | `0x2a32d40`, `0x2a32d90` | Resolve the definition and read its collection-index bit. |
| GetVictoryRequirements() const | `0x2003830` | Return the live collection in registration order. Culling, winning and teardown change the collection visible through the same reference. |
| GetDefeatRequirements, GetVictoryRequirements | `0x2a33ad0`, `0x2a33b80` | Return shared ownership of the first matching owner and collection index. |
| GetVictoryProgress, Fill | `0x2a33c40`, `0x2a340b0` | A matching live set takes priority over saved progress. A failed read still counts as found with both outputs zero. Fill clears its destination and visits live matches only, in team-map then definition order. |
| GetWinningTeam, GetWinningVictoryType, SetWinningTeam | `0x2a33790`, `0x2a33ac0`, `0x2a337a0` | The setter rejects −1 arguments and an existing winning team. Otherwise it returns true even when its handler does nothing. |
| HandleTeamVictory | `0x2a337c0` | Check the index and any distinct-major-team constraint. Append each live progress record before unsubscribing that entry. Release all victory bindings, store winner, signal, then report. |
| RetirePlayer, HandlePlayerDefeat | `0x2a32de0`, `0x2a32df0` | Retirement passes index zero. Notify eligible humans before unsubscribing the player's defeats. Remove the team's victories if no other alive teammate exists, then erase player defeats. Remove multi-team requirements if at most one distinct team remains among living other majors. Signal, report and optionally request the local diplomacy session. |
| HandleGlobalDefeat | `0x2a33e00` | Release victories without saving progress. Copy the alive-major list before processing individual losses, since listeners may change it. |

The definition collections' `Find` entries at `0x295c6e0` and `0x2907400`
prefer an in-range index and otherwise search by unsigned type hash. This
implementation assumes dense definitions with unique hashes. The handlers
use index-only `At` at `0x295c6c0` and `0x295c8e0`. The enablement flags
gate registration. Direct handlers do not recheck those flags.

## Game v22 victory record

At `0x2a31790` the manager writes version 3, winning team, victory hash and
the unsigned saved row count. Each row contains the team, victory hash,
current progress and total. All fields occupy four bytes. The definition
repository and host must agree on victory order. Live requirements and
enablement flags stay out of this record.

The reader at `0x2a31870` clears saved progress after reading the winner.
The instruction at `0x2a319a6` reloads the **winner** hash for each lookup
from stack offset `0xc`. The row hash consumed at `0x2a31983` occupies
offset `0x2c`. This can produce duplicate keys, and the first matching row
supplies progress. A winning team other than −1 disconnects every live
victory in order before reverse destruction. Defeats survive this step.
Post-load can bind defeats but skips new victories after a win.

The [game stream checks](game_stream.md) cover two archived empty records.
Nonempty progress, the different-hash case, truncation and a diplomatic
win after reload use synthetic inputs. The simulator accepts version 3 only.

## Defeat notifications

For a player who was ever alive, `HandlePlayerDefeat` starts with the capital.
If its coordinates fail `PlotCoord::IsValid`, search cities and then units,
in collection order. Both fallback searches require at least one unit
(`0x2a32eb0` and `0x2a32f72`). Delayed deaths still count. If all attempts
fail the last coordinate survives.

For each other living human, the host receives a `DefeatNotice` of type
`0x85ace716` through `notify_defeat`. A known player supplies location
(`0x8c468e3c`), player ID (`0xf06a2af2`), true (`0xa4e45887`) and
whether the recipient is at war and nonlocal (`0x2c48e22f`). Unmet players
use the default coordinate and separate city-state and general summaries
without the identity fields. Localization and delivery belong to the host.
A local opponent at war requests a session after the defeat signal and
report. The second local-player read follows Globals (`0x290ba20`) through
Game (`0x2661af0`) back to the manager (`0x2667920`), so the recipient can
change during the handoff.

## Stock player defeat

The Linux rules in
`c6-re/artifacts/linux-granary-growth/native-1/rules/gameplay.sqlite`
give `DEFEAT_DEFAULT` a TestAll set with one nonpersistent, non-inverted,
non-triggered `REQUIREMENT_PLAYER_DEFAULT_DEFEAT` and no argument rows.
The separate time defeat is global. For the player set, initialize
`PlayerDefaultDefeat` with the subject ID and unit names in collection order.
Return its `Bind` result from the host's `GetRequirementSet`. The host
provides current per-player collections, historical peaks and synchronous
destruction signals through `DefeatEffects`.

The Linux evidence files `default-defeat-live-units-{annotation,source,leaves}.json`
under `c6-re/evidence/linux` cover the test and unit predicates. Additional
XP2 instruction checks cover setup, event filtering and the shared
[requirement set implementation](requirements.md).

| Entry | RVA | Observed behavior |
| --- | --- | --- |
| PlayerDefaultDefeat::OnInitialize and name predicate | `0x237d3e0`, `0x2400440` | Reject owner −1. IgnoreUnits and IgnoreCities default to false. Empty UnitType selects UNIT_SETTLER. The first exact match supplies its index. NO_UNIT and unresolved names leave −1 for any unit. Subscribe city then unit unless individually ignored. |
| Test and city predicate | `0x237d810`, `0x2400670` | Owner −1 returns 3. A missing subject returns 1. Unless cities are ignored, any nonzero city peak makes cities decisive. A city without delayed death returns 1. Exhaustion returns 2 even with a living settler. |
| Typed and wildcard predicates | `0x2400680`, `0x24006c0` | When the city branch is skipped, ignored units or a zero unit peak return 1. Search for a unit that passes IsDead, delayed death and optional type checks in that order. A survivor returns 1, exhaustion 2. |
| IsDead, GetMaxDamage, IsDelayedDeath, GetType | `0x20a8dc0`, `0x2c27600`, `0x2004610`, `0x1fe4ef0` | Signed damage at least the maximum means dead. Dynamic property `0x7d3fc711` overrides COMBAT_MAX_HIT_POINTS. The host supplies the converted integer if present. Type is the definition index. |
| OnCityDestroyed, OnUnitDestroyed, destructor | `0x237da90`, `0x237dac0`, `0x237d770` | Ignore null or foreign victims and mismatched unit types. Otherwise invalidate using the current roster, including delayed victims. Release city then unit subscriptions. |
| SimpleRequirement initialization, invalidation and state change | `0x233abe0`, `0x233a290`, `0x233ad40`, `0x233b060` | Activate and test silently. Invalidation retests and stores state before notifying listeners on change. |
| SimpleRequirementSet initialization, change, TestAll and removal | `0x2336720`, `0x2337510`, `0x2337850`, `0x23375b0`, `0x2337000` | For the stock single member, 1 stays unmet. State 2 removes the member and leaves a met set. There is no initial notification. The changed set survives dispatch even if the manager releases its binding. |
| GetState, IsMet, TestAll::GetProgress and leaf progress | `0x2337150`, `0x2337160`, `0x2337720`, `0x233adc0` | Only 1 and 2 are reachable after successful player setup. Report 0/1 and 1/1 respectively. |

`Bind` creates a [SimpleRequirement leaf and TestAll set](requirements.md).
Supply an optional modifier object to preserve the same context and subject
on both. The resolved player ID still drives roster lookup. An invalid owner
yields no binding. The leaf owns the destruction subscriptions until its
last reference is released. The shared set handles pruning and dispatch.
No random draw was observed in these checks.

## Time defeat and diplomatic victory

The same Linux rules database binds `DEFEAT_TIME` to a TestAll set of
inverse score-victory enablement and the maximum turn. The stock
`VICTORY_DIPLOMATIC` set has one member and uses
`DIPLOMATIC_VICTORY_POINTS_REQUIRED` (20). Both mutable conditions subscribe
to the player begin signal at offset `0x990`. The [elimination host](elimination.md)
binds these definitions to the game's shared `player_turn_start` signal.
A living teammate's `GetStats()` resolves the current upkeep or roster
component at each query. The threshold getter at `0x206f320` reads the
signed word at parameter offset `0x2a8` without scaling.

| Entry | RVA | Observed behavior |
| --- | --- | --- |
| GameVictoryEnabled::OnInitialize | `0x237aa10` | A zero definition hash, missing game or disabled victory gives state 3. Enabled gives 2. The adapter caches this result and uses the shared leaf's definition inversion. |
| GameTurnMaxReached::Test and IsTurnLimitReached | `0x237a9d0`, `0x237a840` | Missing game interface gives 1. A nonpositive end turn gives 3. Otherwise return 2 from the deadline onward and 1 before it. |
| GameTurnMaxReached subscription, callback, invalidation and destruction | `0x237a8a0`, `0x23ffc90`, `0x237a9e0`, `0x237a950` | Retest on every begin signal regardless of player. Release the subscription with the leaf. |
| TeamDiplomaticVictory setup, callback, invalidation and destruction | `0x23f3f80`, `0x241aa60`, `0x23f41e0`, `0x23f4070` | Reject unresolved team −1. Retest for a valid player on the subject team. Unsubscribe on release. |
| TeamDiplomaticVictory::GetProgress and Test | `0x23f3e80`, `0x23f40f0` | Skip null and dead members. Shift each living player's signed Q8 points right by eight. Progress starts at zero and takes the maximum. The test succeeds permanently at the first member reaching the threshold. A missing team list leaves progress outputs untouched and returns state 1 from Test. |

`tests/GameCore/Player/Elimination.cpp` checks score enablement, the deadline, allocation-order
global elimination, living teammates with fractional totals, signal filtering
and the final 1/1 saved by the met set. Two explicit votes for the same
target in a [Congress](congress.md) session bring a teammate over the
threshold. Progress changes immediately and the next begin signal for
the team records the win. Separate processor tests below exercise the
same conditions across rounds.

## Test and integration limits

`tests/GameCore/Game/VictoryManager.cpp` uses a synthetic host to check setup, removal, rejected
operations, live and frozen progress, and the state seen by callbacks.
The two-member team test checks weighted progress while one condition is
unmet, a transient trigger that does not win, and the saved 1/1 after a
subsequent permanent success.
The supplied `c6-re/evidence/linux/victory-requirements-before-31769.json`
describes a two-team input and explicitly lacks native test results.
There is no live or archived outcome comparison for these functions.

The host supplies converted configuration, definition hashes, additional
requirement sets, unbound signals and diplomacy. Game scope uses owner −1.
The host resolves the same context and subject for each set. Supply team-map
iteration order to `Fill`. Full match shutdown remains external. No direct random draw was found in the manager or the
conditions above. Effects may consume RNG.

## Team score and domination

[TeamWorld](../include/GameCore/Game/TeamVictory.hpp) binds the initializer's player
lists, city records and transfer flags to [two victory requirements](functions/team_victory.tsv).
The elimination host uses each living major's active `PlayerUpkeep::scoring`
and the 11 XP2 `ScoringLineItems` priorities. The priority getter at
`0x2525550` reads a signed word. The comparator at `0x2408970` calls
it twice before the signed comparison. For different definitions replace
`teams.tie_breakers` and the players' score categories together.

`TeamHasHighestScore` sums integer scores in wrapping Q8 for living majors
on each team. Player starts and both game turn boundaries refresh the
result. In a tie, XP2 sorts line items by descending priority. At
`0x239387a` the transform captures the address of the subject team.
Its callback at `0x2408c90` uses that same team to select players for
every tied row while retaining each row's own team ID. This leaves the
tie intact for stable scoring inputs. The lowest signed team ID wins.
The regression gives the higher ID a larger raw line item to test this.

`TeamDominationVictory` counts original capitals founded by any major
that was ever alive. A capital flagged for delayed death counts only during a
transfer. Each living major with a peak city count of zero adds one to
the target and prevents victory in the presence of an opponent. A team
with no living opponents wins immediately. Missing teams and empty
rosters yield no progress and leave output arguments unchanged.

Direct tests use synthetic scores and live simulator rosters. The pinned
instructions establish the comparisons and callback order. No archived
victory trace was used for these checks.

## From round start to the winner

The stock definitions in the Linux rules database and the research archive
`native-arena-minimal-cache-producers/game-projections/victory-progress-source.json`
give `REQUIREMENTS_SCORE_VICTORY` a TestAll set. Maximum turn comes first
with weight zero. Highest team score follows with weight one. The leader
can therefore have 100/100 progress while the set is unmet. The host builds
these two leaves locally. Registration, invalidation, pruning and progress
use the shared requirement code.

At `0x23932d0` the ranking subscribes to player start, round start and
round end in that order. The turn processor dispatches offset `0x708` at
`0x2a0c71c` after world upkeep and offset `0x750` at `0x2a0c9b1` before
autoplay. The first activation dispatches `0x990` at `0x2ba0b90`, before
the score cache write at `0x2ba0ba2`. Thus the new round's ranking can
change before any player reaches the deadline check.

After saving progress and releasing victory subscriptions, the manager
writes the winner and dispatches `0xc00` at `0x2a33a5f`, before reporting.
The [era manager](eras.md) subscribes at `0x2995d02`. In the last era
it clears active dedications and both ages for every living major.

The synthetic [processor tests](../tests/GameCore/Player/Elimination.cpp) use three human
players on two teams, live era scores and a shared Congress session.
They check the cache across two full rounds and the first activation on
turn three, an agreement that puts a teammate over the diplomatic threshold,
and the removal of all active and waiting majors when score is disabled.
They also check reactivation, external upkeep, paused and duplicate
completions, frozen progress, signal ordering and unchanged gameplay and
map RNG seeds and call counts.
The host supplies the awards and votes and initiates Congress resolution.
There is no recorded XP2 comparison of the outcomes or RNG.

## Player victory requirements

The [player requirement records](functions/victory_requirements.tsv) map
four leaf types to the pinned Linux XP2 functions. The existing
`victory_requirements_initial.rs` identifies the tourism receiver. The
direct cases in `tests/GameCore/Game/VictoryManager.cpp` use synthetic player and team state.

* Tourism compares incoming tourists with the subject's domestic tourists.
  Progress caps at the domestic count, but a tie fails the test. Self and
  non-major subjects pass with progress 1/1. Every major turn refreshes it.
* Science compares the complete signed fixed-point values. Progress shifts
  each separately to whole points and leaves the numerator uncapped.
  Forward `Stats::science_changed` to `VictorySignals::science_changed`.
* The ranking check visits victory definitions in order. It compares
  single-precision progress fractions across teams and rejects a tie.
  Missing progress gives 0/0, which cannot satisfy the ordered greater-or-equal
  comparison. A missing definition list yields NotMet.
* Close-to-victory checks use the caller's diplomatic threat judgment and
  refresh on the observer's turn. The host supplies the judgment for each
  pair and forwards turn events through the shared relation signals.

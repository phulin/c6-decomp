# Victory manager

`c6::victory::VictoryManager` owns two enablement bit vectors, a winning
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
| Constructor, IsInitialized | `0x2a31aa0`, `0x2a31db0` | Initially uninitialized with both winner fields set to −1. |
| Initialize, Uninitialize | `0x2a31b30`, `0x2a31dc0` | First initialization hooks the player signal, resets winners and applies configuration over defaults, defeats first. Teardown clears flags and snapshots, then releases defeat and victory bindings. Winner fields survive until initialization. |
| InitializeGlobalDefeats, InitializePlayer | `0x2a31f00`, `0x2a32420` | Global entries use owner −1. World builder, barbarians and free cities return success before the validity test. A major adds victory subscriptions only for an unrepresented team before a winner exists. Non-global defeats follow for every accepted player. Missing sets are skipped. |
| Registration callbacks | `0x2a34340`, `0x2a34420`, `0x2a34540`, `0x2a34650` | Initialize a player or handle global defeat, team victory or player defeat. A changed set must be present and report that it is met. |
| CullRequirements | `0x2a32320`, predicates `0x2a346d0`, `0x2a346f0` | Unsubscribe state 3 and check state again during stable removal. Finish defeats before starting victories. |
| IsDefeatEnabled, IsVictoryEnabled | `0x2a32d40`, `0x2a32d90` | Resolve the definition and read its collection-index bit. |
| GetDefeatRequirements, GetVictoryRequirements | `0x2a33ad0`, `0x2a33b80` | Return shared ownership of the first matching owner and collection index. |
| GetVictoryProgress, Fill | `0x2a33c40`, `0x2a340b0` | A matching live set takes priority over saved progress. A failed read still counts as found with both outputs zero. Fill clears its destination and visits live matches only, in team-map then definition order. |
| GetWinningTeam, GetWinningVictoryType, SetWinningTeam | `0x2a33790`, `0x2a33ac0`, `0x2a337a0` | The setter rejects −1 arguments and an existing winning team. Otherwise it returns true even when its handler does nothing. |
| HandleTeamVictory | `0x2a337c0` | Check the index and any distinct-major-team constraint. Append each live progress record before unsubscribing that entry. Release all victory bindings, store winner, signal, then report. |
| RetirePlayer, HandlePlayerDefeat | `0x2a32de0`, `0x2a32df0` | Retirement passes index zero. After validation, unsubscribe all the player's defeats. Remove the team's victories if no other alive teammate exists, then erase player defeats. Remove multi-team requirements if at most one distinct team remains among living other majors. Signal, report and optionally request the local diplomacy session. |
| HandleGlobalDefeat | `0x2a33e00` | Release victories without saving progress. Copy the alive-major list before processing individual losses, since listeners may change it. |

The definition collections' `Find` entries at `0x295c6e0` and `0x2907400`
prefer an in-range index and otherwise search by unsigned type hash. This
implementation assumes dense definitions with unique hashes. The handlers
use index-only `At` at `0x295c6c0` and `0x295c8e0`. The enablement flags
gate registration. Direct handlers do not recheck those flags.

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

## Test and integration limits

`tests/victory.cpp` uses a synthetic host to check setup, removal, rejected
operations, live and frozen progress, and the state seen by callbacks.
The two-member team test checks weighted progress while one condition is
unmet, a transient trigger that does not win, and the saved 1/1 after a
subsequent permanent success.
The supplied `c6-re/evidence/linux/victory-requirements-before-31769.json`
describes a two-team input and explicitly lacks native test results.
There is no live or archived outcome comparison for these functions.

Configuration conversion, definition lookup, other leaf tests,
world signals, diplomacy and player elimination remain external. Game
scope uses owner −1 as a registration key. For each scope the host resolves
the definition's requirement set with the same context and subject. The
caller supplies team-map iteration order to `Fill`. The host exposes one
local-player query for the manager and global lookups. Human notification
text and location searches are excluded. The standalone destructor invokes
teardown to avoid leaving callbacks into a destroyed manager. Saved-game
serialization and integration with the turn driver are outside this change.
No direct random draw was found in this manager. Effects may consume RNG.

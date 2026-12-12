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

## Test and integration limits

`tests/victory.cpp` uses a synthetic host to check setup, removal, rejected
operations, live and frozen progress, and the state seen by callbacks.
The supplied `c6-re/evidence/linux/victory-requirements-before-31769.json`
describes a two-team input and explicitly lacks native test results.
There is no live or archived outcome comparison for these functions.

Configuration conversion, requirement lookup and evaluation, signal
infrastructure, diplomacy and player elimination remain external. Game
scope uses owner −1 as a registration key. For each scope the host resolves
the definition's requirement set with the same context and subject. The
caller supplies team-map iteration order to `Fill`. The host exposes one
local-player query for the manager and global lookups. Human notification
text and location searches are excluded. The standalone destructor invokes
teardown to avoid leaving callbacks into a destroyed manager. Saved-game
serialization and integration with the turn driver are outside this change.
No direct random draw was found in this manager. Effects may consume RNG.

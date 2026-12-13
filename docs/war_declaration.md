# Declaring war

[Function records](functions/war_declaration.tsv) cover the declaration
statement, SetWarState action, player legality and team and individual
declarations. The [treaty manager](treaty_terms.md) owns SetAtWar and the
peace mutation. No player strategy or response selection is included.

## Connecting a game

Construct `diplomacy::WarContext` with the shared `deals::Context`. Set
`game.treaties` and supply the current turn, player team and status fields,
treaty living order, relation player pointers, living majors and minors.
Keep these views consistent with the [diplomacy manager](diplomacy.md).
Fill the war rules by diplomatic action hash. Load action and civilization
indices, bans, denouncement requirements, durations, era chronology, tier
three government hashes, conversion flags and broken promise turns.
Supply the minor war action index when the rules support it.

Call `WarContext::Bind(sessions)` after setting the optional contact and
envoy managers. It installs the two diplomacy handlers and the treaty
legality and action callbacks. With envoys it shares the deals context,
binds their war and peace callbacks and connects influence checks and unblocking. With contacts it binds
the first meeting used by SetAtWar. Keep managers, rosters and callbacks
alive and stable throughout synchronous processing.

* Territorial war uses the game map and the relation sources' city lists.
  Each city of the declaring player counts once if any opposing city is in
  range. Two cities within ten tiles are required by the stock XP2 rules.
* Liberation and reconquest use the target's city transfer occupation
  cache. Liberation checks occupied cities of living major friends and
  allies. Protectorate checks living minors' suzerains. Golden age war
  needs the loaded commemoration index and the live era manager.
* Optional governor managers must include foreign sites in city roster
  order. Expulsion, notification delivery, signal subscribers and reports
  need host bindings. Bind the declaration signal for downstream effects
  such as grievance changes. With no contact manager, treaty contact and
  relation visibility hooks remain available.

## Dispatch and ordering

The local initiator of an initial declaration sends an action with bit
zero set to suppress a second session. A nonhuman recipient queues an
acknowledgement. Other cases delegate to the ordinary statement handler.
XP2 registers 22 statement IDs at `0x2919130`. Only eleven override the
default surprise cause in `0x2918ea0`, even though the action can issue
distinct joint notices.

The SetWarState action rejects self-targets. Its joint flag skips both
denouncement and cause checks in the first legality query. A joint action
still checks team, pact, bans and the minimum peace duration. An ordinary
action rechecks legality in DeclareWarOn. The player-level skip for
denouncement does not propagate through a further individual check when
either side lacks a team. With teams, the declaring side iterates living
members first and forces each cross-team pair after the initial check.

The global denouncement delay and minimum peace length use speed key
`0xafc894aa`. An explicit or loaded denouncement duration is unscaled.
A reverse denouncement is immediately sufficient. A broken promise must
be younger than the scaled duration. Suzerain war excludes Free Cities,
allows an existing war and zeroes the peace minimum on the cause-checking
path. Rejections optionally return structured reasons and numeric values
where native code reports localized text.

Individual declarations update the shared relation and weariness flags,
then remove both delegations and both embassies even when already absent.
Visibility checks, foreign governor removal, target influence blocking,
the declaration signal, notifications and the final report follow in that
order. Other living players receive the notice only if they met both
participants.

For action parameter -1 a human proposal can open a MakePeace session.
The proposal's embedded action and response protocol remain external.
Suppressed human peace actions and externally accepted nonhuman responses
use the treaty peace handlers. TestProcess retains the result and report
key order. Localized strings, logging and display are omitted.

## Evidence

The Linux research in `c6-re/artifacts/linux-source/declare-war-entrypoints.json`,
`declare-war-legality-leaves.json` and `declare-war-effects.json` identifies
the player functions. The matching XP2 disassembly resolves the team loop,
statement mappings, variants and calls omitted by the partial decompilation.
Defaults for durations and city range come from the Base and Expansion2
global parameters.

`tests/war_declaration.cpp` checks the scalar outcome in both
`c6-re/artifacts/linux-small-declare-war/native-small-declare-war-1/action`
and `native-small-declare-war-cities-1/action`. After contact on turn 1,
player 0 can declare surprise war on 1, both directions report war, and
a second legality query fails. Both archives have identical 18-byte
gameplay RNG records before and after the declaration. There is no direct
draw in this path. The test reproduces those legality and relation values
and the unchanged gameplay RNG fields with synthetic inputs. It does not
replay the saved game, compare other subscriber state or run the engine.
The remaining tests are synthetic.

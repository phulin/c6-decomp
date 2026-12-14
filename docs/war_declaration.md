# Declaring war and proposing peace

[Function records](functions/war_declaration.tsv) cover the declaration
statement, MakePeace, ProposeAction, SetWarState, player legality and
team and individual declarations. The [treaty manager](treaty_terms.md)
owns SetAtWar and the peace mutation. No player strategy or response selection is included.

## Connecting a game

Construct `Simulation::Diplomacy::WarContext` with the shared `Simulation::Deals::Context`. Set
`game.treaties` and supply the current turn, player team and status fields,
treaty living order, relation player pointers, living majors and minors.
Keep these views consistent with the [diplomacy manager](diplomacy.md).
Fill the war rules by diplomatic action hash. Load action and civilization
indices, bans, denouncement requirements, durations, era chronology, tier
three government hashes and conversion flags. Broken promise turns come
from the acting player’s [blackboard](diplomacy_blackboard.md).
Supply the minor war action index when the rules support it.

Call `WarContext::Bind(sessions)` after setting the optional contact and
envoy managers. It installs the statement and action handlers and the treaty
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

## Peace proposals

Bind [diplomacy messages](diplomacy_messages.md) on the same manager.
Send `SetWarState::Create(from, to, war::peace, false)` with
`Manager::SendAction`. For a human target and a clear suppression bit,
delivery requests a MakePeace session. The new statement owns a fresh
SetWarState action in the initiator's direction with parameter -1 and
joint false. An initial local sender queues close through the base handler.
The local recipient sees the statement report and can supply a reply
through `Manager::AddResponse(id, recipient, reply)`.

* The MakePeace vtable at `0x3ac4ab0` uses the base statement response
  builder. It reverses the participants and preserves the initiator.
  The response has no embedded action yet. MakePeace decoding at
  `0x291b530` first reads the ProposeAction fields. If the primary action
  is absent, decoding reconstructs it from the initiator to the other
  participant. This also applies to a failed action lookup.
* For two humans, accepting with `0x7332f7d6` sends the action from
  the local respondent, then requests close. Flag 1 suppresses another
  session and flag 2 changes transport authority. The action still has
  the original direction. Both negative replies, `0x164480cd` and
  `0x8fb405fd`, request close without sending the action.
* For a nonhuman initiator the action order differs. A local human
  acceptance sends the action before adding a positive acknowledgement.
  At `0x291bb97` through `0x291bbee`, either negative reply adds the
  acknowledgement first and **also sends the primary action**. The send
  has no local-player check on this branch. This surprising behavior has
  instruction evidence only. Sending clears the owned action in history
  regardless of the send result. A nonhuman sender's reply uses the base handler.
* Supply `WarContext::peace_response` for decisions by nonhuman recipients.
  Only result 1 accepts. An initial statement accepted by this callback
  sends the action with flag 1 before adding its reply. Delivery of a
  SetWarState action to a nonhuman recipient makes its own callback.
  The optional `peace_result` reports the action result to a nonhuman
  sender even when the minimum duration prevents settlement.

Action delivery checks the treaty rules at the time of processing. A
legal settlement uses the same `Treaties::MakePeaceWith` path as the
[peace agreement term](treaty_terms.md). Direct proposals create no deal
item. TestProcess retains the result and report key order. Localized
strings, logging and display are omitted.

## Evidence

The Linux research in `c6-re/artifacts/linux-source/declare-war-entrypoints.json`,
`declare-war-legality-leaves.json` and `declare-war-effects.json` identifies
the player functions. The matching XP2 disassembly resolves the team loop,
statement mappings, variants and calls omitted by the partial decompilation.
Defaults for durations and city range come from the Base and Expansion2
global parameters.

`tests/GameCore/Diplomacy/Statement/DeclareWar.cpp` checks the scalar outcome in both
`c6-re/artifacts/linux-small-declare-war/native-small-declare-war-1/action`
and `native-small-declare-war-cities-1/action`. After contact on turn 1,
player 0 can declare surprise war on 1, both directions report war, and
a second legality query fails. Both archives have identical 18-byte
gameplay RNG records before and after the declaration. There is no direct
draw in this path. The test reproduces those legality and relation values
and the unchanged gameplay RNG fields with synthetic inputs. It does not
replay the saved game, compare other subscriber state or run the engine.
The remaining tests are synthetic. `PeaceFactories`, `PeaceVariants` and
`PeaceResponses` check the pinned XP2 instructions and virtual dispatch.
`TestQueuedPeace` in `tests/GameCore/Diplomacy/Statement/Instance.cpp` injects the remote
human's messages and delivers the local reply, action and close through
the queue. It checks acceptance on the minimum turn and one turn early,
both negative replies, history, bilateral weariness and the war stamp.
There is no archived or live comparison for peace. The protocol makes no
direct random draw. Subscribers and external decisions may consume RNG.

## Joint and third-party war checks

`WarContext::Bind` installs the two war type checks when the treaty
manager has no existing override. Bind [diplomatic action rules](diplomacy_actions.md)
or supply `action_valid` with the loaded action index and native flags.
Both queries require the other party and target to be living majors.

The joint query admits ten causes, from formal through ideological war
excluding emergency, surprise and the generic joint cause. It tries the
owner before the partner and stops at the first success. The ignoring
notifications wrapper forces the first and last flags off. The third-party
query rejects surprise war and accepts any other match to the existing
war type before looking up a cause. Otherwise it tries only the owner.
Formal war alone sets the second and third flags on this path.

## Combat bindings

Call `WarContext::BindCombat` on the city attack manager to supply weariness
and joint-war modifiers from the same player components. Keep the movement
relation view in sync for the partner scan. The same weariness callback
can be used by melee combat. Supply the era inputs separately.
`GetJointWarPlunderPartners` delegates to the existing partner scan.
The last qualifying major supplies both values even when only its range
is positive. An empty result leaves the caller's multiplier unchanged.

The research in `c6-re/artifacts/linux-source/declare-war-leaves.json`
identifies the declaration points function at `0x2aac690`. It uses the
dedicated joint action hash `0x236dda8a`, defaults missing rows to zero
and applies the player's maximum afterward. Populate each rule's
`warmonger_percent` and supply the two reduction percentages on the war
context. The separate friendship adjustment gives war precedence over
denouncement in either direction. The tests use synthetic inputs and the
pinned XP2 disassembly. No new live comparison was run.

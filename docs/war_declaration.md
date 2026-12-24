# Declaring war and proposing peace

[Function records](functions/war_declaration.tsv) cover the declaration
statement, MakePeace, ProposeAction, SetWarState, player legality and
team and individual declarations. The [treaty manager](treaty_terms.md)
owns SetAtWar and the peace mutation. No player strategy or response selection is included.

## Connecting a game

Broken promise turns come
from the acting player’s [blackboard](diplomacy_blackboard.md).

* Territorial war uses the game map and the relation sources' city lists.
  Each city of the declaring player counts once if any opposing city is in
  range. Two cities within ten tiles are required by the stock XP2 rules.
* Liberation and reconquest use the target's city transfer occupation
  cache. Liberation checks occupied cities of living major friends and
  allies. Protectorate checks living minors' suzerains. Golden age war
  needs the loaded commemoration index and the live era manager.
* Optional governor managers must include foreign sites in city roster
  order.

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

Action delivery checks the treaty rules at the time of processing. Direct proposals create no deal
item. TestProcess retains the result and report key order.

## Evidence

The Linux research in `c6-re/artifacts/linux-source/declare-war-entrypoints.json`,
`declare-war-legality-leaves.json` and `declare-war-effects.json` identifies
the player functions. The matching XP2 disassembly resolves the team loop,
statement mappings, variants and calls omitted by the partial decompilation.
Defaults for durations and city range come from the Base and Expansion2
global parameters.

`PeaceFactories`, `PeaceVariants` and
`PeaceResponses` check the pinned XP2 instructions and virtual dispatch.

## Joint and third-party war checks

The joint query admits ten causes, from formal through ideological war
excluding emergency, surprise and the generic joint cause. It tries the
owner before the partner and stops at the first success. The ignoring
notifications wrapper forces the first and last flags off. The third-party
query rejects surprise war and accepts any other match to the existing
war type before looking up a cause. Otherwise it tries only the owner.

## Combat

`GetJointWarPlunderPartners` delegates to the existing partner scan.

The research in `c6-re/artifacts/linux-source/declare-war-leaves.json`
identifies the declaration points function at `0x2aac690`. It uses the
dedicated joint action hash `0x236dda8a`, defaults missing rows to zero
and applies the player's maximum afterward. The separate friendship adjustment gives war precedence over
denouncement in either direction.

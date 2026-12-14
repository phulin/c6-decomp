# Diplomacy during player turns

The [function records](functions/diplomacy.tsv) link each native entry to a
C++ definition and a direct test. The Linux research in
`c6-re/native/linux/core_component.c` and `action_dispatch.c` exposes the
two global queue checks. The inventory locates the turn and unit operation
calls into diplomacy. Branches, constants and ordering here come from the
pinned Linux XP2 library, including the virtual call targets for statement
processing, validity and notifications. The tests use synthetic state.
There is no new live or recorded engine comparison.

## Session state

Use one `GameCore::Diplomacy::Manager` for the game. Supply the valid player map,
including eliminated players, the ever-alive order and the local player.
Refresh human or AI configuration, turn activity, alive and major status
and game mode flags when they change. Control 0 is human and 1 is AI.
The open list has one session per unordered pair. The ID packs the smaller
signed player in the high 16 bits. Closed sessions retain history. An
abandoned session is destroyed immediately.

* At `0x2914aa0`, validation skips invalid players, the active session and
  sessions initiated by others. Each pending statement passes through its
  validity predicate. Keep the session if any pending or queued statements
  remain. Abandon the collected empty sessions after the scan.
* The global check at `0x2913f90` returns true for any open session, even an
  empty one. Player queries use direction 0 for incoming, 1 for outgoing
  and 2 for either. The control overload takes -1 to bypass player checks.
  The player-pair query requires both endpoints to participate, even for -1.
* `ProcessPending` at `0x2913510` snapshots the ever-alive player order and
  drains outgoing AI statements. Each successful removal restarts selection
  at the first open session. Nonlocal pairs are dropped in single player.
  Multiplayer can notify and abandon a session. Mixed human and AI delivery
  requires an active local turn and either a local sender or matching active
  session. For the same control type, the local recipient needs a matching
  active session. The local sender can start the conversation.
* A statement for another session waits in that session's FIFO. Processing
  appends to history and removes the first pending statement from that
  sender, even when its type differs. At `0x2913420`, with no active
  session the manager selects the first local session with an AI counterpart.
  Each call processes at most one queued statement. Closing a session reports
  the close and calls this function. The turn-ended listener closes a
  snapshot of open IDs.

The [diplomacy message bindings](diplomacy_messages.md) handle typed
requests, delivery, first meetings, responses and session commands.
[Proposal handlers](diplomacy_messages.md#proposal-requests-and-replies)
connect friendship, delegations, embassies, open borders and alliance
renewal to shared gameplay state.
[Announcements and warnings](diplomacy_messages.md#announcements-denouncement-and-warnings)
connect greeting choices, denouncement and promise actions to the same
manager, Congress favor and grievance state.
[War declarations and peace proposals](war_declaration.md) bind statement and action delivery
to treaty legality and bilateral relationship changes. The
caller supplies the remaining concrete statement validity, processing and
notification callbacks. Omitted validity accepts the statement. Other empty
callbacks have no effects. The caller supplies other subclass payloads and
all player choices. Supply pending actions and deals in native order.
`PendingAction` stores only the unsigned action type followed by the
signed sender and recipient. Passing an `Action` extracts those three
fields. `PendingDeal` stores the two directed endpoints. Session ID and
endpoint setters are independent. Pending and queued counts use direction
2 for the entire list, 1 for the sender and other values for the recipient.
Sending an action can broadcast or execute it immediately. The observed send
path does not append a pending action. Processing removes only the first
matching type and directed pair. Callbacks must keep referenced records alive during
use and preserve the containers being scanned.

## Deals and notifications

At `0x2913290` the player query drops the direction argument and asks for
that sender with recipient -1. A pending pair wins before player status is
checked. Otherwise the first living party checks both notification directions
for action hashes `0x00eb1858` and `0x03d12c08`. Supply the existing
[notification list](blocking.md) and a payload by record ID with the other
player, resolved action type, proposal, non-deal response requirement and
expiry. When statement parameters are also present in `notice_statements`,
the pending check and removal derive the other party, action and response
requirement from those fields. The caller still supplies expiry through
`notices`. Missing payload means no statement. Inputs to the action conversion
and notification methods are resolved AI action hashes. Locked records are
excluded from queries but can be dismissed. Each directional removal stops at
the first match.

`ProcessDeal` at `0x2c74fb0` removes the pending pair. Actions 1, 2, 8 and
12 remove notifications, with action 8 returning immediately. Otherwise
the existing [deal manager](deals.md) receives outgoing and incoming copies.
A living AI recipient delegates to `ai_process_deal`. For a living human,
action 1 calls `EnactWorkingDeal` and the wrapper returns 8 independently of
the enactment result. Supply the same players and turn as for deal upkeep.
Both working slots use the [deal assignment](deals.md) code. It copies
all seven registered item classes, their numeric parameters, parent links
and enactment stamps. Active copies retain destructor effects.

## Player activation

[Player diplomacy state](diplomacy_state.md) connects initialization,
research, city and war events, territory expulsion, timed modifiers and
incoming delegation and embassy yields to the gameplay managers.

Use one `GameCore::Player::Diplomacy` per owner with the shared manager, ordered living
majors and current relationship state. At `0x2aa2c70` the [owned blackboard](diplomacy_blackboard.md) updates
before the optional observer, weariness decay and city distribution. Decay only
affects met majors with positive weariness. Supply the denounce time limit
after game speed adjustment with key `0xafc894aa`. A nonnegative stamp must
be strictly older than the cutoff. The stamp resets before the signal.
Kudos and warnings retry from a detached message list. A request failure
appends to the next retry list. War, alliance and favor gates can suppress
a message entirely. The Casus Belli scan runs last through the shared manager’s bound `WarContext`.

Bind `apply_weariness` to `WearinessDistribution::ApplyWarWeariness`
with the current owner and that player's [relation sources](relations.md).
Point each city's `AmenitySources::diplomacy` at the distribution's
`losses` and provide its recycled city ID. Supply the economic rules,
points per amenity loss and the three extra loss limits for enemy,
other foreign and owner-founded cities.

At `0x2aa2f80`, the distribution clears the previous rows even if the
conversion divisor is nonpositive. It processes living major enemies
first, then other living majors with positive weariness, each in descending
order of points. Each founder's whole losses go to its former cities,
largest population first. Cities requiring no amenities are skipped.
Each allocation is limited to the amenities needed plus that group's
extra amount. Remaining losses go to cities of other foreign founders,
then owner-founded cities. A founder with positive weariness below the
conversion threshold still excludes its cities from the pooled foreign
pass. The native comparators at `0x2ab1c60` through `0x2ab3eb0` use
strict descending comparisons. The [six comparators](functions/diplomatic_setup.tsv)
read scores or populations from live IDs on each comparison. Ties have no
ID tiebreak. The implementation reuses the existing
sort with the same 28-element insertion threshold. Tests use synthetic
rosters and verify the resulting growth inputs after player upkeep.

[Diplomatic action rules](diplomacy_actions.md) can bind the Casus Belli
update, promise processing and ordinary action checks. The caller supplies
signal consumers, favor and promise costs. Blackboard initialization can draw
64 first impressions. The upkeep calls have no direct RNG draw.
External processing, especially AI responses, can consume randomness.

## Scheduler integration

Bind `TurnEffects::diplomacy` to the shared manager and supply the
ever-alive ID order, including eliminated players. The processor updates
activity, controller, major status, local player, game modes and any bound
notification lists. It validates pending sessions before NPC deactivation
and calls ProcessPending after GameUpdate's processor work. The round end
signal closes remaining sessions. The host chooses responses.

Bind `PlayerUpkeep::diplomacy` for the player-specific weariness,
denouncements and messages. Supply the same manager, living majors and
bilateral state. With both bindings, dynamic phases check actual war flags
against other living humans at `0x2aa4c10`. Synthetic turn tests cover a
blocked NPC, response dispatch, round-end cleanup and player upkeep.

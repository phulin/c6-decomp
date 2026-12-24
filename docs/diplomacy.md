# Diplomacy during player turns

The Linux research in
`c6-re/native/linux/core_component.c` and `action_dispatch.c` exposes the
two global queue checks. The inventory locates the turn and unit operation
calls into diplomacy. Branches, constants and ordering here come from the
pinned Linux XP2 library, including the virtual call targets for statement
processing, validity and notifications.

## Session state

Refresh human or AI configuration, turn activity, alive and major status
and game mode flags when they change. Control 0 is human and 1 is AI.
The open list has one session per unordered pair. The ID packs the smaller
signed player in the high 16 bits. Closed sessions retain history. An
abandoned session is destroyed immediately.

* At `0x2914aa0`, validation skips invalid players, the active session and
  sessions initiated by others. Each pending statement passes through its
  validity predicate. Abandon the collected empty sessions after the scan.
* The global check at `0x2913f90` returns true for any open session, even an
  empty one. Player queries use direction 0 for incoming, 1 for outgoing
  and 2 for either. The control overload takes -1 to bypass player checks.
  The player-pair query requires both endpoints to participate, even for -1.
* `ProcessPending` at `0x2913510` snapshots the ever-alive player order and
  drains outgoing AI statements. Each successful removal restarts selection
  at the first open session. Nonlocal pairs are dropped in single player.
  Multiplayer can notify and abandon a session. Mixed human and AI delivery
  requires an active local turn and either a local sender or matching active
  session. The local sender can start the conversation.
* A statement for another session waits in that session's FIFO. Processing
  appends to history and removes the first pending statement from that
  sender, even when its type differs. At `0x2913420`, with no active
  session the manager selects the first local session with an AI counterpart.
  Each call processes at most one queued statement. The turn-ended listener closes a
  snapshot of open IDs.

[Proposal handlers](diplomacy_messages.md#proposal-requests-and-replies)
connect friendship, delegations, embassies, open borders and alliance
renewal to shared gameplay state.
[Announcements and warnings](diplomacy_messages.md#announcements-denouncement-and-warnings)
connect greeting choices, denouncement and promise actions to the same
manager, Congress favor and grievance state. Other empty
callbacks have no effects.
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
for action hashes `0x00eb1858` and `0x03d12c08`. When statement parameters are also present in `notice_statements`,
the pending check and removal derive the other party, action and response
requirement from those fields. Missing payload means no statement. Inputs to the action conversion
and notification methods are resolved AI action hashes. Locked records are
excluded from queries but can be dismissed. Each directional removal stops at
the first match.

`ProcessDeal` at `0x2c74fb0` removes the pending pair. Actions 1, 2, 8 and
12 remove notifications, with action 8 returning immediately. Otherwise
the existing [deal manager](deals.md) receives outgoing and incoming copies.
A living AI recipient delegates to `ai_process_deal`. Active copies retain destructor effects.

## Player activation

[Player diplomacy state](diplomacy_state.md) connects initialization,
research, city and war events, territory expulsion, timed modifiers and
incoming delegation and embassy yields to the gameplay managers.

At `0x2aa2c70` the [owned blackboard](diplomacy_blackboard.md) updates
before the optional observer, weariness decay and city distribution. Decay only
affects met majors with positive weariness. Supply the denounce time limit
after game speed adjustment with key `0xafc894aa`. A nonnegative stamp must
be strictly older than the cutoff. The stamp resets before the signal.
Kudos and warnings retry from a detached message list. A request failure
appends to the next retry list. War, alliance and favor gates can suppress
a message entirely.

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
ID tiebreak.

Blackboard initialization can draw
64 first impressions. The upkeep calls have no direct RNG draw.
External processing, especially AI responses, can consume randomness.

## Scheduler integration

At `0x2aa4c10` dynamic phases check war flags against other living humans.

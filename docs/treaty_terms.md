# Agreement terms in diplomatic deals

[Function records](functions/treaty_terms.tsv) cover the Linux XP2
`Agreements` class and the relation changes used by human proposals.
See [deal ownership](deals.md) and [deal orders](deal_messages.md).

## Game state

The example grants player 1 access to player 0's territory on acceptance. Proposal generation and diplomatic
action availability are separate calls. Enactment has no direct gold or
favor deduction.
Refresh any copied movement views after relation changes.

## Listing agreements

`Agreements::CreatePossible` (`0x2c6c0f0`) checks action indices, durations and legality. Each candidate uses the action
duration adjusted by game speed with key `0xafc894aa`.

The zero subtype query skips active agreements and checks action legality.
It omits the generic alliance. Research and war categories require at least
one eligible technology or target. The resulting category has no selected
value. A specific subtype query bypasses the active and action checks.
Research and alliance queries test collection indices and return unsigned
hashes. For joint or third-party war the query visits living major targets
in roster order, skips both participants and tries each war type. The
output includes both the target and `WarType`. Other explicit subtypes
produce no value list. A listed term can fail proposal validation.

## Proposal rules

* The class hash is `0x8bbf84cc`. The action occupies the base subtype.
  Only open borders and third-party war are one-way. Other agreements
  can match by class and subtype alone, even across different durations,
  parties or values. A matching agreement counterpart needs reversed
  parties. Peace permits equivalent bilateral terms.
* The agreement tail is version 2, with no extra fields. A version 1 tail
  contains the action after the base payload. The parameter map supports signed
  and unsigned 32-bit integers. Only research converts the value at
  `Item::value_key` to a hash on output and an index on input.
* The item check at `0x2c6b7c0` first validates the players. A missing
  technology, alliance type or eligible major war target yields status 2.
  Alliances need friendship and a free type on each side. The player check at
  `0x2aa9390` is a distinct function.

## State changes

Enactment at `0x2c6b380` applies the subtype effect before stamping the
term. The destructor calls revoke, which clears an active stamp before
reversing effects in an initialized game. Sender upkeep can also revoke.
The active lookup excludes expired items and accepts either participant
even for directed access.

* Expiry removes one grant. A pact
  updates the symmetric relationship. The generic alliance action uses
  the selected alliance index. The five specific alliance actions share
  the item validation branch, while only the generic action sets the
  alliance. The relations manager handles alliance expiry separately.
* The duration sums whole boost
  values and divides 100 times the total by the combined Q8 science yield
  times the beaker percentage. Nonpositive science gives 100 turns. A
  zero denominator on the positive-science path raises a local error.
  At expiry, a still-valid sender tick grants source 5 boosts in sender,
  receiver order. Acquiring the tech or a boost beforehand invalidates the
  agreement. Destruction alone clears the relation without giving boosts.
* Joint war stores the target then sends two actions. Third-party war
  sends one.
  Revoke calls `SetFightingJointWar(target, -1)` for the receiver and,
  for third-party war, the sender first. The wrapper at `0x2aabb30`
  passes the partner as the second pair index. The triangular lookup
  at `0x29885a0` can therefore write another pair's slot.
* Peace calls the diplomatic peace path only while at war. The minimum
  duration uses game speed key `0xafc894aa`. A team settlement visits
  living pairs in roster order. Individual settlement updates war state,
  unblocks eligible influence, resets occupation in both directions,
  reduces both weariness totals, signals peace and reports it to the
  parties and players who know both. At `0x2aa6dd0` each player
  visits cities in roster order and clears raw occupation if the previous
  owner is the other party. This leaves the previous owner and original-city
  cache unchanged. [Direct peace proposals](war_declaration.md#peace-proposals)
  use the same player functions.
* War state includes the initiator and change turn. Without it, the manager only
  sets met state. When both players live, expulsion precedes visibility
  blockers. XP2 calls the second-to-first blocker twice, then the
  first-to-second blocker once, for both addition and removal.

## Player events

Trade route start and end refresh visibility on the destination
for the origin player only. Offered-deal turn stamps use 64 player slots.
Out-of-range reads return zero and out-of-range writes have no effect.

## Evidence

The pinned Linux XP2 library identified in [deals](deals.md) supplies
the code paths and the agreement vtable at `0x3ae9e80`.
An executable branch does not establish availability under a given
ruleset.

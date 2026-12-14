# Agreement terms in diplomatic deals

[Function records](functions/treaty_terms.tsv) cover the Linux XP2
`Agreements` class and the relation changes used by human proposals.
See [deal ownership](deals.md) and [deal orders](deal_messages.md).

## Binding the game

Bind each living player's `GameCore::Player::Diplomacy` to the same
[relations manager](relations.md) used for world upkeep. Supply the living
major IDs on those players. Populate `Simulation::Deals::Context::players` with player
validity, team, major status and suzerain. Bind `Treaties::alive` to the
ordered living roster including minors. Keep these bindings alive until
all deals have been destroyed.

```cpp
using namespace Simulation::Deals;
Treaties treaties{relations};
treaties.alive = living_players;
context.treaties = &treaties;
GameCore::Diplomacy::Deal::Manager manager{context};
auto* offer = manager.GetWorkingDeal(Direction::outgoing, 0, 1);
using GameCore::Diplomacy::Deal::Item::Agreements;
offer->Append<Agreements>(0, 1, 30, Agreements::open_borders);
```

The example grants player 1 access to player 0's territory on acceptance.
Supply a resolved duration in turns. Proposal generation and diplomatic
action availability are separate calls. Enactment has no direct gold or
favor deduction. Add a gold term for a negotiated payment. Existing
`at_war` and `started_war` callbacks override the relation table if supplied.
Refresh any copied movement views after relation changes.

## Listing agreements

For `Agreements::CreatePossible` at `0x2c6c0f0`, bind `Treaties::actions`
to the live `WarContext` with action indices, durations and the legality
callback from `DiplomaticActions::Bind`. Supply `agreement_actions` with
the rows flagged as agreements and `wars` with war hashes, both in
definition order. Populate player diplomacy rosters and attach the session
manager to resolve the human flag. Each candidate uses the action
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

[Candidate and event tests](../tests/GameCore/Diplomacy/Deal/Item/Agreements.cpp) cover action
legality, enacting a listed term, active suppression and early boosts.
The [agreement table writer](deals.md#candidate-tables) forwards the
action name, value IDs and parameter map through supplied bindings.
See the [function records](functions/deal_candidates.tsv).

## Proposal rules

* The class hash is `0x8bbf84cc`. The action occupies the base subtype.
  Only open borders and third-party war are one-way. Other agreements
  can match by class and subtype alone, even across different durations,
  parties or values. A matching agreement counterpart needs reversed
  parties. Peace permits equivalent bilateral terms.
* Bind `Context::city_trade` to the same world as `Treaties::transfers`.
  Peace adds the reverse agreement, then cessions for the sender's occupied
  cities formerly owned by the recipient, then the recipient's occupied
  cities formerly owned by the sender. Each pass follows city roster order.
  Without the binding the two rosters are treated as empty. Association
  and validation of an existing city term check raw occupation alone,
  even for a third-party previous owner.
* The agreement tail is version 2, with no extra fields. A version 1 tail
  contains the action after the base payload. Supply collection hashes in
  `Treaties::technologies` and `alliances`. The parameter map supports signed
  and unsigned 32-bit integers. Only research converts the value at
  `Item::value_key` to a hash on output and an index on input.
* The item check at `0x2c6b7c0` first validates the players. A missing
  technology, alliance type or eligible major war target yields status 2.
  Alliances need friendship and a free type on each side. Open borders,
  peace and pacts have no additional check here. The player check at
  `0x2aa9390` is a distinct function. The item check calls it only for war
  terms. Bind `Treaties::actions` to the shared `WarContext`; the live
  `GameCore::Player::Diplomacy` methods check war types and declaration legality against
  that state.

## State changes

Enactment at `0x2c6b380` applies the subtype effect before stamping the
term. The destructor calls revoke, which clears an active stamp before
reversing effects in an initialized game. Sender upkeep can also revoke.
The active lookup excludes expired items and accepts either participant
even for directed access.

* Open borders add one directed grant. Expiry removes one grant. A pact
  updates the symmetric relationship. The generic alliance action uses
  the selected alliance index. The five specific alliance actions share
  the item validation branch, while only the generic action sets the
  alliance. The relations manager handles alliance expiry separately.
* Research needs the game graph, both player technology stores, boost
  definitions and a `science_q8` query. The duration sums whole boost
  values and divides 100 times the total by the combined Q8 science yield
  times the beaker percentage. Nonpositive science gives 100 turns. A
  zero denominator on the positive-science path raises a local error.
  At expiry, a still-valid sender tick grants source 5 boosts in sender,
  receiver order. Acquiring the tech or a boost beforehand invalidates the
  agreement. Destruction alone clears the relation without giving boosts.
* Joint war stores the target then sends two actions. Third-party war
  sends one. Bind `send_war_action` to the external action dispatcher.
  Revoke calls `SetFightingJointWar(target, -1)` for the receiver and,
  for third-party war, the sender first. The wrapper at `0x2aabb30`
  passes the partner as the second pair index. The triangular lookup
  at `0x29885a0` can therefore write another pair's slot. The simulator
  preserves in-range offsets and skips out-of-range writes. This unusual
  case has instruction evidence only.
* Peace calls the diplomatic peace path only while at war. The minimum
  duration uses game speed key `0xafc894aa`. A team settlement visits
  living pairs in roster order. Individual settlement updates war state,
  unblocks eligible influence, resets occupation in both directions,
  reduces both weariness totals, signals peace and reports it to the
  parties and players who know both. Bind `Treaties::transfers` to the live
  [city transfer world](city_transfer.md). At `0x2aa6dd0` each player
  visits cities in roster order and clears raw occupation if the previous
  owner is the other party. This leaves the previous owner and original-city
  cache unchanged. When the world is absent the optional `reset_occupied`
  callback supplies this step. [Direct peace proposals](war_declaration.md#peace-proposals)
  use the same player functions. Influence, expulsion, notification
  delivery and other subscribers require bindings.
* War state includes the initiator and change turn. Supply the first
  contact callback to run contact effects. Without it, the manager only
  sets met state. When both players live, expulsion precedes visibility
  blockers. XP2 calls the second-to-first blocker twice, then the
  first-to-second blocker once, for both addition and removal.

## Player events

Dispatch `ResearchStep::early_research_agreement` through the researching
player's `CheckForEarlyResearchAgreementTrigger` with the live relations
manager. This visits living majors in order and grants a source 5 boost
to each matching partner who has yet to receive it. The host connects
the event. Trade route start and end refresh visibility on the destination
for the origin player only. Offered-deal turn stamps use 64 player slots.
Out-of-range reads return zero and out-of-range writes have no effect.

## Evidence

The pinned Linux XP2 library identified in [deals](deals.md) supplies
the code paths and the agreement vtable at `0x3ae9e80`. The local
`c6-re/artifacts/linux-granary-growth/native-1/rules/gameplay.sqlite`
supplies action hashes and defaults of 10 percent for research, 10 turns
minimum war, permanent war disabled and 2000 peace weariness decay.
An executable branch does not establish availability under a given
ruleset. [Tests](../tests/GameCore/Diplomacy/Deal/Item/Agreements.cpp) use synthetic proposals and
instruction-derived expectations. There is no archived or live comparison.
These routines make no direct random draws. Subscriber effects including
downstream RNG remain unverified.

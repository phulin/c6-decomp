# Diplomatic deal upkeep

The [function records](functions/deals.tsv) cover working deals, enactment,
per-player upkeep and expiration for gold, resources and
[agreement terms](treaty_terms.md). The manager owns
each enacted deal once. Both parties refer to the same object in insertion
order. Working deals live in separate outgoing and incoming slots for each
ordered pair.

## Calling the manager

Keep one `deals::Context` and one `deals::Manager` per game. Bind each player
to the same `Treasury`, `TreasuryInputs` and `PlayerResources` used during
activation. Keep the bindings, resource definitions, callbacks and context
alive through destruction of all items. Use the same resource indices and
consumption rows as the stockpiles. Supply `context.turn` before enactment and
before each scheduled `manager.DoTurn(player)` at `ActivationStep::deals`,
after that player's tax collection. The scheduler binding is external.

```cpp
using namespace c6::deals;
Context context;
context.turn = 7;
context.players.emplace(0, Player{treasury0, gold0, stock0});
context.players.emplace(1, Player{treasury1, gold1, stock1});
Manager manager{context};
auto* offer = manager.GetWorkingDeal(Direction::outgoing, 0, 1);
offer->Append<Gold>(0, 1, 2, 4);  // Two turns, four gold per turn.
const auto status = manager.EnactWorkingDeal(0, 1);
```

`Append` is a local setup helper for resolved, non-equivalent terms. It
attaches the owner and calls the native ID algorithm after insertion, so a
fresh item gets ID 2. Enacted deal IDs start at 1000. Do not edit IDs, parties
or amounts after enactment. Each active (deal ID, item ID) must be unique.
A status of 1 means success. A failed validation preserves both working
slots and the next ID. Success moves the outgoing deal into the manager,
discards the other party's corresponding incoming proposal and evaluates
diplomacy effects before enactment. The manager rechecks both directions of
visibility, reports enactment and then removes expired deals.

## Copying and comparing proposals

[Deal messages](deal_messages.md) copy and serialize proposals. Use
`Instance::AddItem` for native insertion and `Instance::Assign` for detached
copies. Both paths rebind terms to their new owner. An equivalent one-way
item is removed by ID before insertion. Removal also visits direct parent
and child links recursively. A zero ID is assigned after inserting the item.

Equivalence compares class hash, stored type, subtype, enactment turn,
duration and parties. Gold also compares amount. Resources compare the
resource index and, only for duration zero, the parent ID. Resource amounts
do not enter that comparison. Whole proposals match each term once,
independently of order, deal flags and deal IDs. Copying the incoming
working slot into the outgoing slot preserves the original party order.

## Observed state changes

* `0x2c69230` validates distinct living participants first, then visits every
  item and retains the last non-1 result. In the gold override at `0x2c707d0`,
  the register holding the result starts at 1 and stays there on a base
  validation failure. The base can still report a rejection. The resource
  override propagates the base failure.
* `0x2c698a0` sets the active flag before visiting items. It makes separate
  enactment and post-enactment passes, dispatches the deal signal, removes
  expired terms and then signals a demand when applicable.
* `0x2c75470` runs `0x2c69de0` on the active player's deals in list order.
  Only terms **from** that player receive individual upkeep. All items in
  each enacted deal then face an expiration check. The final sweep
  (`0x2c749e0`) covers every deal, even when the player has none. Empty deals
  expire. The manager reports expiration before unlinking the deal from each
  player list and destroying it.
* `0x2c71dd0` expires a term when the signed turn reaches enactment plus
  duration or when the participants are at war. `0x2c69b30` checks war again
  for expired terms, signaling the first such wartime removal once per pass
  with the initiator first. Whole-deal destruction during the global sweep
  bypasses the individual removal loop.

### Gold

A zero-duration offer uses the sender's floored balance for validation and
caps the immediate payment at that whole amount. A nonzero duration uses
floored yield minus maintenance, with the subtraction performed in signed
Q8 before flooring. Timed enactment registers the full face amount with both
[treasuries](treasury.md). The native balance check discards its result.
There is no direct transfer during upkeep. Tax collection reads the deal key.

The two `TreasuryInputs::deal_items` maps mirror lookup results for active
timed gold. A sender tick on an expired positive-duration term removes both
keys and refreshes the income caches. If the recipient removes the item first,
or the global sweep removes its deal, the native gold destructor at
`0x2c70ec0` performs no treasury updates. The local adapter erases the lookup
entries on destruction. Any remaining treasury keys now resolve to missing
items and future collections ignore them. The caches are unchanged until
recalculated. `TestUpkeep` checks both cases.

### Resources

The sender's remaining amount uses owned stock after reservations, applies
a positive stockpile cap and subtracts matching proposal terms. The maximum
for an existing term adds its own amount back. Accumulating resources also
respect the receiver's remaining space in that quote. Zero-duration
validation checks only whether the receiver has positive space. Enactment
transfers the full amount of an accumulating resource through two
[stockpile](stockpile.md) mutations. The sender's stock can clamp at zero.

A positive duration debits owned stock and credits exported stock. The
receiver's import signal runs before the imported amount changes. Revocation
reverses exported, owned and imported amounts in that order. An initialized
game and a nonnegative enactment stamp are required. Revocation checks player
validity even for dead players, then clears the stamp. The resource destructor
also calls revoke, so destruction without a sender tick still restores stock.

## Evidence and limits

The local inventory links player activation at `0x2ba0be1` to `0x2c75470`.
Control flow and numeric operations come from the Linux XP2 symbols and
instructions in build 15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
ELF relocations for the gold and resource vtables at `0x3aea510` and
`0x3aea9e0` identify the virtual calls. The default lopsided trade threshold
of 10 comes from `GlobalParameters` in the local
`c6-re/artifacts/linux-granary-growth/native-1/rules/gameplay.sqlite`.

The proposal factory and assignment paths support unenacted gold,
resources and agreements. Other item classes, negotiation choices and
active deal saves remain outside this component. The peace exemption uses
the proposal lookup unless overridden. Treaty bindings supply war relations.
Without war queries or bindings, the default is peace. Valuations, diplomacy
blackboard changes, visibility and event subscribers are external. Callbacks must preserve
the lists being visited. Reporting uses callbacks and reason codes. Logging
and localization are omitted. These functions make no direct RNG calls.

[Direct tests](../tests/deals.cpp) use instruction-derived expectations and
synthetic player state. No live engine or archived deal trace comparison was
performed. Downstream effects and RNG consumption remain unverified.

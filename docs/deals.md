# Diplomatic deal upkeep

The [function records](functions/deals.tsv) cover working deals, enactment,
per-player upkeep and expiration for all seven registered classes.
See [agreement terms](treaty_terms.md) and the
[additional item records](functions/deal_terms.tsv). The manager owns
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

Assignment at `0x2c67f50` copies an active deal too. It clears the destination,
copies all three flags and recreates each term through the factory and
ordinary insertion. It preserves enactment stamps without replaying the
effects. An active copy still has live destructor behavior for resources
and agreements. Use an independent context for detached snapshots, or
disable `initialized` when disposing of copies outside live gameplay.

`FindDealItemByType` scans the first player's list for the first stamped,
unexpired matching term. Zero is a wildcard only for the subtype.
The native pointer removal path at `0x2c745b0` and `0x2c73b10` erases
ownership alone. Call `RemoveDealFromPlayers` before `RemoveDealByPointer`
to avoid dangling views. The index path at `0x2c73af0` performs both steps.
Neither explicit removal reports expiration. Destruction can still revoke
terms. See [active deal streams](deal_messages.md#active-deals).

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

### Favor and captured spies

Bind each participant's Congress player. Favor uses whole units, caps the
payment at the sender's current balance, then changes both balances with
reason 11 before updating the sender's traded-favor counter. Like gold, the
override reports base failures while returning 1. There is no recurring
payment.

For a captive bind the sender's `elimination::Captivity` and the recipient's
`PlayerEspionage`, including capital and unit creation. The stored index
identifies the veteran name. Validation also checks the spy's owner.
A missing capital preserves the capture. Once the return is attempted,
the recipient loses all off-map entries with that name and the captor
loses matching owner/name entries, even when unit creation fails.

### Great Works

Bind both players' `relics::Player` views to the same game culture and to
ordered, live city building slots. The sender must hold the work. For
ordinary terms, the recipient can use vacant slots and slots promised
away in the proposal. The first compatible slot is reserved for each
other incoming work in proposal order and the candidate is checked last.
A slot failure returns 2. Enactment removes the work, attempts receipt,
then clears the offered index. Failed receipt leaves a transient index
for the post-enactment pass. This permits exchanges between full cities.
A Great Work linked to a city bypasses slot validation and separate
delivery. The host must handle moving its building view with the city.

### Cities

Bind `Context::city_trade` to a `CityTrade` using the live
[city transfer world](city_transfer.md). The owner in a city term is the
sender for subtypes 0 and 2 and the recipient for cession (1). Equivalence
uses the resolved owner and city ID. Raw occupation permits an original
major capital to pass the capital check. A cession also checks the owner
before occupation. Duplicate references to the same live city are rejected.

Cession clears occupation before signaling. A transfer uses reason
`0x9368ee51`. The deal saves penalties for alive majors, transfers the city,
sets the conquered marker and requests a notification for a previously
conquered city, restores penalties, calls placement with reason 5 and
signals the transfer. It then clears penalties and the term's city ID.
Bind the penalty, placement, notification and signal callbacks for these
effects. The existing transfer implementation has limits for districts,
wonders, improvements and Great Works.

Removing an occupied city term can append the opposite direction with
the same city identity. For `Cities::MakeAssociated`, supply ordered
extraction summaries, resource definitions and Great Work indices.
Tradable resource children precede works. Both are locked and reference
the parent ID. Peace terms can add [cessions](treaty_terms.md).

## Evidence and limits

The local inventory links player activation at `0x2ba0be1` to `0x2c75470`.
Control flow and numeric operations come from the Linux XP2 symbols and
instructions in build 15296837, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
ELF relocations for the gold and resource vtables at `0x3aea510` and
`0x3aea9e0` identify the virtual calls. The default lopsided trade threshold
of 10 comes from `GlobalParameters` in the local
`c6-re/artifacts/linux-granary-growth/native-1/rules/gameplay.sqlite`.

The registered hashes and creators come from `0x2c73b80`. Factory lookup
uses the initialized set. Negotiation choices, item suggestion generation
and noninteger variant payloads remain outside this component. The peace exemption uses
the proposal lookup unless overridden. Treaty bindings supply war relations.
Without war queries or bindings, the default is peace. Valuations, diplomacy
blackboard changes, visibility and event subscribers are external. Callbacks must preserve
the lists being visited. Reporting uses callbacks and reason codes. Logging
and localization are omitted. These functions make no direct RNG calls.

[Manager tests](../tests/deals.cpp) and [item tests](../tests/deal_terms.cpp) use instruction-derived expectations and
synthetic player state. No live engine or archived deal trace comparison was
performed. Downstream effects and RNG consumption remain unverified.

## Proposal terms

The [direct term tests](../tests/deals.cpp) cover field access, association checks, rejection by item position, value categories, amounts and exclusion between terms. XP2 removes matching items from the front, processing the replacement at the same index after each erase. Bidirectional items can match the reverse order. The type wildcard is `0xc4facbf2`, and subtype zero skips the subtype check. Setting unacceptable indices leaves existing flags intact and ignores negative and out-of-range positions.

Gold checks matching endpoints and the distinction between immediate and ongoing payments. Favor checks for two immediate transfers without testing direction. Resources compare endpoints and subtype. These three classes first require the same type and subtype. City, captive and Great Work terms dispatch to their own equivalence checks. Associated validation visits all non-null items, even after a failure. Research agreements return category `0x58ff9801`. Other agreements return zero.

The value setter takes the same inline signed or unsigned 32-bit parameter as the proposal stream. Captives and Great Works use signed values. Cities use unsigned IDs. Resource values translate through loaded definitions. The resource reader resolves the incoming value once, then passes the result through that setter for XP2's second lookup. Native symbols, virtual slot relocations and disassembly supply the test expectations. No original-engine run was used.

# Diplomatic deal upkeep

The [function records](functions/deals.tsv) cover working deals, enactment,
per-player upkeep and expiration for all seven registered classes.
See [agreement terms](treaty_terms.md) and the
[additional item records](functions/deal_terms.tsv). The manager owns
each enacted deal once. Both parties refer to the same object in insertion
order. Working deals live in separate outgoing and incoming slots for each
ordered pair.

Item lifetime and payload ownership are recorded in
[deal item lifetimes](functions/deal_item_lifetimes.tsv), with an automated
DWARF, destructor ABI and vtable check in `tools/deal_item_lifetimes.py`.
Amounts belong to Gold, Favor and Resources; the abstract item base reports
the default zero amount. Great Work keeps its deferred receipt index in the
native held-work field. Agreement and resource destruction still revokes
active effects, while ordinary virtual C++ destruction replaces the old
ABI-wrapper `Destruct()` members.

## Calling the manager

Keep one `Simulation::Deals::Context` and one `GameCore::Diplomacy::Deal::Manager` per game. Bind each player
to the same `Treasury`, `TreasuryInputs` and `GameCore::Player::Resources` used during
activation. Keep the bindings, resource definitions, callbacks and context
alive through destruction of all items. Use the same resource indices and
consumption rows as the stockpiles. Supply `context.turn` before enactment and
before each scheduled `manager.DoTurn(player)` at `ActivationStep::deals`,
after that player's tax collection. The scheduler binding is external.

```cpp
using namespace Simulation::Deals;
Context context;
context.turn = 7;
context.players.emplace(0, Player{treasury0, gold0, stock0});
context.players.emplace(1, Player{treasury1, gold1, stock1});
GameCore::Diplomacy::Deal::Manager manager{context};
auto* offer = manager.GetWorkingDeal(Direction::outgoing, 0, 1);
offer->Append<GameCore::Diplomacy::Deal::Item::Gold>(0, 1, 2, 4);  // Two turns, four gold per turn.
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

## Listing and selecting terms

The [candidate records](functions/deal_candidates.tsv) cover registration,
both query overloads, the seven creators, editing and related player events.
The manager starts initialized. Calling `Initialize` again clears the owned
and working deals, restores the creators and registers `Value` and `WarType`.
Bind `Context::sessions` to clear pending deal pairs on reset. For a new
session, `CreateDiplomacySession` submits a deal statement, reports failure
through event `0x34ef1bb7` if supplied and returns 9 in either case.

`GetPossibleDealItems` appends detached terms with no item IDs to the
caller's `Items`. Zero and unknown types append nothing. Use
`Instance::any_type` to visit every class. The overload without a subtype
passes zero. The caller selects a term, supplies any further required
parameters, transfers ownership with `offer->AddItem(options[i])` and calls
`offer->Validate()` to reconcile associated terms before submission.

* Cash and favor include the sender's whole balance even at zero. Set
  `Context::gold_duration` for the additional 30-turn term when net income
  after maintenance floors to a positive amount.
* `Context::resource_duration` enables the entire resource list. Each
  tradable resource uses positive stock after reservations and any sender
  cap, before proposal deductions or receiver capacity checks. Accumulating
  resources have duration zero and the others have duration 30.
* Captives follow capture order and must belong to the recipient. Great
  Works follow city, building and occupied slot order. Recipient capacity
  is checked during validation.
* Cities follow the sender's roster, skipping delayed deaths, transfers
  in progress and empty district rosters. Supply `CityTrade::delayed_death`
  and live district combat state. The center can also use damage in the
  transfer world. Other districts need positive maximum garrison health
  for damage to count. Occupied or damaged cities require the recipient
  to be the previous owner. A locked peace term bypasses the damage test.
  A capital must be occupied and returning to its previous owner. Transfers
  (subtype 2) precede cessions (subtype 1) for the recipient's occupied
  cities formerly held by the sender.
* [Agreements](treaty_terms.md#listing-agreements) use separate category and
  value queries.

### Candidate tables

Use a fresh `PossibleTable` per term or expect fields outside the writer's
scope to survive. The optional synchronous `set_field` callback receives
each Lua key and typed value in order. A `std::monostate` clears the key.
Copy any string views or parameter references needed after the callback.
The simulator supplies no Lua VM, UI or valuation model.

The common writer uses the stored amount for `MaxAmount` (virtual slot
`0x38`), validates with a null proposal, and writes a boolean and the
integer result separately. Bind `Context::desirability` for any viewer
other than −1. It runs after `ValidationReason` and before subclass fields.
Viewer −1 leaves `AiDesirability` untouched.

Rejections collect localized messages under key `0x87150719` through
`Reporting::AddString` at `0x2d4c7f0`. The simulator retains the last
reason and the ordered message list, using keys if `localize` is absent.
The Lua field `ValidationReason` receives nil even on these rejections.
The Linux host creates a vector with flags `0x11000000` (host addresses
`0x3960307` and `0x395e200`). XP2 reads the entry as a character array
at `0x2c72af0`, which requires flag `0x20000000` at `0x206fd10`.
The resulting null pointer pushes nil at `0x276d78c`. Missing entries
push nil directly. This conclusion comes from disassembly.

Supply the relevant name bindings on the row.

* Resources resolve the stored value again for the definition name.
  Captives call `citizen_name` on the recipient only for a matching named spy.
* Great Works use the game `culture` or the sender's shared culture view.
  Bind `work_name` by definition index. An unknown definition writes nil
  and still sets `ForTypeDescriptionID` to −1.
* Cities write nothing for invalid participants or missing cities. Ordinary
  transfers use the city name. Returns and cessions call `localize` for
  the label and tooltip, passing the city name and, for the tooltip, the
  recipient's `leader_name`. Empty results clear their respective fields.
* Agreements use `action_name` by subtype and two supplied value writers,
  `value_id` and `value_name_id`. Each may return null, a NUL-terminated
  string or a pointer into the supplied 512-byte buffer. Null and empty
  value names clear their fields. The final `Parameters` write carries
  the integer map with the script call's flag set to true.

## Lua validation results

XP2 DWARF names the optional output argument `ResultsType* pkResults`.
The deal passes the same typed map to each virtual item check. All nine
validation keys are unparameterized lookups in XP2 at `0x2f754cc` through
`0x2f75c6b`. Supply translated UTF-8 strings in `Context::validation_text`
or receive the LOC keys. Reporting appends to a type 11 vector at
`0x87150719`, preserving an existing non-vector value. The simulator stores
vector elements in index order in the variant's owned entries.

`deal:IsValid(true)` and `item:IsValid([deal,] true)` return a boolean,
the native integer status and a fresh results table. Without a truthy
details flag they return only the first two values. In Civ6 the vtable at
`0x53a6398` resolves slot `+0xb0` to `PushDataVariantMap` at `0x32464a0`.
The false flag skips name resolution at `0x3bf3fee`. Lua sees the signed
key `-2028665063` and a one-based list of strings written at `0x3bf40b2`.
An empty table can accompany a rejection and a message can accompany a
successful gold check. [LuaJIT checks](../tests/GameCore/Lua/Diplomacy.cpp)
exercise computed proposals. No live comparison was performed.

## Editing and validating proposals

Value searches compare the exact type and 32-bit value, accept zero as
a subtype wildcard and allow reversed bidirectional terms. Clearing by
value also accepts the type wildcard. Removal by index follows associated
terms. Bulk addition consumes the input list.

`Instance::Validate` at `0x2c69320` asks each linked term to validate its
associations, discards the boolean result and removes invalid terms. With
no existing links, it asks the term to generate associated items. If any
are generated it adds them, protects those pointers during one removal
pass and restarts. Removal snapshots IDs, validates against a null proposal
before checking exclusions and removes connected items recursively. Any
removal restarts the scan. An isolated invalid item can survive to the
final `IsValid` check. Enactment calls that status check directly.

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

For a captive bind the sender's `Simulation::Elimination::Captivity` and the recipient's
`GameCore::Player::Espionage`, including capital and unit creation. The stored index
identifies the veteran name. Validation also checks the spy's owner.
A missing capital preserves the capture. Once the return is attempted,
the recipient loses all off-map entries with that name and the captor
loses matching owner/name entries, even when unit creation fails.

### Great Works

Bind both players' `Simulation::Relics::Player` views to the same game culture and to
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

Registration at `0x2c73b80` inserts favor, gold, resources, cities,
agreements, captives and works. The wildcard query traverses the unsigned
hash table. The order in `TestAllCandidates` is inferred from XP2 insertion
at `0x2bb1cb0`, rehash at `0x2bb1e90` and the Linux host's prime rehash
policy (2, 5 and 11 buckets). The local inventory links the query at
`0x2c75370` to creator dispatch at `0x2c74640`. The order has no live
verification. Wildcard tests check the gameplay RNG call count.

Negotiation choices and noninteger variant payloads remain external.
The internal fixed-offer test at `0x2c75a60`, compiler-generated deleting
destructor wrappers, presentation functions and logging are excluded.
The peace exemption reads the proposal with `Instance::FindItemByType`. Treaty
bindings supply live war state and the declared aggressor; without that binding,
the default is peace. Valuations and diplomacy blackboard changes still need
their owning gameplay inputs. Visibility and event subscribers remain external.
Callbacks must preserve the lists being visited. Reporting uses callbacks and reason codes. Logging is omitted and
localization uses host inputs. These functions make no direct RNG calls.

[Manager tests](../tests/GameCore/Diplomacy/Deal/Instance.cpp) and [item tests](../tests/GameCore/Diplomacy/Deal/Item/Terms.cpp) use instruction-derived expectations and
synthetic player state. No live engine or archived deal trace comparison was
performed. Downstream effects and RNG consumption remain unverified.

## Proposal terms

The [direct term tests](../tests/GameCore/Diplomacy/Deal/Instance.cpp) cover field access, association checks, rejection by item position, value categories, amounts and exclusion between terms. XP2 removes matching items from the front, processing the replacement at the same index after each erase. Bidirectional items can match the reverse order. The type wildcard is `0xc4facbf2`, and subtype zero skips the subtype check. Setting unacceptable indices leaves existing flags intact and ignores negative and out-of-range positions.

Gold checks matching endpoints and the distinction between immediate and ongoing payments. Favor checks for two immediate transfers without testing direction. Resources compare endpoints and subtype. These three classes first require the same type and subtype. City, captive and Great Work terms dispatch to their own equivalence checks. Associated validation visits all non-null items, even after a failure. Research agreements return category `0x58ff9801`. Other agreements return zero.

The value setter takes the same inline signed or unsigned 32-bit parameter as the proposal stream. Captives and Great Works use signed values. Cities use unsigned IDs. Resource values translate through loaded definitions. The resource reader resolves the incoming value once, then passes the result through that setter for XP2's second lookup. Native symbols, virtual slot relocations and disassembly supply the test expectations. No original-engine run was used.

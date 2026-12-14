# Deal orders and messages

The [function records](functions/deal_messages.tsv) cover submission,
serialization and execution for the Linux XP2 `DiplomacyDeal` message.
Use one [deal manager](deals.md), one [diplomacy manager](diplomacy.md)
and the same [message context](messages.md) as the turn processor.

## Binding

Call `Simulation::DealMessages::Bind(context, diplomacy, deals)` after message manager
initialization. Bind `context.effects.diplomacy` to the same diplomacy
manager for pending statement processing. Keep all of these objects and
the deal context alive through receiver destruction. Resource messages
also require `Simulation::Deals::Context::definitions` pointing to the loaded
`GameCore::AI::ValueManager`, with resource indices matching the stockpiles.

Construct `Simulation::DealMessages::Requests{context, diplomacy, deals}` and a
`GameCore::Cache::Diplomacy::Deal::Manager` referring to those requests. Use the outgoing slot
for terms. The built-in statement factories handle offers, demands and
replies. The optional `Statements` callbacks override construction and
receive a borrowed deal. Use `Simulation::Messages::BindDiplomacy` on the same queue
to deliver these statements. Set `diplomacy.deal_report` to observe the
report fields. Player choices are external.

## Offer statements

Make Deal and Make Demand statements carry a nested vector map, action and
previous action. The vector map stores the ID, parties, three flags and
a serialized proposal. Only the bytes at key `0x9740dd19` restore the deal.
An absent key leaves the destination unchanged. On receipt the manager
removes the pending pair before populating outgoing and incoming working
slots. The two slots own their terms independently.

Both offer types report the Make Deal action hash. A pending notification
uses the offer's embedded action to decide whether it requires a reply.
The multiplayer notification override at `0x291af80` removes matching
notifications in both directions for an already delivered offer. Otherwise
the base handler sends the typed fields through the diplomacy notice
callbacks.

The XP2 response table at `0x2f30610` selects acceptance, rejection,
adjustment or a default response. The controller type of the replying
player determines acceptance and rejection subtypes. Queued protocol
acknowledgments follow the session history and the initiator's control
type. These acknowledgments do not decide whether to accept an offer.

The synthetic two-player test changes the working offer after submission,
receives the original terms and accepts through the reverse session.
It checks both balances and session closure. A separate test changes
summary fields while keeping the serialized terms intact.

## Request and dispatch

At `0x2c74aa0`, a disabled action or unavailable working deal returns zero.
Close skips validation. Other actions return any non-success status before
changing flags. Demand sets only the demand flag. Gift sets only the gift
flag and becomes Propose. Propose and Inspect infer a gift when all terms
are from the sender and at least one term exists. The proposal's party order
can differ from the sender and recipient order.

* With two externally controlled participants, processing is direct. With
  a human sender and an externally controlled recipient, actions 3–7 also
  process directly, passing true as the final flag. With two humans, only
  the local sender proceeds past the flag changes.
* The remaining path appends a directed pending pair, even if already
  present. Actions 1, 2, 8 and 12 can broadcast a deal packet. For an
  externally controlled sender, this requires the local recipient and a
  previous action other than Equalize or Inspect.
* Broadcast precedes statement creation. The current or previous Demand
  selects the demand statement class. A reply to Equalize or Inspect in
  an open session calls `ProcessStatement` immediately. Other replies call
  `AddStatement`. A return of 1 alone does not establish delivery or enactment.
* `DiplomacyDeal::Execute` at `0x2d22660` calls `ProcessDeal` with false and
  then `Processor::GameUpdate` regardless of the returned disposition.
  Enactment validates again and affects live treasuries and stockpiles.
  The message never requests turn unready. The pending queue owns encoded
  bytes and reuses one receiver per binding.

## Wire evidence and limits

The matching Linux XP2 library and host have the SHA-256 identities recorded
in `c6-re/docs/linux-unit-wire-variants.md`. Static instructions, DWARF and
ELF relocations supply the following layout.

| Part | Fields in write order |
|---|---|
| Message | Type `0xf06250e4`, signed action, sender, recipient, deal |
| Deal | Version 5, ID, two players, enacted, demand, gift, count, then each class hash and item |
| Item | Version 5, ID, parent ID, stored type, subtype, enactment turn, duration, from, to, renewed flags, locked, unacceptable, parameters |
| Parameters | Version 1 and an ordinary typed variant map |
| Gold | Class `0x05eb0df7`, item, version 1, amount |
| Resource | Class `0xc03f9783`, item, version 2, amount |

Flags are single bytes. Other fixed fields are little-endian 32-bit words.
The stored type starts at zero independently of the class hash. The name
pointer at `0x3c005c0` resolves to `0x2f7ba65`. The host's map wrapper
at `0x3961f20` supplies option zero, so the writer uses an unsigned count
and numeric keys in ascending unsigned order without names. The local
adapter handles inline signed or unsigned 32-bit scalars. On read it
consumes optional names without global registration. A resource item
represents parameter `0x234988cf` with its live `resource` index. The
writer substitutes its definition hash in a temporary map. The reader
resolves the hash and translates the result again through the existing
resource index lookup. Version 1 resource tails carry an extra hash.

The trusted stream supports all [seven registered classes](deals.md).
Favor uses a version 1 tail followed by the amount. Cities and Great Works
use version 1 with no extra fields. Captives use version 2. Reading a
version 1 captive resolves its old list position to a veteran name through
the captor's roster. City IDs use unsigned parameters. Work and spy indices
are signed. The reader skips unregistered class hashes without consuming a
payload. Unsupported parameter representations raise exceptions.

## Active deals

`Manager::Write` at `0x2c75720` stores version 2, the next active ID, the
deal count and active deals in insertion order. `Manager::Read` at
`0x2c755b0` clears owned deals first, rejects versions above 2 and keeps
the previous next ID for versions 0 and 1. Each decoded deal is added to
both player lists. Local adapters discard stale borrowed views and restore
timed gold lookup records. The caller must load the matching player state
including treasury keys, resource reservations and treaty effects.
Loading does not replay enactment. Working offers are separate.

Enactment stamps survive both base and whole-deal reads. Use trusted
inputs with live bindings, since destroying an active item can revoke a
treaty or export. The reader installs the stamp after the base payload
succeeds, to avoid revocation on a truncated base item. The queued open
borders test checks one-way access and revocation after three turns.
The native default constructor leaves the message
scalars unset. Local defaults are action zero and players −1. Debug output,
allocator bookkeeping and localized reason maps are omitted.

[Direct tests](../tests/GameCore/Messages/DiplomacyDeal.cpp) use synthetic byte expectations,
legacy version gates, an invalid acceptance, external responses, queue
delivery, recording and replay. The accepted offer pays four gold and
exports two resource units for two turns. The replay checks the same
effects and processes a pending statement after the player update.
No captured deal message or live engine result was compared. The traced
deal paths make no direct RNG calls. Downstream updates and supplied
subscribers can consume gameplay RNG.

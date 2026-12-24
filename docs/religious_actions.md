# Religious Heal, Condemn Heretic and Spread Dissent

The [function records](functions/religious_actions.tsv) cover 71 distinct Linux
XP2 addresses.

## Game state

The expansion registration replaces slot 9. Spread Dissent takes slot 38.
The manager's `hold_cycling` map represents loaded command definitions.
A false entry still permits Spread Dissent.

## Combat modifiers

[Religious combat](melee_operations.md#religious-combat) shares the city
and player state with these handlers. The city combat modifier accumulates
signed whole points from Q8 amounts. Combat immunity remains independent.
Size `GameCore::Player::Religion::strength_by_religion` by the religion definition
collection before applying an indexed effect. An empty vector represents
no active bonuses during combat. The player strength lookup uses the unit's stored index by
default.
Only positive bonuses contribute. At `0x23d883a` and `0x23d885c` the
player effect clears the return register after applying or reversing the
delta. Both operations therefore return false despite changing state.

## Order and side effects

* Religious Heal requires positive healing charges and movement even in
  preview. The center comes first, followed
  by directions 0 through 5. This can include the actor and foreign units.
  Start reports the action even with no targets. A nonempty list heals each
  resolved key, spends one charge, dispatches the initial count through
  game signal offset `0x14d0`, then reads charges again. The actor finishes
  movement or enters delayed death. Only the action byte is set. On death
  the operation queue retains its front node until cleanup.
* Condemn Heretic checks delayed death, human activity, movement, combat
  strength, domain and embarkation. XP2 allows the ability to fight while
  embarked. Both previews require another owner's key on layer 3 at the
  current location. The base handler tests war before the founded religion.
  XP2 first excludes the actor's founded religion. Positive condemnation
  favor then takes precedence over a Congress ban, followed by the war
  check. A rejection can report all three reasons. The XP2 execution loop
  requires a resolved religion and skips the ban check. It requests delayed
  death, notifies the victim's owner, applies capture pressure and then
  awards favor with reason 1. Both variants finish moves even if no victim
  remains on a valid plot.
* Combat pressure uses the losing religion's founder. Multiply the amount
  by 100 plus the founder's combat loss modifier in signed 32-bit arithmetic,
  divide by 100 toward zero, then convert to Q8. Each city within the
  inclusive radius loses positive pressure before receiving any winner's
  pressure. Removal attributes the change to the responsible player. The
  gain passes player −1. A city with combat immunity protects its owner's
  founded religion against loss and excludes foreign gains if its owner
  founded a religion. City majority alone gives no protection.
* Spread Dissent checks `ABILITY_SPREAD_DISSENT`, ordinary action charges
  and movement. Full admission scans the center and first ring for another
  owner's city-center district. Start uses the city owning the actor's tile
  regardless of the location parameter and the working city. Missing city
  or zero damage ends execution. Signed Q8 loyalty loss precedes the charge
  report. With remaining charges the formation completes movement and
  finishes moves. Otherwise a configured relic is attempted before delayed
  destruction. Both branches then run the base command report.

## Evidence

The pinned library SHA-256 begins `a0b6611f45ed28fa`. The research archive
`c6-re/artifacts/linux-operation-registry/native-1.json` (SHA-256 prefix
`d8a43667523e9385`) supplies Religious Heal's slot 55, hash `0xb2bdb074`,
reverse lookup and null parameter factory `0x2d96820`. Relocation `0x3b00338` resolves the target scan at
vtable offset `0xc8`. Relocation `0x3ab31a8` resolves the unit manager's
Kill call at offset `0x68`.

Both condemnation loops cache the layer end before removal. Delayed death
removes the key immediately. Erase at `0x2a4f060` shifts later keys and
the trailing element destructor at `0x243c170` does nothing. The C++ loop
retains the initial number of slots and refreshes the live prefix, avoiding
reads beyond the live container. This is an inference from
disassembly.

# Religious unit operations

The [function records](functions/religious_units.tsv) cover the unit religion
component, Spread Religion, Remove Heresy and player yield grants. The checks
use a synthetic city, unit and formation in the [founding world](found_city.md).

## Evidence

The Linux registry at `/home/phulin/c6-re/artifacts/linux-operation-registry/static-inventory.json`
identifies the two Spread Religion registrations with hash `0x5eea3a1a`
and Remove Heresy with `0xe24f39a9`. The local inventory's `dispatch.tsv`
shows which handlers the initialized XP2 registry selects.

| Operation | Observed ID | CanStart | Start |
|---|---:|---|---|
| Spread Religion | 38 | `0x2dacdc0` | `0x2dc8650` |
| Remove Heresy | 29 | `0x2da9850` | `0x2dad1f0` |

The implementations follow disassembly of the pinned Linux XP2 library in
[the handoff](../HANDOFF.md). The relocated virtual tables identify target
selection at `0x2dad800` and pressure calculation at `0x2dad960` for both
operations. The base asset's `globalparameters.xml` sets
`RELIGION_SPREAD_STRENGTH_MULTIPLIER` to 200.

## State and dispatch

Register `GameCore::Unit::Operations::XP2::SpreadReligion` and
`GameCore::Unit::Operations::RemoveHeresy` in `Simulation::SkipTurn::Context::handlers` with the
runtime IDs. The requests have no parameters. Bind `SpreadRules` to the
current world, yield definition order and yield indices. Its tag query
returns the cached definition's `CLASS_INQUISITOR` membership or an empty
optional for a missing definition. Supply consistent map and roster state,
including the per-plot city flag, live city records and the religion manager's
city spans. Keep these objects and the handlers alive through dispatch.

`StartingGrants::InitializeUnit` initializes the component after disaster
charges and before initial abilities. Each roster entry owns charge counts,
modifiers and an ordered list of initiation yields per citizen. The component
keeps the reporting parent's owner and unit ID. The movement store supplies
the same unit's religion type and strength for placement queries. Set the
religion using a collection index or type hash and the ordered definition
hashes. The caller supplies religion choice and routes [ability changes](religion_modifiers.md). A negative
per-citizen modifier removes all rows with matching yield and opposite amount.

## Decisions and effects

- Both checks require positive spread charges and movement, even when only
  querying visibility. Spread Religion also requires a religion and a valid
  unit definition, and rejects inquisitors. Remove Heresy tests the tag only
  when both definition lookups succeed and skips the religion check.
- An owned city plot at the origin has priority. The next search checks all
  six directions in order, including wrapped neighbors. The no-foreign flag
  tests each resolved city's owner. A supplied preview uses
  `GameCore::City::Religion::SimulateSpreadReligion` on copied pressure entries.
- Scale strength in Q8, convert to whole points, subtract damage and floor at
  zero. A positive foreign bonus then scales the remaining pressure in Q8.
  With strength 99, multiplier 125, damage 20 and a 33 percent bonus the
  result is 35,069 raw Q8 units.
- Start resolves the target again. No target sets only the removal flag.
  With a target, capture the initiation flag before evicting other religions
  and applying pressure. The [city religion](religion.md) component updates
  followers and conversions. The reward requires an uninitiated religion
  that holds the resulting majority.
- The base handler grants a defined flat yield even when negative. XP2
  iterates yield definitions, adjusts each population product for game speed,
  adds the matching flat amount and grants only positive totals.
  `StartingGrants::GrantYield` routes culture and science to the current
  progress managers, gold to the treasury and faith to the religion balance.
  Unhandled yields do nothing.
- Spend the charge after rewards. A positive balance finishes the unit's
  movement. Otherwise report depletion and request delayed destruction.
  This removes the unit from the map and retains its roster entry until
  [cleanup](unit_lifetime.md). A target still spends a charge if the unit
  has no assigned religion.

## Spread reports

Bind `SpreadRules::observer_can_see`, `local_visibility` and `city_report`
alongside the operation effects. The observer query precedes target selection.
If true, the unit sends its coordinates in event `0xb6b48d9c` even if the
order subsequently misses. With a target the handler samples local unit
visibility before the started event. A visible actor sends event `0x981a9186`
with subtype `0xcfeda39a` immediately afterwards.

Pressure addition precedes the city report and the majority check follows it.
The city receives event `0x45b517d6` with faith subtype, whole pressure,
religion type and city location. For a missing religion record, the base
operation omits the name. XP2 supplies an empty name at `0x2dc88fe`.
The handler rechecks observer access after each grant. A visible grant
reports the same event group on the unit with the grant's yield subtype
and unit location. Culture, faith, gold and science include a whole amount.
Other yields supply an empty message. The host resolves religion names and
renders text. Absent visibility callbacks return false and an absent city
consumer discards its report.

## Verification limits

The [tests](../tests/GameCore/Unit/Religion.cpp) exercise both handlers directly and
through registered orders, check event order and verify unchanged gameplay
and map random streams. The two-spread case uses a foreign population-three
city at 67 percent speed. It awards nine faith and six gold once, restores
the formation's movement and exhausts the unit on the second spread.

These are synthetic tests against static control flow. There is no native
execution comparison for these operations. The preview returns projected
majority and followers only. A separate synthetic order routes the conversion
through `PlayerReligionReceived`. The test subscriber adds a per-citizen
modifier before initiation and the XP2 grant reads the new amount. This
binding demonstrates event timing and uses an externally chosen modifier.
City lookup uses the live records' coordinates in place of the engine's
city container. The host supplies tags, definition data and downstream
subscribers. The additional unit modifiers are stored and tested here.
See also [religious healing](religious_actions.md).

# Religious unit operations

The [function records](functions/religious_units.tsv) cover the unit religion
component, Spread Religion, Remove Heresy and player yield grants.

## Evidence

The Linux registry at `/home/phulin/c6-re/artifacts/linux-operation-registry/static-inventory.json`
identifies the two Spread Religion registrations with hash `0x5eea3a1a`
and Remove Heresy with `0xe24f39a9`. The local inventory's `dispatch.tsv`
shows which handlers the initialized XP2 registry selects.

| Operation | Observed ID | CanStart | Start |
|---|---:|---|---|
| Spread Religion | 38 | `0x2dacdc0` | `0x2dc8650` |
| Remove Heresy | 29 | `0x2da9850` | `0x2dad1f0` |

The relocated virtual tables identify target
selection at `0x2dad800` and pressure calculation at `0x2dad960` for both
operations. The base asset's `globalparameters.xml` sets
`RELIGION_SPREAD_STRENGTH_MULTIPLIER` to 200.

## State and dispatch

The requests have no parameters.

Each roster entry owns charge counts,
modifiers and an ordered list of initiation yields per citizen.

## Decisions and effects

- Spread Religion also requires a religion and a valid
  unit definition, and rejects inquisitors. Remove Heresy tests the tag only
  when both definition lookups succeed and skips the religion check.
- An owned city plot at the origin has priority. The next search checks all
  six directions in order, including wrapped neighbors. The no-foreign flag
  tests each resolved city's owner.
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
  Unhandled yields do nothing.
- Spend the charge after rewards. A positive balance finishes the unit's
  movement. Otherwise report depletion and request delayed destruction.
  This removes the unit from the map and retains its roster entry until
  [cleanup](unit_lifetime.md). A target still spends a charge if the unit
  has no assigned religion.

## Spread reports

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

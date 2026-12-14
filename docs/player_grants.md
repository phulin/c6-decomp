# Player grants and production orders

[Player grants](../include/GameEffects/Effects/PlayerGrants.hpp) borrow an initialized player.
The host resolves effect arguments from the active ruleset. The individual
C++ entry points and tests are listed in the [function records](functions/player_grants.tsv).

## Projects

Bind the grants to `ProjectProduction` to make `CanAdvance` consult the
player's project counts. Keep the grants alive while that binding is in use.
Supply a queue lookup for the IDs in `player.city_order`. The project lookup
can resolve raw types. The build queue itself uses project indices.

A grant increments the project's signed count. Eligibility requires a
positive count. Only a decrement to zero removes orders. The removal pass
visits every city, including those without a matching order.

1. Remove the first matching project. Use the normal front removal path
   for index zero. Report the removal and either a queue clear or a removed
   index unless the city is in delayed death.
2. Restart at the front and repeat until there are no matching orders.
3. Reset in-range stored project production and check whether the city
   needs to choose new production. If any order was removed, check the
   new front once.

## Improvements and feature removal

* Special improvement permissions retain duplicates. Revocation erases
  the first matching entry. The builder checks the live roster in both
  eligibility paths.
* Goody replacements overwrite the indexed entry. Revocation writes the
  absent value even if an older grant was overwritten. The improvement
  entry path reads this table when the live slot has the corresponding
  definition. Older fixtures can still supply the sparse replacement map.
* Set `Simulation::Harvest::Player::live` to read the ordered feature rules. Removal
  drops every entry for that feature whose ban flag **or** yield matches.
  The two separate equality branches at `0x2b322dc` and `0x2b322e2` both
  skip copying the entry.
* Set `Simulation::UnitPillage::Player::live` to read additional plunder amounts.
  Removal erases the first exact match across type, improvement, district
  and amount. Type queries preserve duplicates and insertion order.

The [tests](../tests/GameEffects/Effects/PlayerGrants.cpp) use synthetic fixtures and the
pinned Linux XP2 disassembly. They cover duplicate grants, ordering,
delayed death, a queued unit sharing a project index, negative counters
and the feature and plunder removal rules. No engine comparison was run.

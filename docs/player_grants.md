# Player grants and production orders

## Projects

A grant increments the project's signed count. Eligibility requires a
positive count. Only a decrement to zero removes orders. The removal pass
visits every city, including those without a matching order.

1. Remove the first matching project. Report the removal and either a queue clear or a removed
   index unless the city is in delayed death.
2. Restart at the front and repeat until there are no matching orders.
3. Reset in-range stored project production and check whether the city
   needs to choose new production. If any order was removed, check the
   new front once.

## Improvements and feature removal

* Special improvement permissions retain duplicates. Revocation erases
  the first matching entry.
* Goody replacements overwrite the indexed entry. Revocation writes the
  absent value even if an older grant was overwritten. The improvement
  entry path reads this table when the live slot has the corresponding
  definition.
* Removal
  drops every entry for that feature whose ban flag **or** yield matches.
  The two separate equality branches at `0x2b322dc` and `0x2b322e2` both
  skip copying the entry.
* Removal erases the first exact match across type, improvement, district
  and amount. Type queries preserve duplicates and insertion order.

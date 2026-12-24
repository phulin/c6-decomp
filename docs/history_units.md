# Unit history events

## Game state

A missing trait reference or strategic resource skips that award.

The dispatcher looks up `UNIT_SPY` once at registration.
The stored string is used for an unindexed name. Only the spy level-four
award includes a nonempty name. Other unit types trigger at level five.
Each player has separate first and repeat awards.

## Signal order

* The dispatch at `0x2ba526a` uses game signal offset `0x1428`. The roster
  has allocated and named the unit. The initial placement call comes later.
  Trait, strategic resource and domain awards can all fire in that order.
  Scratch players, levies and heroes are skipped. Formation and domain
  awards each distinguish a world first from later players' personal firsts.
* The [training](training.md) dispatch at `0x28b9f00` uses offset `0x1440`.
  [Heroes](heroes.md) subscribe at `0x2655422`. Placement has run and
  construction statistics still exclude the current unit. The count for
  the class's unit type differentiates a recall from an initial appearance.
  A naval hero can also earn the same naval award as an ordinary unit.
  Great Person grants use the later signal after successful placement.
* A concert uses the venue's owning city, including on a plot outside the
  city center. The signal follows the culture effects and precedes removal
  of the performer. Only the first concert per player can earn a record.

History itself consumes no RNG. Formation changes, experience updates and
concerts can invoke other listeners.

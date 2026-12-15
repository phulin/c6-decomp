# Apostle operations

Use the three handlers' static `Register` methods with a
[unit operation registry](unit_operations.md) and shared `Rules`. Bind the
registry to the acting unit's context after registration. Use the same
starting roster, operation queue, movement unit and map in all views.
Supply the two additional definition bits in unit type order. For
conversion, bind a [unit ownership manager](unit_owner.md) for the same
world. The unit retains its existing [religion component](religious_units.md).

## Admission and effects

All three handlers require movement, even for visibility checks. They read
the actor's location independently of the supplied target. Evangelize and
Launch require their respective unit definition flag and a religion founded
by the owner. Neither compares the actor's religion with the owner's.
A visibility check skips charges and territory for these two handlers.
Full admission tests spread charges against the unit definition, then
checks ownership of the current plot. The optional failure vector records
the first applicable reason for report key `0x87150719`.

* Evangelize rejects when earned beliefs plus one reaches the number of
  belief classes. A successful start grants one choice through
  `ChangeNumBeliefsEarned`, with its notifications, then consumes the unit.
  A separate player operation chooses the belief.
* Launch rejects a second inquisition. A charge override other than −1
  skips the charge check entirely. Start sets the player's flag, dispatches
  the launch signal at game signal offset `0x870` with player and founded
  religion, then reads the override again. A cost other than −1 and strictly
  less than the remaining charges is subtracted and ends movement. Otherwise
  the unit is consumed with no charge change. The host can update the
  training view in the signal listener, as shown in the request test.
* Convert requires positive charges and the unit's conversion flag. Full
  admission searches layer zero in directions 0 through 5 and then the
  center. It stops on a barbarian owner. Start collects every matching
  component key in that order, then resolves each through its owner's
  roster and calls `ChangeOwner` with levy disabled and alternate placement
  enabled. It spends one charge for the whole operation. Movement ends
  when charges remain. Otherwise the actor is consumed.

Evangelize and Launch set only the queue removal byte. Convert sets only
the action byte, allowing normal operation continuation when the actor
survives. All three consumption paths use delayed destruction.

The [charge modifier](../tests/GameEffects/Effects/ReligiousActions.cpp) takes a resolved `Amount` in signed Q8, floors it
with an arithmetic shift and defaults to −1. Removal resets the sentinel.
The conversion modifier takes a resolved boolean `Converts`, default false.
Removal writes its inverse. Neither modifier keeps a stack of prior values.

## Evidence and limits

The [function records](functions/apostle_operations.tsv) use the pinned
Linux XP2 library with SHA-256 prefix `a0b6611f45ed28fa`. The reset stores
at `0x2b5ec3c` and `0x2b5ed6b` establish the initial flag and charge override.
The manager vtable at `0x3ab3130` and relocation at `0x3ab31c8` identify
the ownership call through slot offset `0x88`. The base parameter factory
at `0x2d96820` returns null for all three handlers.

The local archive `c6-re/artifacts/linux-operation-registry/native-1.json`
(SHA-256 `d8a43667523e9385bfa9ac35594027609b26d7755551c0bab46d226917899901`)
supplies three out of 63 operation slots for the
[direct checks](../tests/GameCore/Unit/Operations/Apostle.cpp). Other hashes are synthetic.

| Handler | Slot | Hash |
|---|---:|---|
| Convert Barbarians | 5 | 0x4cab9003 |
| Evangelize Belief | 10 | 0xa4a61aed |
| Launch Inquisition | 17 | 0xbcc1d2a7 |

The tests compare registered IDs, hashes, reverse lookups and parameter
kind with the archive. Action and rejection tests use synthetic gameplay
state with live C++ rosters and actual requests. They check unchanged RNG
for these cases. The original engine was not run. Visibility, modifier
argument resolution and downstream subscribers are supplied. Reasons
are recorded without localization. An invalid current plot fails the
territory check defensively. Ownership transfer inherits the placement
and initialization limits described in its module.

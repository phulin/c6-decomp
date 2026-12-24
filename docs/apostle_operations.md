# Apostle operations

The unit retains its existing [religion component](religious_units.md).

## Admission and effects

All three handlers require movement, even for visibility checks. Evangelize and
Launch require their respective unit definition flag and a religion founded
by the owner. Neither compares the actor's religion with the owner's.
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
  the unit is consumed with no charge change.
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

## Evidence

The [function records](functions/apostle_operations.tsv) use the pinned
Linux XP2 library with SHA-256 prefix `a0b6611f45ed28fa`. The reset stores
at `0x2b5ec3c` and `0x2b5ed6b` establish the initial flag and charge override.
The manager vtable at `0x3ab3130` and relocation at `0x3ab31c8` identify
the ownership call through slot offset `0x88`. The base parameter factory
at `0x2d96820` returns null for all three handlers.

| Handler | Slot | Hash |
|---|---:|---|
| Convert Barbarians | 5 | 0x4cab9003 |
| Evangelize Belief | 10 | 0xa4a61aed |
| Launch Inquisition | 17 | 0xbcc1d2a7 |

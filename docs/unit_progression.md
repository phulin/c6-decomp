# Unit progression effects

The [function records](functions/unit_progression.tsv) cover 57 addresses on the Linux XP2 worklist and five supporting functions outside it. Two existing [village records](functions/village.tsv) already cover applying experience and upgrades. The [progression tests](../tests/GameCore/Unit/Progression.cpp), [effect tests](../tests/GameEffects/Effects/UnitProgression.cpp) and [village tests](../tests/GameCore/Player/Goody_Hut.cpp) call the new entry points directly.

## Evidence and bindings

I checked the pinned Linux XP2 library against the SHA-256 in the handoff. The prior research in `c6-re/evidence/linux/tribal-village-xp-attachment.json` covers the experience grant. The remaining functions use static instruction and relocation evidence. The unit manager vtable begins at `0x3ab3130`. The following offsets use its address point at `0x3ab3140`.

| Offset | Target | Use |
|---|---|---|
| 0x58 | 0x26aef20 | Create a unit by player, type and plot |
| 0x68 | 0x26aeff0 | Request delayed death with killer −1 |
| 0x88 | 0x26af340 | Transfer without levy, alternate placement or output |

The caller supplies resolved modifier arguments, definition indices and signal listeners. Numeric arguments enter as signed Q8. The arithmetic shift at `0x1fccdb0` rounds negative fractions down. The general experience modifier converts the signed amount into a Q8 fraction each time it changes. Applying and removing one percent can therefore leave one fewer Q8 unit. The attack modifier stores the percentage directly in Q8 until the attack query.

Attach and detach update the modifier owner's build-charge count by unit type. The owner query can return no player. A missing unit type tries the Builder hash `0x11d57532`. Apply and remove change the subject unit's charges, then request death if both charges and combat strength ignoring embarkation are zero. The host determines which units receive the effect.

The army and corps effects select the land slot only for domain 2. The prerequisite effect preserves each omitted prerequisite. Formation changes update live combat, and modifying strength refreshes existing formations. Promotion grants follow the resolved list in order and bypass random choice restrictions while checking class, prerequisites and duplicates. Operation changes use the same disabled flags as operation admission. Removal writes the opposite value even when the operation was already available.

For a unit grant, bind the source owner's roster, map, persistent experience store, creation signal and stats via `CityTraining`. The source plot supplies the location. A missing plot is treated as invalid. The original assumes a plot object. A missing replacement does not fall back to the original type. Any negative experience fills the gap to the next level. The creation signal receives no city and precedes construction statistics. The grant returns true even on failed allocation. The village XP and upgrade effects return false after applying their changes.

The synthetic grant test checks exact gameplay RNG state after the promotion threshold draws and verifies that map RNG remains untouched. Existing [village comparisons](village.md) use archived Scout entries. There is no new engine comparison. Modifier scheduling, archive dirty tracking, interface resolution, placement queries and downstream subscribers remain outside these tests.

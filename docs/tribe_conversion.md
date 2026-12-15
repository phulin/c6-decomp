# Barbarian clans and city-state conversion

[Implementation](../src/GameCore/Barbarian/Conversion.cpp) · [Bindings](../include/GameCore/Barbarian/Conversion.hpp) · [Tests](../tests/GameCore/Barbarian/Conversion.cpp) · [Function records](functions/tribe_conversion.tsv)

## Binding a game

Use one initializer, gameplay stream, [founding world](found_city.md),
[tribe lifecycle](tribe_lifecycle.md), elimination manager, eras and contacts.
Bind the lifecycle first, then call `TribeConversion::Bind` once and keep
these objects at stable addresses. This replaces the clans activation,
game start and training hooks. With the capability enabled it appends
to tribe creation and binds the clans manager to the shared `city_built`
signal. Subsequent manager initialization reuses that connection. Call
`ClansManager::Uninitialize` before releasing the borrowed services.
Supply the ordinary NPC placement, technology and AI hooks separately.
On a fresh game call
`Reset` to scale the threshold and clear the claim timer. After loading
state call `InitializePostLoad` to refresh eligibility.

Provide the Standard conversion points, Standard claim interval, strength
range, unit tags and trait hashes, ordered civilization traits and resolved
tribe unit conditions. The grants manager supplies Economic scaling.
`stats_for` must return the new owner's live stats. Bind `change_owner`
to `std::ref` of the game's [unit owner manager](unit_owner.md). Use the
shared visibility manager and initialize diplomacy for newly allocated
players. The improvement entry binding keeps the yield map synchronized
with territory changes. The caller provides player initialization effects,
additional subscribers, reports, notifications and the PlayerIntroduced
rules hook. Use the same stream for NPC activation and the initializer.

## Selection and effects

The slot count includes every status 5. Validity refresh checks the count
once and walks all tribe records in order. It disables a tribe by writing
−1 and re-enables it at zero. Repeating the same state preserves the
points. Tribe creation and city placement trigger a refresh. For both
ordinary and transferred cities, each tribe with positive bribe time
against the current owner then expels its eligible units. This happens
during `city_built`, before the placement dispatcher reports `created`.

On the first activation XP2 repeats the unowned founding check for each
valid camp and selects at most one tribe with at least 100 percent progress.
Neither this test nor the conversion itself checks the alive flag. The
weight is the raw points value. The percentage multiplies by 100 with
32-bit wrap and divides with truncation. Selection reuses the grants
weighted draw, which has the same arithmetic as XP2's one-inline-element
specialization at 0x263ce80 and 0x263ef30. It narrows the total to 16 bits,
draws even for one entry and returns the final item on fallthrough.

Conversion checks the name, first reserved slot and site again. It writes
status 1 and reports that change before initializing the player with the
slot's handicap ID. Failed initialization leaves the slot consumed. Success
sets the player alive, assigns the starting plot, initializes listeners,
sets the era, invokes the external control hook, calls the empty XP2
`InitializeCivilization` and records the strongest
available melee, ranged and bombard values across six tags. The game
signals the new player and introduces it with reason 0xc6b5c993. Next
come foreign expulsion, guarded camp removal and creation of an original
capital. Even failed founding continues to the unit pass. Each living,
non-delayed, eligible unit of this tribe transfers to the city-state.
The caller overwrites the transferred unit's original owner, then runs
post-load AI initialization and signals conversion. Living players who
revealed the camp meet the new player. Human viewers get a notice after
the meeting call.

## Unique units

Game start rebuilds the ordered claim list from traits of civilizations
absent from the ever-alive majors, excluding TRAIT_BARBARIAN. Duplicate
joins survive. A claimed unit can train directly. Other overrides require
the first matching tribe condition, any resolved replacement's availability,
no matching major civilization and a count below the per-tribe limit.

After conversion the timer advances. When due, only living tribes take part
in a second draw weighted by 100 divided by one plus their claim count.
The selected tribe needs positive melee and ranged maxima among units it
can train normally. Unclaimed units must fit a tribe tag, era and both
scaled strength ceilings. The weight is the larger deficit from those
ceilings, with zero ranged deficit for non-ranged units. Success records
the claimant and turn before signaling and resets the timer. Failure
leaves it due for the next activation.

## Evidence and limits

The local Linux research search did not locate a clan conversion capture.
Control flow comes from the pinned XP2 library. The subscription at
0x2637470 and forwarding thunk at 0x263ccb0 identify the city signal at
offset 0x288. Relocations at 0x3b1c648 and 0x3ab31c8 identify the gameplay
RNG delegate and ChangeOwner. The tests use synthetic data throughout.
They check a turn crossing the threshold, exact gameplay seeds, a three-draw
conversion and claim, a 16-bit total wrap, failed initialization, failed
founding and a live capital with two unit transfers and revealed contacts.
No original engine runs or recorded comparisons were made.

The existing initialization, city creation, placement and unit replacement
subsets still apply. Definitions and references are resolved by the host.
A failed replacement allocation raises a local error where XP2 assumes
a non-null output. The module does not provide a database loader, game
save wiring, AI strategy, localization or logging backends.

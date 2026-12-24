# Map component turns

The [function records](functions/map_turn.tsv) cover the Linux XP2 feature and river turn paths.

## Map registration

The XP2 map registers Feature after Route. `GameCore::Map::Feature::Manager::Get(game)` and `Edit(game)` resolve the saved slot on the current game map.

The native constructors at `0x2dd9250` and `0x2dd9760` construct the owned containers and the normal volcano's custom name. Placement fills the scalar fields. Copying a site duplicates its vectors and name. Moves use standard C++ storage transfer.

## State and order

A normal volcano reports its own plot before its affected plots. A natural wonder reports only the first tile of a nonempty footprint. Expiry reporting is independent of whether a volcano remains active.

Normal volcanoes with a positive activation turn contribute their entire stored affected list. Wonders use the first nonempty footprint matching the feature. The adjacent-plot call at `0x2dd6d28` passes the outer footprint index as its direction. The inner counter controls six repetitions. Each valid, passable neighbor with a feature other than -1 therefore contributes six copies. The visibility query filters this cache in order, testing revelation before current passability. Initialized wonder footprints must fit the six directions supported by [geometry](geometry.md).

`GameCore::Map::River::Manager` uses river pointers in model order. A lookup by river type returns the first match. A location lookup skips matches without floodplains. Marking a flood updates every match, including rivers without floodplains. The prevention flag is stored with the flood and sent only in its start report.

Both turn paths compare the current game turn with the latest record's start plus duration, wrapping at 32 bits. Only equality sends expiry reports. Repeating the turn repeats them, and skipping the turn misses them. Status queries compare the signed end turn with the current turn and leave output parameters untouched after expiry. Histories persist for severity counts and yields. Map generation suppresses start reports while still appending records. These paths consume no random numbers.

## Volcano setup and eruption risk

Normal placement at `0x2dd1e90` appends the center and the radius-one
neighbors in [geometry](geometry.md) traversal order. It reads configured
realism and expected game turns. Positive frequencies set the Q8 period to
turns divided by frequency and the Q8 chance to 100 divided by that period.
Unfilled severities start with a period of −1 and a chance of zero.
`GetVolcanicPeriod` finds one type per matching normal site, including
unnamed and inactive sites. For each type it uses the first matching site's
periods and recomputes chances at or above the minimum severity, including
negative periods.

The virtual calls in `0x2dd6680`, `0x2dd67e0` and `0x2dd69a0` resolve
through the XP2 feature manager table at `0x3b04a60`. A passable tile off a
floodplain can suffer an eruption beside any volcano. Susceptibility requires
an active neighbor and allows floodplains. For current effects, a volcano
checks only its own eruption history. Other passable tiles off floodplains
take the first erupting neighbor in direction order. These queries consume
no randomness.

## River structures

Each ID resolves to the first matching instance. Missing IDs are skipped and repeated types remain in order. These lists are separate from floodplain membership.

`DamageAllStructures` at `0x2de95e0` looks up the first river with the selected type. On each floodplain plot it calls [district pillage](disaster_damage.md) if present, then checks the live improvement and pillages it if present.

## Evidence

The local inventory identifies the virtual turns at `0x2dd3610` and `0x2de67b0`. The call at `0x2de811e` passes the result of flood prevention district and wonder checks into flood marking.

Visibility is queried separately for each report.

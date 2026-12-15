# Heroes and Legends

The [function records](functions/heroes.tsv) follow the pinned Linux XP2
executable. The local research file
`evidence/linux/tribal-village-boost-resolved.txt` identifies the village
listener. Static disassembly supplies the branches, call order, constants and
RNG bounds below. The gameplay tests use synthetic rules and game state.
The offline comparison below covers saves with no hero class definitions.

## Bindings

Set `state.transfers` before creating components. The default factory creates
the game-owned manager in slot 26 using the transfer world's identity context.
Initialization attaches it to the roster. World turns resolve this slot after
economy. Each `GameCore::Player::TurnManager::hero_manager` should refer to
the same object. Use the same gameplay RNG and
turn processor as the world scheduler. Supply dense class indices, resolved
unit, project, district and Great Work references, era chronology, integer
properties and allowances. Reset the manager and each player component after
loading the rules. Register each valid player with its own existing project
grants and construction stats. Grants need a city lookup for order removal.

Creation and death listeners run on the game unit initialization and first
delayed death signals at game signal offsets `0x1440` and `0x1470`. Sight
feeds first unit encounters, new continents and natural wonders. Village
rewards use the actual plot improvement after attached effects run. The
external callbacks at those sites run after the hero listener. Ordering
relative to unrelated native subscribers is unverified.

The host calls the startup, era, technology, district and conquest handlers
at those events. The unit queue calls the manager's `CanTrain` directly.
Bind `CanAdvanceProject` to the project check. Invoke `CreateHero` from the resolved creation
effect. Additional discovery and claim decisions are external through
`attempt` and `claim_allowed`. Supply any required controller-specific
checks and RNG there. Influence-token discovery uses the shared game signal.

Pass the game parent and transfer world to `HeroesManager::Initialize`.
The registry adapter uses the active game. A missing parent prevents signal
subscriptions and hero claims. Initialize each player's `Heroes` with its
own player instance and keep that player alive until the component is
destroyed. Uninitialization retains the player binding while clearing
the claim and discovery state. The queue checks the claimed class, city
property, owner and faith permission before consulting that player's era
and last appearance. Same-era recall is visible in preview and rejected
at execution. A standalone roster with only class hashes cannot admit
hero training without claim state.

Construction leaves player vectors empty until initialization. The manager
starts with a low lifespan threshold of 10 and the hashed goody hut type.
Uninitialize before releasing the manager to unlink the roster. The unit
hero view borrows roster fields. The death handler copies the class, origin
and parent before the first construction-count check, then uses the copy for
epic placement, antiquity creation and recall permission.

Artifact extraction uses the archaeology Great Work catalog and the culture
object IDs. The optional log receives the first matching class (or -1),
extracting player and work index. For faith notifications, bind each live
CityPurchase in `Manager::purchases` by owner and city ID. Emit
`check_new_faith_purchases` with player, new Q8 balance and old Q8 balance
at the religion purchase signal. This host binding is still external.
The handler walks city slots, checks the real queue and sends a notice
only for a cost strictly above the old balance and at most the new one.
Neither signal spends faith or draws gameplay RNG. Localized presentation
and automatic registration of the random technology boost command remain
outside this implementation.

## Player save and load

Set `PlayerRecords::heroes_stream` to a `PlayerHeroesStream` for the
registered hero player. Supply the same game's history archive for era
lookups and class hashes in definition order. Leave the pointer empty to
use the existing player callback. The [stream functions](functions/player_heroes_stream.tsv)
read directly into live state. They leave the discovery project alone.
Game load calls the registered manager after culture and before analysis.

The version 6 writer at `0x269b310` starts with keyed discovery flags and
the village chance. The constructor at `0x269b610` identifies the next two
vectors as influence chances and suzerain counts. Reset gives each 64
entries. The stream preserves each saved length. The reader at `0x269b3a0`
reads influence chances from version 2, suzerain counts from 4, discovery
weights from 3 and claims from 5, in that order. Omitted vectors keep
their prior values. Unknown flag keys consume one byte and leave existing
flags alone. Unknown scalar class and era references resolve to -1.

Claim rows have their own version. Before version 6 the row reader keeps
the prior last appearance era. The sequence loader clears old claims and
constructs each new row with all four fields set to -1. Truncation can
leave earlier writes in place. Exceptions for short streams, mismatched
flag storage and incorrect owner bindings are local checks. Archive
synchronization metadata is outside the gameplay model.

Run the offline check against the supplied checkpoint 203 owner traces.

```sh
python3 tests/player_heroes_stream.py /home/phulin/c6-re
```

Both snapshots contain 43 identical inactive player components apiece,
540 bytes each. The check compares all 46,440 bytes after loading and
saving, and checks the decoded zero counters. Populated class tables,
weights, claims, historical versions and unchanged gameplay and map RNG
have synthetic tests only. No live engine comparison ran.

## Discovery and world turn

The priority pass visits every undiscovered class in definition order.
Eligible entries gain 90 plus one gameplay draw bounded by 20. An unavailable
class stays in the list at weight zero. District and domain eligibility can
come from separate cities. Stable descending order models the stock insertion
sort range of up to 28 classes. Larger modded collections may break ties
differently. The first non-sentinel class can be discovered even at zero
weight.

Chance checks use the shared inverted speed calculation. A roll equal to the
whole chance succeeds. A chance of at least 100 skips the draw. A village
accumulates whole chances on misses, and a forced village reward leaves the
accumulator intact. Continents require turn two even for forced discovery.
Discovery removes the first matching entry before checking the existing
flag or creation project. A successful grant refreshes the discovery project
before signals and reporting.

At the end of world activation, `0x2656140` aggregates player and class totals
in alive-major and definition order. It only counts a claim when the claimant
has discovered the class. Its optional tracking sink replaces native log
formatting. It consumes no RNG and makes no gameplay changes.

## Claim, lifetime and recall

A valid owning city key commits the claim before unit creation. Allocation
failure leaves the claim, city property and extra hero slots intact. Supply
the building replacement and Great Work rules on the city queue, together
with the resolved hero slot type. Building naming and report delivery use
callbacks. On success each living major rebuilds discovery order before that
player loses project progress and permission. Salvage for other players uses
whole progress and a signed Q8 percentage calculation. An active recipient
needs production rules for its next order. The test checks an inactive
recipient and fractional salvage.

The post-placement initialization signal sets the origin, spends one faith permission,
applies the first matching progression by era chronology, and scales a
positive lifespan by a positive combined player and origin-city modifier.
The current construction count still excludes this unit. A recall updates
the first matching claim's last appearance era. The first death creates an
epic and can place a weighted custom antiquity site when the culture and
archaeology managers are bound. A nonempty candidate list consumes one draw,
even for one plot. An empty list uses the death location. Death re-enables
faith purchase in the original city. Cleanup later removes the unit from
the roster without repeating the rewards.

The lifespan listener at `0x2656d80` emits the hero expiry event only for
a present value of zero. The results listener at `0x2657100` requires two
units and gives the attacking hero priority if both are heroes. It emits
the same expiry event for a dead hero. For a surviving hero with property
`0xf989c41b` and a dead opponent, supply `can_resurrect` and `resurrect`.
The effect receives the encounter plot and the opponent's prior damage.

The unit upkeep pass at `0x2ba79e0` can read the persistent unit properties,
write the decremented lifespan back before signaling, and retain ranged
modifiers for the next visit. Host-provided unit views must borrow the
roster's combat and movement state. The loyalty pass uses wrapped distance
and checks the unit owner's allowance. Supply mutable city views in living
player order. It skips fully loyal cities even for negative effects, applies
the signed Q8 change and then reports the requested whole amount. Melee,
ranged and fortification effects run independently of that loop.

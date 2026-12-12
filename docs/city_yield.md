# City yields

`CityYields` reads population, worker allocations, queue, map and building
ownership from the live city components. The caller owns those objects for
the lifetime of the view. Populate `state.plots` with map indices in city
order, including the center and using −1 for a missing plot. Point
`state.buildings` at the same `CityBuildings` that production changes.

```cpp
c6::CityYields yields{city, citizens, queue, rules, state};
yields.buildings.resize(2);
const auto& types = rules.defs.types;
yields.buildings[0].changes = {{types.production, 2}};
yields.buildings[1].changes = {{types.food, 1}};
const auto selected = yields.CalculateYield(types.production).Value();
const auto general = yields.CalculateYield(types.production, 0u).Value();
```

These example definition indices refer to the test's Palace and Granary.
The city only receives a building's ordinary contribution while it is
present and unpillaged. Both production queries apply general modifiers.
The first includes the current queue kind's bonus and multiplier. Use
both final signed Q8 values for production. The raw attribute base has
yet to receive general modifiers and can already contain the kind bonus.
`DoBuilds` at `0x284dea0` queries both values before clearing every project
yield and the project type. `ClearProjectYields` performs this reset.

## Numeric path

The implementation follows Linux XP2 `libGameCore_XP2.so`, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The starting points were `c6-re/docs/linux-city-treasury-yield-effects.md`
and `linux-granary-growth.md`, followed by inspection of the matching
executable. The [city yield records](functions/city_yield.tsv) and
[expanded food records](functions/food.tsv) identify each query and
its direct tests.

* `0x2897270` accepts a yield index or definition hash. A locked miss
  caches the final scalar. An unlocked query bypasses that cache.
  The host sets `locked` and delivers `OnGameStateLocked` at each transition.
  Only entry into a lock invalidates the cache. Explicit-kind queries
  at `0x2897370` always calculate the result.
* `0x2894ea0` reads the current production kind. `0x2894ee0` accumulates
  tile, building, population, district, trade, Great Work, resource, terrain,
  city, project, faith, production and gold terms. Only positive project and
  faith terms enter the base. Faith conversion uses the final faith yield
  with a recursion guard. Local resource counts contribute quadratically
  at `0x28c6bc0`. The separate query at `0x28c6c70` counts distinct types.
* `0x2895950` multiplies each worked plot's whole yield by ordinary plus
  forced workers. The capital also checks every supplied player improvement
  plot against each outside-territory definition. The terrain effect at
  `0x28963f0` checks working city ID independently of workers, then floors
  the Q8 product for each row before summing.
* `0x2895b60` and its regional loop at `0x2896d00` use the source city's
  power and the receiving city's powered-row bonus. Only local copies get
  local modifiers. Incoming stacking adds every in-range copy. Otherwise,
  the best nonnegative yield wins within a type and mutually exclusive
  types break ties by higher cost, then higher index. Age bonuses apply
  to the owned-building path.
* `0x28965a0` adds the city bonus for units, buildings or districts only
  for production. It converts the queue multiplier minus one to a percentage
  and rounds to the nearest integer, breaking halves toward positive infinity.
  Worship buildings, followers, established governor titles, general city
  effects and diplomacy modify the percentage. The stock power modifier
  returns zero. Food skips happiness and loyalty. The final summed modifier
  has a lower bound of −100 percent.
* Stock population percentages, non-food happiness effects and loyalty
  bands come from the read-only `GlobalParameters`, `Happinesses` and
  `LoyaltyLevels` tables in the archived [growth fixture](growth.md).

## Inputs and evidence limits

The view expects resolved definition indices. Initialize the yield definitions
before constructing it for hash lookup. Without definitions it allocates
the six stock yield slots. Supply city-order plots, the owner's other cities
and their power status for regional buildings, building effects and player
replacements, district instances, and the actual working city IDs for terrain
effects. Bind `district_yield` for completed districts or building district
copies. `DistrictYields` implements pillage, appeal, mirrored adjacency and
district modifiers. Its map-level district adjacency query remains external.

The caller supplies route calculations and counts, local resource counts,
Great Work yields, city and queue effects, current era, power, governor,
diplomacy, happiness and loyalty. The religion component provides majority
and followers. The worship callback resolves the founder and worship building.
Empty trade callbacks signify no applicable routes. Localized breakdowns and
archive dirty flags are omitted. This component draws no random numbers.
External providers retain responsibility for their side effects.

`CheckGranary` uses the three plots from `tests/plot_yield.cpp`, live citizen
assignment and the stock Palace and Granary yields. The first and second
production rates are 4 and 5. Stored food of 3839, 767 and 1535 Q8 and
food yields of 1024 before and 1792 after growth agree with the archived
`action/granary-turn-*.json` fields. Those files do not report the production
rates. The two rates and intermediate completion value of 1280 food Q8 are
unit checks. The test supplies the building placement and growth housing and
amenities. No new original-engine run or general numerical comparison was made.

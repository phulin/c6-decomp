# City yields

Point
`state.buildings` at the same `GameCore::City::Buildings` that production changes.

`DoBuilds` at `0x284dea0` queries both values before clearing every project
yield and the project type.

## Numeric path

The starting points were `c6-re/docs/linux-city-treasury-yield-effects.md`
and `linux-granary-growth.md`, followed by inspection of the matching
executable.

* `0x2897270` accepts a yield index or definition hash. A locked miss
  caches the final scalar. An unlocked query bypasses that cache.
  Only entry into a lock invalidates the cache. Explicit-kind queries
  at `0x2897370` always calculate the result.
* `0x2894ea0` reads the current production kind. `0x2894ee0` accumulates
  tile, building, population, district, trade, Great Work, resource, terrain,
  city, project, faith, production and gold terms. Only positive project and
  faith terms enter the base. Faith conversion uses the final faith yield
  with a recursion guard. Local resource counts contribute quadratically
  at `0x28c6bc0`. The separate query at `0x28c6c70` counts distinct types.
* `0x2895950` multiplies each worked plot's whole yield by ordinary plus
  forced workers. A live citizen component reads workers from the city
  index of the plot's location. The research note
  `c6-re/docs/linux-player-improvements.md` identifies the ordered signed
  plot indices and the independent unsigned size field. The bounded copy
  at `0x2b1d110` uses the vector length and caller capacity. The terrain effect at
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

## District adjacency

The [district adjacency records](functions/district_adjacency.tsv) trace the map
calculation and its modifiers. Each district definition holds indices into
`Definitions::adjacency` in reference order. The player's city lookup rejects ID `0xffffffff` and
uses the low 16 bits of every other ID, as documented in
`c6-re/docs/linux-city-district-state.md`. Neighbor district pointers must resolve to the district on
that plot.

* `0x2a3e980` uses the plot's political owner and owning city. At `0x2a3ea80`
  each definition row goes through the existing [plot adjacency calculation](plot_yield.md)
  with no planning changes or tile output. Each row becomes whole units before
  addition. A missing city still allows the definition rows to contribute.
* City bonuses match replacement districts and retain insertion order. Single
  terrain, feature and improvement checks scan six directions. The district
  check walks ring one and counts completed, owned, non-internal districts.
  These dynamic district and improvement checks allow pillaged neighbors.
  A planned district on the first matching change supersedes that neighbor's
  check. A change with district −1 falls through to the real plot.
* The dynamic district, center appeal and river amounts can combine on one
  row. Division by a tile requirement above one truncates toward zero. Static
  rows use Q8 and can round a negative fraction down. The virtual appeal
  call at `0x2a3ecae` resolves through the plot vtable to `0x2bc96c0`.
* Each list has a shared fallback for out-of-range indices. Multiple
  grants of a mirror increment a count while contributing modified adjacency
  once. The last removal drops the pair. The district's own pillage check
  precedes both ordinary yield and mirrored adjacency.

## Applying yield effects

The [effect records](functions/yield_effects.tsv) identify which products
use native factories. During initialization, `GameEffects::Instance` registers
the supported products selected by the dynamic modifier rows. The factories
read argument strings through `ArgumentProcessor` and look up indices in the
active definition repository.

For example, given an initialized repository, a founded city with a yield
view and effect parameters containing `YieldType=YIELD_PRODUCTION` and
`Amount=0.5`, this adds half a point of production per citizen.

* At `0x2348dd0`, the two processor ranges each hold at most 32 entries.
  Reinitialization clears both lists. The city applies paired entries in
  order, reporting each change even for zero deltas. Missing amounts skip
  that yield. The [plot effect](functions/found_city.tsv) instead retains
  its lists and can use one amount for multiple yields. Its two transform
  functions are at `0x23fcaa0` and `0x23fcab0`.
* Both `0x23a2150` and `0x23a21c0` replace the effect's own building
  index before dispatch. The city-state branch adds after percentages.
  District-wide modifiers scan every building definition and compare
  the prerequisite district reference, including for unowned buildings.
* Placed districts track ordered yield pairs and counts in the archived
  `m_aYieldAdjacencyMirrors` vector. Adding or removing a grant marks the
  vector dirty even if the removal finds no pair. Detached calculations
  use local rows.
* The feature change at `0x2865a00` appends nonnegative amounts with valid
  references. Its negative branch builds a temporary prefix, then destroys
  that vector at `0x2865ad2` without assigning it back. Removing a positive
  effect therefore leaves the stored change intact. Terrain rows follow a
  different rule at `0x2898d70`. The predicate at `0x2899590` removes every
  exact terrain, yield and raw Q8 match.
* Per-population effects convert Q8 through a single-precision float.
  The terrain class effect at `0x23cf8f0` changes the city counter initialized
  at `0x2894522`. No reader was identified in the city calculation. The
  separate improvement effect already feeds plot yields. The appeal effect
  targets the owning entry of `rules.cities` for dynamic adjacency.

The evidence is offline inspection of the same pinned Linux module,
including symbols absent from the active-rule worklist, after consulting
the city and plot yield research above. The 67 product checks bypass
collection enumeration and eligibility.

## Evidence

The view expects resolved definition indices. Without definitions it allocates
the six stock yield slots.

Stored food of 3839, 767 and 1535 Q8 and
food yields of 1024 before and 1792 after growth agree with the archived
`action/granary-turn-*.json` fields. Those files do not report the production
rates.

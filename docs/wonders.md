# Wonder placement and construction

[Function records](functions/wonders.tsv) cover 28 implemented Linux XP2 addresses and
three partial ones. See [building completion](production.md) for the queue,
defense and coastal effects.

## Evidence

The Linux research in `c6-re/docs/native-arena-city-planning-performance.md` identifies
the planning call at `0x1fd552c`. The local inventory links the construction query
at `0x28566e5` to the same builder. Placement control flow comes from the pinned
Linux XP2 library in [the handoff](../HANDOFF.md). The Cities vtable relocations at
`0x3ae2960`, `0x3ae2968` and `0x3ae29b0` identify CanHaveCanal,
GetCanalWonderDirection and OnPreCreateWonder. The base global parameters give
a maximum lake size of nine and two free plots upon wonder completion.

[Tests](../tests/wonders.cpp) use synthetic city, player and map records. They check
acceptance, rejection, ordering, Q8 amounts, map and building state, gameplay
RNG draws on annexation and unchanged counters on other paths. No original-engine comparisons were run.

## Binding the map

Bind `BuildingProduction::wonders` to a `wonders::Construction` for the same
founding record and queue. Use the same buildings for completion and plot yields.
The shared `wonders::World` borrows the builder. Supply placement rows by building
index and initialize the queue's two feature vectors in definition order with
false and 256. The existing building rules supply the general wonder and river
factors. The construction plot determines whether the river factor applies.

* The potential query at `0x2bd5a70` accepts an unclaimed site with no city ID.
  A different assigned city ID or a distance greater than three still fails.
  Actual placement also requires the player's ownership.
* Required features take precedence. A required match or a fallback match in the
  building's valid features bypasses terrain. A city permission, XP2 feature
  permission or available removal instead leads to the terrain check. Flooding
  and work-blocking fallout veto both paths. Explicit terrain lists can permit
  mountains and water. The XP2 canyon query at `0x2bc9c00` always returns false.
* An adjacent improvement can belong to another player. It must have an owner,
  be intact and pass that owner's occupation query. Bind the owner's
  `ImprovementCapture` when occupied improvements exist. Adjacent districts
  require the same owning city and completion. Replacement districts qualify.
  The adjacent resource check uses the raw resource type.
* Bridges require three or four changes in shallow-water state across the six
  ordered directions, with no final comparison back to the first. Two opposite
  passable land plots must exist. Canal wonders reject ordinary canal sites and
  require a direction from the supplied city rules.
* Supply builder flags for parks, coastal land, mountains and harvestable rows.
  Landmass IDs and sizes come from the founding world. The optional fallout and
  climate managers supersede the builder's tile flags. Without a fallout manager
  the tile flag represents both contamination and work prevention.

## Queue behavior

Set `BuildingDefinition::requires_placement` for map placement. The queue
reads that flag at `0x28529a7`, `0x28565a0` and `0x285af87` independently of
`rules.wonder`, which selects the completion bonuses. Buildings without
placement use the prerequisite district or city-center path. An explicit site is
checked at admission and again on becoming the front. The public no-site query
visits all noncentral city plots, including checks for potential alternatives.
The automatic selector at `0x26ac220` instead takes the first matching existing
wonder, then the first eligible plot with all five permissions false. A city
modifier can therefore allow explicit placement while automatic selection fails.

The public construction check at `0x2855e60` records owned mountains and
potential sites on rejected plots, then valid sites, all in city index
order. A failed scan writes a failure message and sets `0x42fe8848`.
A failed explicit site sets only the flag. With diagnostics, a valid
explicit site is checked again with feature removal disabled, then with
resource harvest disabled. The resulting warnings list the feature,
resource, improvement and positive feature surcharge in that order.
Bind `BuildingProduction::production_yield_q8` for both turn estimates.
The cost delta uses the same speed, era and Builder costs as production.

PreCreateBuilding at `0x2852980` compares the full query to separate queries
without feature removal or harvesting. These answers govern clearing. The front
has already checked eligibility. The rules hook precedes SetWonderType, which
removes an improvement even before validating the building. The internal district
identified by hash `0x62f1b509` is created through the owning queue at 100 percent.
The caller supplies district allocation and destruction. Successful placement
records the signed 16-bit plot, reports startup, clears the necessary feature
and resource, signals startup and reallocates citizens. Resumed construction
only reallocates at this stage.

Both estimates and progress use the live river flag and the per-neighbor
product at `0x2852660`. Only factors greater than 256 contribute. Repeated
features count repeatedly, with Q8 truncation after each multiplication.
Completion requests free plots before granting positive wonder yields from
the speed-adjusted definition cost. Ordinary building yield percentages are
skipped. Recording the building location makes the wonder complete for plot
yield queries.

## Completion and competing cities

The Cities vtable entries at `0x3ae29c0`, `0x3ae29c8` and `0x3ae29d0`
identify wonder completion, post-completion and order cancellation. Bind
the same founding world and processor for all participating queues.

* The free-plot hook takes precedence. Otherwise, with `buyable` and
  `workers` bound, the queue calls `World::AcquirePlots` without an initial
  ring. Each nonempty candidate list consumes one gameplay draw.
  `wonder_free_plots` checks two draws and both ownership changes.
* At `0x2bd4de0` the winner sends completion notices to alive humans in
  manager order. Single-player skips the winner’s own notice. Use
  `has_met` for contact with the winner. The notification hook receives
  the underlying site and city for routing. It must handle visibility,
  localization and delivery.
* `RemoveWonderFromCities` at `0x2bd6b30` visits alive players and cities
  in recycled slot order. Every queue removes the building, even without
  a construction plot. For a different city with a saved plot, the losing
  progress is first reduced to whole production. Positive whole progress
  records the plot in the owner’s statistics. The refund scales that whole
  amount by 50 then divides by 100 in Q8. The city receives any positive
  refund even if no order was removed. Active owners immediately credit the
  new front or bank overflow. Inactive owners save it for activation. Supply
  `rules_for` for a replacement order without a bound cost context. Removed
  orders trigger another active production check after the salvage notice.
* The post-completion hook at `0x2bd5110` reads the signed city envoy bonus
  and applies a positive value through the owner’s `PlayerInfluence`.
  Transfer suppresses both the wonder race and this award.

## Canal and bridge effects

OnPreCreateWonder at `0x2bd6740` tries the canal direction and its opposite,
skipping missing neighbors, shallow water and cities. `0x285c730` checks
the canal connection before auto-harvesting, then attempts district
placement even when the check failed. Bind the district placement world
or supply the canal query and allocation callbacks. The site direction
remains an input.

Completion adds domain bit 4 for bridges and bit 1 for canals. The latter
also sets bit 1 on adjacent cities at `0x2bd6560`. Each adjacent unfinished
canal runs district completion without its separate finished report.
A losing canal order removes unfinished connections that also exist in
the losing city’s district list. Bind district destruction for externally
allocated records.

Full terrain and resource subscribers, district ID
allocation, visibility delivery and additional listeners remain external.
The race and canal tests use synthetic worlds and local disassembly. No
native multiplayer execution or full callback RNG comparison ran.

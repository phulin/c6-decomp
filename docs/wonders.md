# Wonder placement and construction

[Function records](functions/wonders.tsv) cover 20 implemented Linux XP2 addresses and
three partial ones. The existing [building queue](production.md) functions remain
partial where other requirements or subscribers are missing.

## Evidence

The Linux research in `c6-re/docs/native-arena-city-planning-performance.md` identifies
the planning call at `0x1fd552c`. The local inventory links the construction query
at `0x28566e5` to the same builder. Placement control flow comes from the pinned
Linux XP2 library in [the handoff](../HANDOFF.md). The Cities vtable relocations at
`0x3ae2960`, `0x3ae2968` and `0x3ae29b0` identify CanHaveCanal,
GetCanalWonderDirection and OnPreCreateWonder. The base global parameters give
a maximum lake size of nine and two free plots upon wonder completion.

[Tests](../tests/wonders.cpp) use synthetic city, player and map records. They check
acceptance, rejection, ordering, Q8 amounts, map and building state, and unchanged
gameplay and map RNG counters. No original-engine comparisons were run.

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

In the supported building catalog, wonders require placement and ordinary
buildings use the existing district or city-center path. An explicit site is
checked at admission and again on becoming the front. The public no-site query
visits all noncentral city plots, including checks for potential alternatives.
The automatic selector at `0x26ac220` instead takes the first matching existing
wonder, then the first eligible plot with all five permissions false. A city
modifier can therefore allow explicit placement while automatic selection fails.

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

The diagnostic maps, complete terrain and resource setter side effects, pillage
listeners, visibility, special building requirements and city rules subscribers
remain external. The host provides free-plot acquisition, special pre-creation
work such as canals, and global winner effects including cancellation in other
cities. This does not settle a race between two cities automatically.

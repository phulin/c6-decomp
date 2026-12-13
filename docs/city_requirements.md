# City requirements

[Declarations](../include/c6/city_requirements.hpp) · [Implementation](../src/city_requirements.cpp) · [Function records](functions/city_requirements.tsv)

Resolve the subject through `CityQueries::city`. A missing interface and
an interface with a null city have different meanings for population.
The views borrow the same population and cultural identity that city
activation updates. Pass the signal bus to each leaf and keep the supplied
unit, city and district views alive while they are referenced.

* **Population** uses the integer part of the Q8 Amount, defaulting to zero.
  Only a missing subject interface permits fallback to the context. A
  population event compares numeric city IDs on the subject, regardless of
  owner, and reads the new population instead of using the event delta.
* **Full loyalty** compares raw loyalty against the configured maximum in Q8.
  Missing parameters fail. Only a matching city component, including owner,
  invalidates the cached result.
* **Garrison** checks defensible districts in city order. The regular lookup
  requires both the presence flag and a unit. For a friendly unit able to
  attack, movement to the city center saves the moving unit for the next
  check. A different destination clears it. While saved, the unit must
  occupy a defensible, noninternal district. The regular garrison flag has
  no effect on this path. A resolved MilitaryFormation of −1 accepts any
  formation on either path. Foreign and noncombat moves leave the cache alone.

The [Granary fixture](../tests/city_turn.cpp) connects population and
loyalty signals during two turns. Religion observes the new citizen before
the population requirement updates. The second turn's loyalty loss clears
the full-loyalty condition. [Isolated tests](../tests/city_requirements.cpp)
exercise both garrison paths, mismatched events, missing interfaces and
thresholds. All three use supplied Linux XP2 disassembly and synthetic
state. No original-engine comparison was run.

## Districts

Bind the city's existing `DistrictProduction` as `CityView::zoning`. Supply
`DistrictRules::replaces` with base district indices in each unique district's
definition order. A generic match takes only the first base on each side,
so two replacements of the same base can match. ExactMatch defaults to
false. A missing exact match becomes `NeverMet` when the player's build
mapping rules out that type. Bind each pending deletion to its live
`CaptureDistrict`. Unbound entries count as unmarked.

An active district must be completed and unmarked. MustBeFunctioning
defaults to true and additionally excludes pillaged districts.
`CityHasXSpecialtyDistricts` uses the existing city count with internal
districts excluded and specialty status required. Its subject lookup
permits a missing-interface fallback to the context.

XP2's Game::Signals debug fields identify construction at +0x528,
destruction at +0x570, pillage at +0x540 and repair at +0x558. Forward
the owning city's component ID at each event. The specific type condition
only subscribes to pillage and repair when functioning is required.
The specialty count subscribes to all four in either mode.

## Buildings

The building condition uses the owner's current replacement mapping.
A present, unpillaged replacement satisfies the requested base type.
Both construction and destruction recheck the subject city's component
ID even when the event concerns a different building type. Pillage changes
also recheck this condition.

The tier condition scans present buildings in definition order for a matching
government tier. Pass a missing tier for an absent definition or null tier
string. A pillaged building still qualifies. Only construction and destruction
invalidate this condition. The signal fields at +0x1f8, +0x210 and +0x228
were identified in the supplied Game::Signals debug information.

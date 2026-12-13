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

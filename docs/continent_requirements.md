# Continental and city-location requirements

The [function records](functions/continent_requirements.tsv) connect the Linux XP2 entry points to [direct tests](../tests/GameEffects/Requirements/Continent.cpp). The tests use synthetic city records, map layers, emergency plots and relation history. The original Linux symbol tables and pinned disassembly supply the branch conditions and event filters. No new engine comparison was run.

Bind the same map for city plots and yield terrain, the initialized player roster, current living player IDs and emergency lookup. Forward the city, player and diplomatic events as described in [player requirements](player_requirements.md) and [diplomatic requirements](relation_requirements.md).

* Coastal and mountain percentages use the subject's cities. A nonempty roster must meet the city minimum. Integer division drops the fraction before a strict comparison, so equality fails both above and below. The mountain search includes the city center and uses the map's hex range check.
* The non-home check compares each subject city with the context player's home continent. The shared-home check compares the two home continents directly. Both reject self and an unknown context home.
* Both occupation events check the city's current owner against either player. They ignore the previous owner. The emergency check instead refreshes on the subject's turn. It requires both a cached continent match and at least one live city.
* An attack on the context continent excludes joint targets and two war types. The peace check uses the subject's recorded aggression against living players on that continent without those exclusions. It also requires matching, known home continents. Declaration and peace signals refresh different checks.

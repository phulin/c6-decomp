# DLC player and wonder requirements

The [function records](functions/dlc_requirements.tsv) cover 18 requirement methods,
nine signal callbacks and the district capacity calculation. The input examples
below come from the Linux XP2 DLC data. The unit tests use synthetic state.
No original-engine comparison has been made for these methods.

| File under DLC | Requirement | Arguments |
|---|---|---|
| grancolombia_maya/data/grancolombia_maya_unitpromotions.xml | PLAYER_HAS_LAHORE_SUZERAIN | LeaderType = LEADER_MINOR_CIV_LAHORE |
| grancolombia_maya/data/grancolombia_maya_civilizations.xml | PLAYER_IS_MAYA | CivilizationType = CIVILIZATION_MAYA |
| nubia_amanitore/data/nubia_gameplaydata.xml | REQUIRES_LAGS_DISTRICTS | DistrictPercentThreshold = 60, AboveThreshold = false, MinDistrictsNeeded = 3 |
| vikingslandmarks/data/vikingslandmarks_citystates.xml | REQUIRES_PLAYER_IS_INDUSTRIAL_ERA | EraType = ERA_INDUSTRIAL |
| babylon/data/babylon_greatpeople.xml | REQUIRE_THIS_WONDER_IS_ANCIENT_OR_CLASSICAL and its inverse | EarliestEra = ERA_ANCIENT, LatestEra = ERA_CLASSICAL |

Supply the civilization and leader hash tables in the player configuration.
The type check takes a snapshot of the subject. An unknown name produces
a zero hash and omits that filter. The suzerain check compares the configured
leader's collection index for each living minor directly. It tries the
context only when the subject lacks a player interface. Every envoy token
event triggers a fresh check.

The district test reads the subject's completed specialty districts through
the score view, including replacements and pillaged districts. Bind the
district placement world and each owned city's production manager. The
capacity sum uses the live city roster. XP2 clamps the sum to at least one
before testing the minimum. The truncated percentage must fall strictly
below or above the threshold. Keep the requirement in a shared pointer so
the city and district callbacks can acquire it through their weak references.

The game and plot factories accept resolved era collection indices through
their argument callbacks. Both tests compare chronology indices. The player
test watches the context player. The plot test uses the building definition
span on PlotConditions and the configuration's era table. A resolved civic
era overrides the technology era. Both bounds are inclusive. Supply the
wonder table and subject city owner for building event filtering.

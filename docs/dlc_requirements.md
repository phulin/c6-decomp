# DLC player and wonder requirements

The [function records](functions/dlc_requirements.tsv) cover 18 requirement methods,
nine signal callbacks and the district capacity calculation. The input examples
below come from the Linux XP2 DLC data.

| File under DLC | Requirement | Arguments |
|---|---|---|
| grancolombia_maya/data/grancolombia_maya_unitpromotions.xml | PLAYER_HAS_LAHORE_SUZERAIN | LeaderType = LEADER_MINOR_CIV_LAHORE |
| grancolombia_maya/data/grancolombia_maya_civilizations.xml | PLAYER_IS_MAYA | CivilizationType = CIVILIZATION_MAYA |
| nubia_amanitore/data/nubia_gameplaydata.xml | REQUIRES_LAGS_DISTRICTS | DistrictPercentThreshold = 60, AboveThreshold = false, MinDistrictsNeeded = 3 |
| vikingslandmarks/data/vikingslandmarks_citystates.xml | REQUIRES_PLAYER_IS_INDUSTRIAL_ERA | EraType = ERA_INDUSTRIAL |
| babylon/data/babylon_greatpeople.xml | REQUIRE_THIS_WONDER_IS_ANCIENT_OR_CLASSICAL and its inverse | EarliestEra = ERA_ANCIENT, LatestEra = ERA_CLASSICAL |

XP2 clamps the sum to at least one
before testing the minimum. The truncated percentage must fall strictly
below or above the threshold.

The game and plot factories accept resolved era collection indices through
their argument callbacks. The player
test watches the context player. A resolved civic
era overrides the technology era. Both bounds are inclusive.

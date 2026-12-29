#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Rules::Buildings::Shared {

class Instance {
public:
    // XP2 declaration 0x26ac030
    Instance();
    // XP2 declaration 0x26ac040
    bool AreSameOrReplacement(GameCore::BuildingTypes eBuilding1, GameCore::BuildingTypes eBuilding2);
    // XP2 declaration 0x26ac150
    GameCore::BuildingTypes GetGenericEquivalent(GameCore::BuildingTypes eBuilding);
};

} // namespace GameCore::Rules::Buildings::Shared

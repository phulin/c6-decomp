#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"

namespace GameCore::Rules::Buildings::Shared {

class Instance {
public:
    // XP2 declaration 0x26ac030
    Instance() = default;
    // XP2 declaration 0x26ac040
    bool AreSameOrReplacement(GameCore::BuildingTypes eBuilding1, GameCore::BuildingTypes eBuilding2);
    // XP2 declaration 0x26ac150
    GameCore::BuildingTypes GetGenericEquivalent(GameCore::BuildingTypes eBuilding);
};

} // namespace GameCore::Rules::Buildings::Shared

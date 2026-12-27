#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_XP2; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_XP2BuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_XP2BuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287b40
    static const char * GetPropertySql();
    // XP2 declaration 0x2287b80
    static void AssignProperty(GameCore::Definition::Building_XP2 * building_XP2, const GameCore::Definition::Building * buildingReference);
};

} // namespace GameCore::Definition

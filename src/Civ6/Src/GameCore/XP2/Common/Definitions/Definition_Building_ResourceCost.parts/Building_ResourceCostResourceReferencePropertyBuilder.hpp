#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building_ResourceCost; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_ResourceCostResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_ResourceCostResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ac0
    static void AssignProperty(GameCore::Definition::Building_ResourceCost * building_ResourceCost, const GameCore::Definition::Resource * resourceReference);
};

} // namespace GameCore::Definition

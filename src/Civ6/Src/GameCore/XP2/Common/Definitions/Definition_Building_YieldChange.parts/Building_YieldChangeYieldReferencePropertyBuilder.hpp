#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building_YieldChange; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class Building_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287bd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c00
    static void AssignProperty(GameCore::Definition::Building_YieldChange * building_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

} // namespace GameCore::Definition

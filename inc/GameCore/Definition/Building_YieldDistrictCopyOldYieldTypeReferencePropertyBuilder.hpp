#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building_YieldDistrictCopy; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2287d10
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference);
};

} // namespace GameCore::Definition

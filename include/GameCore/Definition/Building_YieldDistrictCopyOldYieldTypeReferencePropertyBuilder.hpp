#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287d00
    static const char * GetPropertySql();
    // XP2 declaration 0x2287d10
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference);
};

} // namespace GameCore::Definition

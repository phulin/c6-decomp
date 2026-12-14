#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::Building_YieldDistrictCopyNewYieldTypeReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2287cd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287ce0
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * newYieldTypeReference);
};

} // namespace xp2::GameCore::Definition

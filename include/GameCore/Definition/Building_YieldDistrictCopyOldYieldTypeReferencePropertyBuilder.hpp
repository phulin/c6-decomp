#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder : public ScalerPropertyBuilder<Building_YieldDistrictCopyOldYieldTypeReferencePropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building_YieldDistrictCopy * building_YieldDistrictCopy, const GameCore::Definition::Yield * oldYieldTypeReference);
};

} // namespace GameCore::Definition

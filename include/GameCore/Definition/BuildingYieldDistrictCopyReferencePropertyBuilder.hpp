#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class BuildingYieldDistrictCopyReferencePropertyBuilder : public CollectionPropertyBuilder<BuildingYieldDistrictCopyReferencePropertyBuilder, Building_YieldDistrictCopyReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
};

} // namespace GameCore::Definition

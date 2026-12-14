#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class BuildingYieldDistrictCopyReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>">> {
public:
    // XP2 declaration 0x2286d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2286da0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
};

} // namespace xp2::GameCore::Definition

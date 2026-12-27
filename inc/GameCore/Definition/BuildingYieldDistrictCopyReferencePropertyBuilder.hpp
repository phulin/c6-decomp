#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_YieldDistrictCopy; }

#include "GameCore/Definition/Building_YieldDistrictCopyReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingYieldDistrictCopyReferencePropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldDistrictCopyReferencePropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy> > {
public:
    // XP2 declaration 0x2286d10
    static const char * GetPropertySql();
    // XP2 declaration 0x2286da0
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldDistrictCopyReferenceCollection && yieldDistrictCopyReference);
};

} // namespace GameCore::Definition

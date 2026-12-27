#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_YieldChange; }

#include "GameCore/Definition/Building_YieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingYieldChangesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingYieldChangesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange> > {
public:
    // XP2 declaration 0x2286990
    static const char * GetPropertySql();
    // XP2 declaration 0x2286a20
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_YieldChangeReferenceCollection && yieldChanges);
};

} // namespace GameCore::Definition

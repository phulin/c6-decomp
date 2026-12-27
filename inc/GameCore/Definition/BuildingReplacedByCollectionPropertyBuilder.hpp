#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class BuildingReplace; }

#include "GameCore/Definition/BuildingReplaceReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace> > {
public:
    // XP2 declaration 0x22858a0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285930
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::BuildingReplaceReferenceCollection && replacedByCollection);
};

} // namespace GameCore::Definition

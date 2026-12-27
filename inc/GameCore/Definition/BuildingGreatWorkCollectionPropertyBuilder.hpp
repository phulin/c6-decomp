#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Building_GreatWork; }

#include "GameCore/Definition/Building_GreatWorkReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class BuildingGreatWorkCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::BuildingGreatWorkCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork> > {
public:
    // XP2 declaration 0x22850b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2285140
    static void AssignProperty(GameCore::Definition::Building * building, GameCore::Definition::Building_GreatWorkReferenceCollection && greatWorkCollection);
};

} // namespace GameCore::Definition

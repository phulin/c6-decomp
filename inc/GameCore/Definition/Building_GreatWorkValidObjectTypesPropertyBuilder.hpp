#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building_GreatWork; }
namespace GameCore::Definition { class GreatWorkObjectType; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/GreatWorkObjectTypeReferenceCollection.hpp"

namespace GameCore::Definition {

class Building_GreatWorkValidObjectTypesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::Building_GreatWorkValidObjectTypesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWorkObjectType> > {
public:
    // XP2 declaration 0x22876b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2287760
    static void AssignProperty(GameCore::Definition::Building_GreatWork * building_GreatWork, GameCore::Definition::GreatWorkObjectTypeReferenceCollection && validObjectTypes);
};

} // namespace GameCore::Definition

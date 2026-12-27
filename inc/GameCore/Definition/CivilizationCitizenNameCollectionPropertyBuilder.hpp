#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class CivilizationCitizenName; }

#include "GameCore/Definition/CivilizationCitizenNameReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class CivilizationCitizenNameCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationCitizenNameCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivilizationCitizenName> > {
public:
    // XP2 declaration 0x22896d0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289790
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::CivilizationCitizenNameReferenceCollection && citizenNameCollection);
};

} // namespace GameCore::Definition

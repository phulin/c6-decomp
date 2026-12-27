#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Religion; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/ReligionReferenceCollection.hpp"

namespace GameCore::Definition {

class CivilizationReligionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationReligionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion> > {
public:
    // XP2 declaration 0x2289e00
    static const char * GetPropertySql();
    // XP2 declaration 0x2289e90
    static void AssignProperty(GameCore::Definition::Civilization * civilization, GameCore::Definition::ReligionReferenceCollection && religionCollection);
};

} // namespace GameCore::Definition

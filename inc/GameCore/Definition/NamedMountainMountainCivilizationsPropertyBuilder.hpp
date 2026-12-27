#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class NamedMountain; }

#include "GameCore/Definition/CivilizationReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class NamedMountainMountainCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedMountainMountainCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a110
    static const char * GetPropertySql();
    // XP2 declaration 0x229a150
    static void AssignProperty(GameCore::Definition::NamedMountain * namedMountain, GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
};

} // namespace GameCore::Definition

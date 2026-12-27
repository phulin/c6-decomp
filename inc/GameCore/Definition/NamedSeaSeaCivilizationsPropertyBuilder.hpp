#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class NamedSea; }

#include "GameCore/Definition/CivilizationReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class NamedSeaSeaCivilizationsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::NamedSeaSeaCivilizationsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x229a440
    static const char * GetPropertySql();
    // XP2 declaration 0x229a480
    static void AssignProperty(GameCore::Definition::NamedSea * namedSea, GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
};

} // namespace GameCore::Definition

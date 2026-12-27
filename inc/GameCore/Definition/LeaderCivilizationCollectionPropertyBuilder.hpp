#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Leader; }

#include "GameCore/Definition/CivilizationReferenceCollection.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"

namespace GameCore::Definition {

class LeaderCivilizationCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::LeaderCivilizationCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization> > {
public:
    // XP2 declaration 0x2299040
    static const char * GetPropertySql();
    // XP2 declaration 0x22990f0
    static void AssignProperty(GameCore::Definition::Leader * leader, GameCore::Definition::CivilizationReferenceCollection && civilizationCollection);
};

} // namespace GameCore::Definition

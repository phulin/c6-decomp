#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Definition { class DiplomaticStartState; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStartStateReferenceCollection.hpp"

namespace GameCore::Definition {

class CivilizationLevelDiplomaticStartCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::CivilizationLevelDiplomaticStartCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticStartState> > {
public:
    // XP2 declaration 0x228afb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228b070
    static void AssignProperty(GameCore::Definition::CivilizationLevel * civilizationLevel, GameCore::Definition::DiplomaticStartStateReferenceCollection && diplomaticStartCollection);
};

} // namespace GameCore::Definition

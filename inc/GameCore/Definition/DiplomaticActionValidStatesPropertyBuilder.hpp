#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class DiplomaticAction; }
namespace GameCore::Definition { class DiplomaticState; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/DiplomaticStateReferenceCollection.hpp"

namespace GameCore::Definition {

class DiplomaticActionValidStatesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> > {
public:
    // XP2 declaration 0x228bce0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bd70
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
};

} // namespace GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionValidStatesPropertyBuilder : public CollectionPropertyBuilder<DiplomaticActionValidStatesPropertyBuilder, DiplomaticStateReferenceCollection> {
public:
    // XP2 declaration 0x228bce0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bd70
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
};

} // namespace GameCore::Definition

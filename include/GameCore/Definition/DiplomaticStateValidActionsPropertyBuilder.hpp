#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateValidActionsPropertyBuilder : public CollectionPropertyBuilder<DiplomaticStateValidActionsPropertyBuilder, DiplomaticStateActionReferenceCollection> {
public:
    // XP2 declaration 0x228c910
    static const char * GetPropertySql();
    // XP2 declaration 0x228c920
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && validActions);
};

} // namespace GameCore::Definition

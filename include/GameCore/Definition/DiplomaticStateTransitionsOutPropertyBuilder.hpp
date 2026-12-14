#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionsOutPropertyBuilder : public CollectionPropertyBuilder<DiplomaticStateTransitionsOutPropertyBuilder, DiplomaticStateTransitionReferenceCollection> {
public:
    // XP2 declaration 0x228c590
    static const char * GetPropertySql();
    // XP2 declaration 0x228c620
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateTransitionReferenceCollection && transitionsOut);
};

} // namespace GameCore::Definition

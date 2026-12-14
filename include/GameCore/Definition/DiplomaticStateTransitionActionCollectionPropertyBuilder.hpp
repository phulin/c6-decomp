#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticStateTransitionActionCollectionPropertyBuilder : public CollectionPropertyBuilder<DiplomaticStateTransitionActionCollectionPropertyBuilder, DiplomaticStateActionReferenceCollection> {
public:
    // XP2 declaration 0x228c1f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c2a0
    static void AssignProperty(GameCore::Definition::DiplomaticState * diplomaticState, GameCore::Definition::DiplomaticStateActionReferenceCollection && transitionActionCollection);
};

} // namespace GameCore::Definition

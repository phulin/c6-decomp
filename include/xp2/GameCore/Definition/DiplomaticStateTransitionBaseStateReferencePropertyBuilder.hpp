#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateTransitionBaseStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStateTransitionBaseStateReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c9c0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9f0
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * baseStateReference);
};

} // namespace xp2::GameCore::Definition

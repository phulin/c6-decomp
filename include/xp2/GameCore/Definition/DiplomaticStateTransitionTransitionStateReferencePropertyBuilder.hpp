#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateTransitionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStateTransitionTransitionStateReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228ca10
    static const char * GetPropertySql();
    // XP2 declaration 0x228ca20
    static void AssignProperty(GameCore::Definition::DiplomaticStateTransition * diplomaticStateTransition, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace xp2::GameCore::Definition

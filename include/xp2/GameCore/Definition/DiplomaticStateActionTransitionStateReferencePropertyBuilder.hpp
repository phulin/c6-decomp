#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStateActionTransitionStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStateActionTransitionStateReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c990
    static const char * GetPropertySql();
    // XP2 declaration 0x228c9a0
    static void AssignProperty(GameCore::Definition::DiplomaticStateAction * diplomaticStateAction, const GameCore::Definition::DiplomaticState * transitionStateReference);
};

} // namespace xp2::GameCore::Definition

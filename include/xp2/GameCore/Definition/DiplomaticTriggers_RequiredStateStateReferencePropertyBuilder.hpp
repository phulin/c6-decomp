#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticTriggers_RequiredStateStateReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228cbe0
    static const char * GetPropertySql();
    // XP2 declaration 0x228cc20
    static void AssignProperty(GameCore::Definition::DiplomaticTriggers_RequiredState * diplomaticTriggers_RequiredState, const GameCore::Definition::DiplomaticState * stateReference);
};

} // namespace xp2::GameCore::Definition

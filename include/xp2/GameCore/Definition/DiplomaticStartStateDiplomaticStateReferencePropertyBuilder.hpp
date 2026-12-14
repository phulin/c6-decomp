#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticStartStateDiplomaticStateReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticStartStateDiplomaticStateReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c0f0
    static const char * GetPropertySql();
    // XP2 declaration 0x228c120
    static void AssignProperty(GameCore::Definition::DiplomaticStartState * diplomaticStartState, const GameCore::Definition::DiplomaticState * diplomaticStateReference);
};

} // namespace xp2::GameCore::Definition

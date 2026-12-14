#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticAction_XP1AllianceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticAction_XP1AllianceReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228c060
    static const char * GetPropertySql();
    // XP2 declaration 0x228c0a0
    static void AssignProperty(GameCore::Definition::DiplomaticAction_XP1 * diplomaticAction_XP1, const GameCore::Definition::Alliance * allianceReference);
};

} // namespace xp2::GameCore::Definition

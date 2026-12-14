#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticActionTargetPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bcc0
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * targetPrereqTechReference);
};

} // namespace xp2::GameCore::Definition

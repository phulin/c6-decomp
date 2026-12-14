#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bc50
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc60
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * initiatorPrereqTechReference);
};

} // namespace xp2::GameCore::Definition

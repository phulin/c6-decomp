#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticActionTargetPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc90
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference);
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionTargetPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc90
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference);
};

} // namespace GameCore::Definition

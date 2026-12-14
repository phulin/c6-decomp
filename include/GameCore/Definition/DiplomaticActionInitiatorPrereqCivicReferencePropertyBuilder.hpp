#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bc20
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc30
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference);
};

} // namespace GameCore::Definition

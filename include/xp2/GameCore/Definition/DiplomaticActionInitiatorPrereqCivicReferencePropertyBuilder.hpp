#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228bc20
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc30
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference);
};

} // namespace xp2::GameCore::Definition

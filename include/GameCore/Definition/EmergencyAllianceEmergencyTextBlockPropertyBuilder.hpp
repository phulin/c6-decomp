#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyAllianceEmergencyTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder">> {
public:
    // XP2 declaration 0x2290050
    static const char * GetPropertySql();
    // XP2 declaration 0x22900b0
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyText * emergencyTextBlock);
};

} // namespace GameCore::Definition

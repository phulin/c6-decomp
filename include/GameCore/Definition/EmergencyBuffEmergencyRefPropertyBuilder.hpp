#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyBuffEmergencyRefPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder">> {
public:
    // XP2 declaration 0x2290bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290c20
    static void AssignProperty(GameCore::Definition::EmergencyBuff * emergencyBuff, const GameCore::Definition::EmergencyAlliance * emergencyRef);
};

} // namespace GameCore::Definition

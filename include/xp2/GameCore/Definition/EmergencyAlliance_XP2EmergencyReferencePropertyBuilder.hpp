#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAlliance_XP2EmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x2290840
    static const char * GetPropertySql();
    // XP2 declaration 0x2290850
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

} // namespace xp2::GameCore::Definition

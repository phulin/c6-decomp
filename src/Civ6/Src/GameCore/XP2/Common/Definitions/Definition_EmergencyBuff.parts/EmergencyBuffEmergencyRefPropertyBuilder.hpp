#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance; }
namespace GameCore::Definition { class EmergencyBuff; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class EmergencyBuffEmergencyRefPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyBuffEmergencyRefPropertyBuilder> {
public:
    // XP2 declaration 0x2290bf0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290c20
    static void AssignProperty(GameCore::Definition::EmergencyBuff * emergencyBuff, const GameCore::Definition::EmergencyAlliance * emergencyRef);
};

} // namespace GameCore::Definition

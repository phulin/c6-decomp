#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance; }
namespace GameCore::Definition { class EmergencyText; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class EmergencyAllianceEmergencyTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAllianceEmergencyTextBlockPropertyBuilder> {
public:
    // XP2 declaration 0x2290050
    static const char * GetPropertySql();
    // XP2 declaration 0x22900b0
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyText * emergencyTextBlock);
};

} // namespace GameCore::Definition

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance; }
namespace GameCore::Definition { class EmergencyAlliance_XP2; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class EmergencyAlliance_XP2EmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::EmergencyAlliance_XP2EmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2290840
    static const char * GetPropertySql();
    // XP2 declaration 0x2290850
    static void AssignProperty(GameCore::Definition::EmergencyAlliance_XP2 * emergencyAlliance_XP2, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

} // namespace GameCore::Definition

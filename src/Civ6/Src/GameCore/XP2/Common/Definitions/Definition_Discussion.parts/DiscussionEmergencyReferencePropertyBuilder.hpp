#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

namespace GameCore::Definition {

class DiscussionEmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228d150
    static const char * GetPropertySql();
    // XP2 declaration 0x228d1b0
    static void AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

} // namespace GameCore::Definition

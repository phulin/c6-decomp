#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Discussion; }
namespace GameCore::Definition { class EmergencyAlliance; }

#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class DiscussionEmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228d150
    static const char * GetPropertySql();
    // XP2 declaration 0x228d1b0
    static void AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

} // namespace GameCore::Definition

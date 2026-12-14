#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class DiscussionEmergencyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::DiscussionEmergencyReferencePropertyBuilder">> {
public:
    // XP2 declaration 0x228d150
    static const char * GetPropertySql();
    // XP2 declaration 0x228d1b0
    static void AssignProperty(GameCore::Definition::Discussion * discussion, const GameCore::Definition::EmergencyAlliance * emergencyReference);
};

} // namespace xp2::GameCore::Definition

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAllianceGoalTextBlockPropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyAllianceGoalTextBlockPropertyBuilder">> {
public:
    // XP2 declaration 0x22900e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2290140
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyGoalText * goalTextBlock);
};

} // namespace xp2::GameCore::Definition

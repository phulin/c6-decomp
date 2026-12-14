#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/ScalerPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyAllianceGoalTextBlockPropertyBuilder : public ScalerPropertyBuilder<EmergencyAllianceGoalTextBlockPropertyBuilder> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, const GameCore::Definition::EmergencyGoalText * goalTextBlock);
};

} // namespace GameCore::Definition

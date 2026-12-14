#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace GameCore::Definition {

class EmergencyAllianceRewardsPropertyBuilder : public CollectionPropertyBuilder<EmergencyAllianceRewardsPropertyBuilder, EmergencyRewardReferenceCollection> {
public:
    static const char * GetPropertySql();
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
};

} // namespace GameCore::Definition

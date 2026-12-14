#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/CollectionPropertyBuilder.hpp"

namespace xp2::GameCore::Definition {

class EmergencyAllianceRewardsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<xp2::Type<"GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward>">> {
public:
    // XP2 declaration 0x2290170
    static const char * GetPropertySql();
    // XP2 declaration 0x2290200
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
};

} // namespace xp2::GameCore::Definition

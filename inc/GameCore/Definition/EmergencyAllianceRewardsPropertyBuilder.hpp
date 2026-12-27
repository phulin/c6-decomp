#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class EmergencyAlliance; }
namespace GameCore::Definition { class EmergencyReward; }

#include "GameCore/Definition/CollectionPropertyBuilder.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/EmergencyRewardReferenceCollection.hpp"

namespace GameCore::Definition {

class EmergencyAllianceRewardsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::EmergencyAllianceRewardsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::EmergencyReward> > {
public:
    // XP2 declaration 0x2290170
    static const char * GetPropertySql();
    // XP2 declaration 0x2290200
    static void AssignProperty(GameCore::Definition::EmergencyAlliance * emergencyAlliance, GameCore::Definition::EmergencyRewardReferenceCollection && rewards);
};

} // namespace GameCore::Definition

#pragma once
#include "GameCore/Definition/EmergencyAllianceRewardsPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
namespace GameCore::Definition {
inline const char * EmergencyAllianceRewardsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyRewards as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EmergencyAllianceRewardsPropertyBuilder::AssignProperty(EmergencyAlliance * emergencyAlliance, EmergencyRewardReferenceCollection && rewards) {
    emergencyAlliance->SetRewards(std::move(rewards));
}
}

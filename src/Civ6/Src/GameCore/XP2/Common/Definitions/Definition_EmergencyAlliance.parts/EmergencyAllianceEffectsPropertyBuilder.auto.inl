#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceEffectsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
namespace GameCore::Definition {
inline const char * EmergencyAllianceEffectsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyBuffs as T1 "
           "inner join EmergencyAlliances as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EmergencyAllianceEffectsPropertyBuilder::AssignProperty(EmergencyAlliance * emergencyAlliance, EmergencyBuffReferenceCollection && effects) {
    emergencyAlliance->SetEffects(std::move(effects));
}
}

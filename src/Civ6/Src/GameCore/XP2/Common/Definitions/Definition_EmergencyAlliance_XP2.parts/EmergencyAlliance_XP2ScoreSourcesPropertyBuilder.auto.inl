#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.parts/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
namespace GameCore::Definition {
inline const char * EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyScoreSources as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::AssignProperty(EmergencyAlliance_XP2 * emergencyAlliance_XP2, EmergencyScoreSourceReferenceCollection && scoreSources) {
    emergencyAlliance_XP2->SetScoreSources(std::move(scoreSources));
}
}

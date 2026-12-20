#include <utility>
#include "GameCore/Definition/EmergencyAlliance_XP2ScoreSourcesPropertyBuilder.hpp"
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Definition/EmergencyScoreSource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2290870
const char * EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from EmergencyScoreSources as T1 "
           "inner join Emergencies_XP2 as T2 on T2.EmergencyType = T1.EmergencyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2290900
void EmergencyAlliance_XP2ScoreSourcesPropertyBuilder::AssignProperty(EmergencyAlliance_XP2 * emergencyAlliance_XP2, EmergencyScoreSourceReferenceCollection && scoreSources) {
    emergencyAlliance_XP2->SetScoreSources(std::move(scoreSources));
}

} // namespace GameCore::Definition

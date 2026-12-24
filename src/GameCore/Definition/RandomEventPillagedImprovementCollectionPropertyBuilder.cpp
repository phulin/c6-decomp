#include <utility>
#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_PillagedImprovement.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229cf20
const char * RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_PillagedImprovements as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229cfb0
void RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    randomEvent->SetPillagedImprovementCollection(std::move(pillagedImprovementCollection));
}

} // namespace GameCore::Definition

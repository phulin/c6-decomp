#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/random_event.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229cf20
const char* RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_PillagedImprovements as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229cfb0
void RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(
    RandomEvent* row, RandomEvent_PillagedImprovementReferenceCollection&& value) {
    row->SetPillagedImprovementCollection(std::move(value));
}

} // namespace GameCore::Definition

#include "GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/random_event.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229cb70
const char* RandomEventFrequencyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Frequencies as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229cc00
void RandomEventFrequencyCollectionPropertyBuilder::AssignProperty(
    RandomEvent* row, RandomEvent_FrequencyReferenceCollection&& value) {
    row->SetFrequencyCollection(std::move(value));
}

} // namespace GameCore::Definition

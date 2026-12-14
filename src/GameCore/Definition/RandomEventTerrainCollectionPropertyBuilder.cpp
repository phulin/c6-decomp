#include "GameCore/Definition/RandomEventTerrainCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/random_event.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229d2a0
const char* RandomEventTerrainCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Terrains as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229d330
void RandomEventTerrainCollectionPropertyBuilder::AssignProperty(
    RandomEvent* row, RandomEvent_TerrainReferenceCollection&& value) {
    row->SetTerrainCollection(std::move(value));
}

} // namespace GameCore::Definition

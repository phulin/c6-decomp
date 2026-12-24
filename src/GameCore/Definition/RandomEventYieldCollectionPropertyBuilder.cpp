#include <utility>
#include "GameCore/Definition/RandomEventYieldCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Yield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229d620
const char * RandomEventYieldCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Yields as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229d6b0
void RandomEventYieldCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_YieldReferenceCollection && yieldCollection) {
    randomEvent->SetYieldCollection(std::move(yieldCollection));
}

} // namespace GameCore::Definition

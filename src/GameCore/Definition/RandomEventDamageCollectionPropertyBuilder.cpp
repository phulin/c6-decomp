#include <utility>
#include "GameCore/Definition/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229c7c0
const char * RandomEventDamageCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Damages as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229c880
void RandomEventDamageCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_DamageReferenceCollection && damageCollection) {
    randomEvent->SetDamageCollection(std::move(damageCollection));
}

} // namespace GameCore::Definition

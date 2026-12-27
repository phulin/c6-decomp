#include "GameCore/Definition/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/RandomEvent_Damage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229d9a0
const char * RandomEvent_DamageRandomEventReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvents as T1 "
           "inner join RandomEvent_Damages as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229da20
void RandomEvent_DamageRandomEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent_Damage * row, const GameCore::Definition::RandomEvent * value) {
    row->SetRandomEventReference(value);
}

} // namespace GameCore::Definition

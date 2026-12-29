#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_DamageRandomEventReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.h"
namespace GameCore::Definition {
inline const char * RandomEvent_DamageRandomEventReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvents as T1 "
           "inner join RandomEvent_Damages as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void RandomEvent_DamageRandomEventReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent_Damage * row, const GameCore::Definition::RandomEvent * value) {
    row->SetRandomEventReference(value);
}
}

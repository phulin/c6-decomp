#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventDamageCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
namespace GameCore::Definition {
inline const char * RandomEventDamageCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Damages as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomEventDamageCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_DamageReferenceCollection && damageCollection) {
    randomEvent->SetDamageCollection(std::move(damageCollection));
}
}

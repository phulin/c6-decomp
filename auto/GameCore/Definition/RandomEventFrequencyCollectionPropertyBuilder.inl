#pragma once
#include "GameCore/Definition/RandomEventFrequencyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
namespace GameCore::Definition {
inline const char * RandomEventFrequencyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_Frequencies as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomEventFrequencyCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    randomEvent->SetFrequencyCollection(std::move(frequencyCollection));
}
}

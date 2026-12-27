#pragma once
#include "GameCore/Definition/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
namespace GameCore::Definition {
inline const char * RandomEventPillagedImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomEvent_PillagedImprovements as T1 "
           "inner join RandomEvents as T2 on T2.RandomEventType = T1.RandomEventType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void RandomEventPillagedImprovementCollectionPropertyBuilder::AssignProperty(RandomEvent * randomEvent, RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    randomEvent->SetPillagedImprovementCollection(std::move(pillagedImprovementCollection));
}
}

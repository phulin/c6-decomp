#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventPillagedImprovementCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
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

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
namespace GameCore::Definition {
inline const char * BeliefClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BeliefClasses";
}
}
namespace GameCore::Definition {
inline const char * BeliefClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdoptionOrder, BeliefClassType, MaxInReligion, Name FROM BeliefClasses ORDER BY rowid";
}
}

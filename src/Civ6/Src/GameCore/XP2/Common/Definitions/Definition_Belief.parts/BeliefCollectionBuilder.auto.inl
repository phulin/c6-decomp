#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
namespace GameCore::Definition {
inline const char * BeliefCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Beliefs";
}
}
namespace GameCore::Definition {
inline const char * BeliefCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BeliefClassType, BeliefType, Description, Name FROM Beliefs ORDER BY rowid";
}
}

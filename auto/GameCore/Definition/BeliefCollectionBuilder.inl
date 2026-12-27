#pragma once
#include "GameCore/Definition/BeliefCollectionBuilder.hpp"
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

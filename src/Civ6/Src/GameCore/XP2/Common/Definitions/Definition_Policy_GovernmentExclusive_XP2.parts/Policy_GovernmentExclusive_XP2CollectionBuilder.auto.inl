#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy_GovernmentExclusive_XP2.h"
namespace GameCore::Definition {
inline const char * Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Policy_GovernmentExclusives_XP2";
}
}
namespace GameCore::Definition {
inline const char * Policy_GovernmentExclusive_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernmentType, PolicyType FROM Policy_GovernmentExclusives_XP2 ORDER BY rowid";
}
}

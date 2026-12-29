#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_FavoredReligion.h"
namespace GameCore::Definition {
inline const char * FavoredReligionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from FavoredReligions";
}
}
namespace GameCore::Definition {
inline const char * FavoredReligionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, LeaderType, ReligionType FROM FavoredReligions ORDER BY rowid";
}
}

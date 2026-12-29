#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra_XP2.h"
namespace GameCore::Definition {
inline const char * StartEra_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartEras_XP2";
}
}
namespace GameCore::Definition {
inline const char * StartEra_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DiploVP, EraType FROM StartEras_XP2 ORDER BY rowid";
}
}

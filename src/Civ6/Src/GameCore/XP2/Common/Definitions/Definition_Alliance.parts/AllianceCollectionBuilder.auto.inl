#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
namespace GameCore::Definition {
inline const char * AllianceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Alliances";
}
}
namespace GameCore::Definition {
inline const char * AllianceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllianceType, Description, Name FROM Alliances ORDER BY rowid";
}
}

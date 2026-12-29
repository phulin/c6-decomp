#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
namespace GameCore::Definition {
inline const char * VisibilityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Visibilities";
}
}
namespace GameCore::Definition {
inline const char * VisibilityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Name, RevealAgendas, VisibilityType FROM Visibilities ORDER BY rowid";
}
}

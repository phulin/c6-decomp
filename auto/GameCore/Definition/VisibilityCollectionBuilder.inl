#pragma once
#include "GameCore/Definition/VisibilityCollectionBuilder.hpp"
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

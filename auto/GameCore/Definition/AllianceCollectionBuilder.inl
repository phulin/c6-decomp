#pragma once
#include "GameCore/Definition/AllianceCollectionBuilder.hpp"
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

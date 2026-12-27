#pragma once
#include "GameCore/Definition/CivilizationCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CivilizationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Civilizations";
}
}
namespace GameCore::Definition {
inline const char * CivilizationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Adjective, CivilizationType, Description, Ethnicity, Name, RandomCityNameDepth, "
           "StartingCivilizationLevelType FROM Civilizations ORDER BY rowid";
}
}

#pragma once
#include "GameCore/Definition/CivilizationCitizenNameCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * CivilizationCitizenNameCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivilizationCitizenNames";
}
}
namespace GameCore::Definition {
inline const char * CivilizationCitizenNameCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CitizenName, CivilizationType, Female, Modern FROM CivilizationCitizenNames ORDER BY "
           "rowid";
}
}

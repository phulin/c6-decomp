#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationCitizenName.h"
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

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
namespace GameCore::Definition {
inline const char * GreatWorkCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks";
}
}
namespace GameCore::Definition {
inline const char * GreatWorkCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Audio, EraType, GreatPersonIndividualType, GreatWorkObjectType, GreatWorkType, Image, "
           "Name, Quote, Tourism FROM GreatWorks ORDER BY rowid";
}
}

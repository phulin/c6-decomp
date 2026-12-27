#pragma once
#include "GameCore/Definition/GreatWork_ImprovementTypeCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorks_ImprovementType";
}
}
namespace GameCore::Definition {
inline const char * GreatWork_ImprovementTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, ImprovementType, ResourceType FROM GreatWorks_ImprovementType ORDER BY "
           "rowid";
}
}

#pragma once
#include "GameCore/Definition/UnitAbilityCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * UnitAbilityCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitAbilities";
}
}
namespace GameCore::Definition {
inline const char * UnitAbilityCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Inactive, Name, Permanent, ShowFloatTextWhenEarned, UnitAbilityType FROM "
           "UnitAbilities ORDER BY rowid";
}
}

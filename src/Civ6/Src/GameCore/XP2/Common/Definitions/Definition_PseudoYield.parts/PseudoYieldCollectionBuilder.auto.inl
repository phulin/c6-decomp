#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
namespace GameCore::Definition {
inline const char * PseudoYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PseudoYields";
}
}
namespace GameCore::Definition {
inline const char * PseudoYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultValue, PseudoYieldType FROM PseudoYields ORDER BY rowid";
}
}

#pragma once
#include "GameCore/Definition/PseudoYieldCollectionBuilder.hpp"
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

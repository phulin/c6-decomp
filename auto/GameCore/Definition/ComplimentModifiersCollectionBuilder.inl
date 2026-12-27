#pragma once
#include "GameCore/Definition/ComplimentModifiersCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * ComplimentModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ComplimentModifiers";
}
}
namespace GameCore::Definition {
inline const char * ComplimentModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM ComplimentModifiers ORDER BY rowid";
}
}

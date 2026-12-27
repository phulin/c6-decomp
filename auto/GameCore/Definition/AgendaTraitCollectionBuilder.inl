#pragma once
#include "GameCore/Definition/AgendaTraitCollectionBuilder.hpp"
namespace GameCore::Definition {
inline const char * AgendaTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTraits";
}
}
namespace GameCore::Definition {
inline const char * AgendaTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, TraitType FROM AgendaTraits ORDER BY rowid";
}
}

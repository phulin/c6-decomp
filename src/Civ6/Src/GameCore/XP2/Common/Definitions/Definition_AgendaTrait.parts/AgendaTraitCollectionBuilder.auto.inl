#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTrait.h"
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

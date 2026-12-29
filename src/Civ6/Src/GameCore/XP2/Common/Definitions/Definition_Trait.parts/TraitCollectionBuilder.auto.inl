#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
namespace GameCore::Definition {
inline const char * TraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Traits";
}
}
namespace GameCore::Definition {
inline const char * TraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, InternalOnly, Name, TraitType FROM Traits ORDER BY rowid";
}
}

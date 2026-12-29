#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LeaderTrait.h"
namespace GameCore::Definition {
inline const char * LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LeaderTraits";
}
}
namespace GameCore::Definition {
inline const char * LeaderTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, TraitType FROM LeaderTraits ORDER BY rowid";
}
}

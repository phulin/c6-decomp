#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
namespace GameCore::Definition {
inline const char * LeaderTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join LeaderTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Leaders as T3 on T3.LeaderType = T2.LeaderType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void LeaderTraitCollectionPropertyBuilder::AssignProperty(Leader * leader, TraitReferenceCollection && traitCollection) {
    leader->SetTraitCollection(std::move(traitCollection));
}
}

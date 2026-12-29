#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
namespace GameCore::Definition {
inline const char * CivilizationTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join CivilizationTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Civilizations as T3 on T3.CivilizationType = T2.CivilizationType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationTraitCollectionPropertyBuilder::AssignProperty(Civilization * civilization, TraitReferenceCollection && traitCollection) {
    civilization->SetTraitCollection(std::move(traitCollection));
}
}

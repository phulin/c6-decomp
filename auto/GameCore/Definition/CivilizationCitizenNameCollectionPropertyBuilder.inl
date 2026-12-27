#pragma once
#include "GameCore/Definition/CivilizationCitizenNameCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
namespace GameCore::Definition {
inline const char * CivilizationCitizenNameCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CivilizationCitizenNames as T1 "
           "inner join Civilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivilizationCitizenNameCollectionPropertyBuilder::AssignProperty(Civilization * civilization, CivilizationCitizenNameReferenceCollection && citizenNameCollection) {
    civilization->SetCitizenNameCollection(std::move(citizenNameCollection));
}
}

#pragma once
#include "GameCore/Definition/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
namespace GameCore::Definition {
inline const char * CivicMandatoryObsoleteCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.MandatoryObsoleteCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CivicMandatoryObsoleteCivicCollectionPropertyBuilder::AssignProperty(Civic * civic, UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    civic->SetMandatoryObsoleteCivicCollection(std::move(mandatoryObsoleteCivicCollection));
}
}

#pragma once
#include "GameCore/Definition/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
namespace GameCore::Definition {
inline const char * TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.MandatoryObsoleteTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    technology->SetMandatoryObsoleteTechCollection(std::move(mandatoryObsoleteTechCollection));
}
}

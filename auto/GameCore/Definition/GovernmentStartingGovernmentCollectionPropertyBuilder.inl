#pragma once
#include "GameCore/Definition/GovernmentStartingGovernmentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
namespace GameCore::Definition {
inline const char * GovernmentStartingGovernmentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingGovernments as T1 "
           "inner join Governments as T2 on T2.GovernmentType = T1.Government "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernmentStartingGovernmentCollectionPropertyBuilder::AssignProperty(Government * government, StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    government->SetStartingGovernmentCollection(std::move(startingGovernmentCollection));
}
}

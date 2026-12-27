#pragma once
#include "GameCore/Definition/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
namespace GameCore::Definition {
inline const char * CommemorationTypeCommemorationCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from CommemorationModifiers as T1 "
           "inner join CommemorationTypes as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CommemorationTypeCommemorationCollectionPropertyBuilder::AssignProperty(CommemorationType * commemorationType, CommemorationModifiersReferenceCollection && commemorationCollection) {
    commemorationType->SetCommemorationCollection(std::move(commemorationCollection));
}
}

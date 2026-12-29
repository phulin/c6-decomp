#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeCommemorationCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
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

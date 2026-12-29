#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
namespace GameCore::Definition {
inline const char * CommemorationTypeComplimentCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from ComplimentModifiers as T1 "
           "inner join CommemorationTypes as T2 on T2.CommemorationType = T1.CommemorationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void CommemorationTypeComplimentCollectionPropertyBuilder::AssignProperty(CommemorationType * commemorationType, ComplimentModifiersReferenceCollection && complimentCollection) {
    commemorationType->SetComplimentCollection(std::move(complimentCollection));
}
}

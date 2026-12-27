#pragma once
#include "GameCore/Definition/CommemorationTypeComplimentCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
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

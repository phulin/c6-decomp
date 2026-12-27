#pragma once
#include "GameCore/Definition/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/GoodyHut.hpp"
namespace GameCore::Definition {
inline const char * GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GoodyHutSubTypes as T1 "
           "inner join GoodyHuts as T2 on T2.GoodyHutType = T1.GoodyHut "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::AssignProperty(GoodyHut * goodyHut, GoodyHutSubTypeReferenceCollection && subTypeGoodyHutCollection) {
    goodyHut->SetSubTypeGoodyHutCollection(std::move(subTypeGoodyHutCollection));
}
}

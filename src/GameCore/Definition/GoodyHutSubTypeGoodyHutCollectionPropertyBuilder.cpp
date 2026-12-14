#include "GameCore/Definition/GoodyHutSubTypeGoodyHutCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/goody_hut.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2294620
const char* GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GoodyHutSubTypes as T1 "
           "inner join GoodyHuts as T2 on T2.GoodyHutType = T1.GoodyHut "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x22946b0
void GoodyHutSubTypeGoodyHutCollectionPropertyBuilder::AssignProperty(
    GoodyHut* row, GoodyHutSubTypeReferenceCollection&& value) {
    row->SetSubTypeGoodyHutCollection(std::move(value));
}

} // namespace GameCore::Definition

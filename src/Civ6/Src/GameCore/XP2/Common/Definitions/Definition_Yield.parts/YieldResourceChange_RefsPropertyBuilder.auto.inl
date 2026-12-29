#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/YieldResourceChange_RefsPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
namespace GameCore::Definition {
inline const char * YieldResourceChange_RefsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_YieldChanges as T1 "
           "inner join Yields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void YieldResourceChange_RefsPropertyBuilder::AssignProperty(Yield * yield, Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    yield->SetResourceChange_Refs(std::move(resourceChange_Refs));
}
}

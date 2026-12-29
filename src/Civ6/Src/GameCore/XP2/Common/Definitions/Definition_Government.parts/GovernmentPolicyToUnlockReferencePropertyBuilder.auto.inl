#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
namespace GameCore::Definition {
inline const char * GovernmentPolicyToUnlockReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join Governments as T2 on T2.PolicyToUnlock = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GovernmentPolicyToUnlockReferencePropertyBuilder::AssignProperty(GameCore::Definition::Government * row, const GameCore::Definition::Policy * value) {
    row->SetPolicyToUnlockReference(value);
}
}

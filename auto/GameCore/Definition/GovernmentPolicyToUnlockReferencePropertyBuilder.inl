#pragma once
#include "GameCore/Definition/GovernmentPolicyToUnlockReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/Policy.hpp"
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

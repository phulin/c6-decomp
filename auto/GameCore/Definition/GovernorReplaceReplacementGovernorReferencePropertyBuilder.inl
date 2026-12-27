#pragma once
#include "GameCore/Definition/GovernorReplaceReplacementGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GovernorReplace.hpp"
namespace GameCore::Definition {
inline const char * GovernorReplaceReplacementGovernorReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join GovernorReplaces as T2 on T2.UniqueGovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void GovernorReplaceReplacementGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * row, const GameCore::Definition::Governor * value) {
    row->SetReplacementGovernorReference(value);
}
}

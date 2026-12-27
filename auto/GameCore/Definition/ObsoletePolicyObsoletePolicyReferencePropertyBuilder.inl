#pragma once
#include "GameCore/Definition/ObsoletePolicyObsoletePolicyReferencePropertyBuilder.hpp"
#include "GameCore/Definition/ObsoletePolicy.hpp"
#include "GameCore/Definition/Policy.hpp"
namespace GameCore::Definition {
inline const char * ObsoletePolicyObsoletePolicyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join ObsoletePolicies as T2 on T2.ObsoletePolicy = T1.PolicyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void ObsoletePolicyObsoletePolicyReferencePropertyBuilder::AssignProperty(GameCore::Definition::ObsoletePolicy * row, const GameCore::Definition::Policy * value) {
    row->SetObsoletePolicyReference(value);
}
}

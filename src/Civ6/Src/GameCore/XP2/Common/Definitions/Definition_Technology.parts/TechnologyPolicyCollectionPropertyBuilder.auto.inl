#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyPolicyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
namespace GameCore::Definition {
inline const char * TechnologyPolicyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void TechnologyPolicyCollectionPropertyBuilder::AssignProperty(Technology * technology, PolicyReferenceCollection && policyCollection) {
    technology->SetPolicyCollection(std::move(policyCollection));
}
}

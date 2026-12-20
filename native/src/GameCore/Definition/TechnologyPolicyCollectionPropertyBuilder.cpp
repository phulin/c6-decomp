#include <utility>
#include "GameCore/Definition/TechnologyPolicyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322370
const char * TechnologyPolicyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Policies as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322380
void TechnologyPolicyCollectionPropertyBuilder::AssignProperty(Technology * technology, PolicyReferenceCollection && policyCollection) {
    technology->SetPolicyCollection(std::move(policyCollection));
}

} // namespace GameCore::Definition

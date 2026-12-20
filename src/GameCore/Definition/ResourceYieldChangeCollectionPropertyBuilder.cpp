#include "GameCore/Definition/ResourceYieldChangeCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23200f0
const char* ResourceYieldChangeCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_YieldChanges as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2320180
void ResourceYieldChangeCollectionPropertyBuilder::AssignProperty(
    Resource* row, Resource_YieldChangeReferenceCollection&& value) {
    row->SetYieldChangeCollection(std::move(value));
}

} // namespace GameCore::Definition

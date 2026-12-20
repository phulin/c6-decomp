#include "GameCore/Definition/ResourceImprovementCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231fc20
const char* ResourceImprovementCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Improvement_ValidResources as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231fc30
void ResourceImprovementCollectionPropertyBuilder::AssignProperty(
    Resource* row, Improvement_ValidResourceReferenceCollection&& value) {
    row->SetImprovementCollection(std::move(value));
}

} // namespace GameCore::Definition

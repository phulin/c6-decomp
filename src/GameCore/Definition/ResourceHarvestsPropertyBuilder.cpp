#include <utility>
#include "GameCore/Definition/ResourceHarvestsPropertyBuilder.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f870
const char * ResourceHarvestsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Resource_Harvests as T1 "
           "inner join Resources as T2 on T2.ResourceType = T1.ResourceType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x231f900
void ResourceHarvestsPropertyBuilder::AssignProperty(Resource * resource, Resource_HarvestReferenceCollection && harvests) {
    resource->SetHarvests(std::move(harvests));
}

} // namespace GameCore::Definition

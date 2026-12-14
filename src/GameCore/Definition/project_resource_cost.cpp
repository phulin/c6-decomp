#include "GameCore/Definition/project_resource_cost.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206dc0
void Project_ResourceCost::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
}

// Linux XP2 RVA 0x2206de0
void Project_ResourceCost::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2243590
Project_ResourceCost::Project_ResourceCost() = default;

// Linux XP2 RVA 0x227edb0
// Linux XP2 RVA 0x227ede0
Project_ResourceCost::~Project_ResourceCost() = default;

// Linux XP2 RVA 0x231d610
void Project_ResourceCost::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

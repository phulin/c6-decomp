#include "GameCore/Definition/Project_ResourceCost.hpp"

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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229b990
    [[nodiscard]] std::int32_t Project_ResourceCost::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22435f0
    void Project_ResourceCost::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f2770
    void Project_ResourceCost::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2243600
    void Project_ResourceCost::SetStartProductionCost(std::int32_t startProductionCost) { m_StartProductionCost = startProductionCost; }

    // Linux XP2 RVA 0x229b9b0
    void Project_ResourceCost::SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    // Linux XP2 RVA 0x229b9e0
    void Project_ResourceCost::SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    // Linux XP2 RVA 0x285f690
    [[nodiscard]] const Project* Project_ResourceCost::GetProjectReference() const { return m_ProjectReference; }

    // Linux XP2 RVA 0x285f6a0
    [[nodiscard]] const Resource* Project_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

    // Linux XP2 RVA 0x285f6b0
    [[nodiscard]] std::int32_t Project_ResourceCost::GetStartProductionCost() const { return m_StartProductionCost; }

}

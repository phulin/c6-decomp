#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_ResourceCost : public IProperties {
public:
    std::string m_ProjectType{};
    std::string m_ResourceType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x229b990
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22435f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f2770
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2243600
    void SetStartProductionCost(std::int32_t startProductionCost) { m_StartProductionCost = startProductionCost; }
    // Linux XP2 RVA 0x229b9b0
    void SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }
    // Linux XP2 RVA 0x229b9e0
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    const Project* m_ProjectReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x285f690
    [[nodiscard]] const Project* GetProjectReference() const { return m_ProjectReference; }
    // Linux XP2 RVA 0x285f6a0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }

    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x285f6b0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

    void SetProjectType(const char * projectType);
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2243590
    static void Construct();
    // XP2 declaration 0x227edb0
    // XP2 declaration 0x227ede0
    void Destruct();
    // XP2 declaration 0x231d610
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

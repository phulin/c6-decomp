#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Project_ResourceCost : public IProperties {
public:
    const Project* m_ProjectReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x285f690
    [[nodiscard]] const Project* GetProjectReference() const { return m_ProjectReference; }
    // Linux XP2 RVA 0x285f6a0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }

    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x285f6b0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

public:
    // XP2 declaration 0x2206dc0
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2206de0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2243590
    static void Construct();
    // XP2 declaration 0x22435f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2243600
    void SetStartProductionCost(int32_t startProductionCost);
    // XP2 declaration 0x227edb0
    // XP2 declaration 0x227ede0
    void Destruct();
    // XP2 declaration 0x229b990
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229b9b0
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x229b9e0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22f2770
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d610
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

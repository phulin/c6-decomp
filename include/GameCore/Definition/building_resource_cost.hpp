#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_ResourceCost : public IProperties {
public:
    std::string m_BuildingType{};
    std::string m_ResourceType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2287a80
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22275f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b1dd0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2227600
    void SetPerTurnMaintenanceCost(std::int32_t perTurnMaintenanceCost) { m_PerTurnMaintenanceCost = perTurnMaintenanceCost; }
    // Linux XP2 RVA 0x2227610
    void SetStartProductionCost(std::int32_t startProductionCost) { m_StartProductionCost = startProductionCost; }
    // Linux XP2 RVA 0x2287aa0
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }
    // Linux XP2 RVA 0x2287ad0
    void SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    const Building* m_BuildingReference{};
    const Resource* m_ResourceReference{};

    // Linux XP2 RVA 0x2705cd0
    [[nodiscard]] const Building* GetBuildingReference() const { return m_BuildingReference; }
    // Linux XP2 RVA 0x2705ce0
    [[nodiscard]] const Resource* GetResourceReference() const { return m_ResourceReference; }

    std::int32_t m_PerTurnMaintenanceCost{};
    std::int32_t m_StartProductionCost{};

    // Linux XP2 RVA 0x2b74b40
    [[nodiscard]] std::int32_t GetPerTurnMaintenanceCost() const { return m_PerTurnMaintenanceCost; }
    // Linux XP2 RVA 0x2705cf0
    [[nodiscard]] std::int32_t GetStartProductionCost() const { return m_StartProductionCost; }

    void SetBuildingType(const char * buildingType);
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2227590
    static void Construct();
    // XP2 declaration 0x2279630
    // XP2 declaration 0x2279660
    void Destruct();
    // XP2 declaration 0x231b030
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

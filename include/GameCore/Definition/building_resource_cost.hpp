#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Building_ResourceCost : public IProperties {
public:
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

public:
    // XP2 declaration 0x21ee100
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee120
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2227590
    static void Construct();
    // XP2 declaration 0x22275f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227600
    void SetPerTurnMaintenanceCost(int32_t perTurnMaintenanceCost);
    // XP2 declaration 0x2227610
    void SetStartProductionCost(int32_t startProductionCost);
    // XP2 declaration 0x2279630
    // XP2 declaration 0x2279660
    void Destruct();
    // XP2 declaration 0x2287a80
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287aa0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2287ad0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x22b1dd0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b030
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

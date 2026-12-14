#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_ResourceCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ee100
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee120
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2227590
    Building_ResourceCost();
    // XP2 declaration 0x22275f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227600
    void SetPerTurnMaintenanceCost(int32_t perTurnMaintenanceCost);
    // XP2 declaration 0x2227610
    void SetStartProductionCost(int32_t startProductionCost);
    // XP2 declaration 0x2279630
    // XP2 declaration 0x2279660
    virtual ~Building_ResourceCost();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_PerTurnMaintenanceCost;  // 0x18
    int32_t m_StartProductionCost;  // 0x1c
    String::Basic m_BuildingType;  // 0x20
    String::Basic m_ResourceType;  // 0x28
    const GameCore::Definition::Building * m_BuildingReference;  // 0x30
    const GameCore::Definition::Resource * m_ResourceReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

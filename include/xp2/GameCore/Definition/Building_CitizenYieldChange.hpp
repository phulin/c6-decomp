#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_CitizenYieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21edb80
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21edbc0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2226f30
    Building_CitizenYieldChange();
    // XP2 declaration 0x2226f90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2226fa0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x22794f0
    // XP2 declaration 0x2279520
    virtual ~Building_CitizenYieldChange();
    // XP2 declaration 0x2284700
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22875c0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22b14d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b000
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    uint32_t m_YieldTypeHash;  // 0x1c
    int32_t m_YieldChange;  // 0x20
    String::Basic m_BuildingType;  // 0x28
    String::Basic m_YieldType;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

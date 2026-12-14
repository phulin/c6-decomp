#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldPerEra : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21eea60
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21eeaa0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2228330
    Building_YieldPerEra();
    // XP2 declaration 0x2228390
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22283a0
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2279820
    // XP2 declaration 0x2279850
    virtual ~Building_YieldPerEra();
    // XP2 declaration 0x2287130
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b3a20
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b110
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    uint32_t m_YieldTypeHash;  // 0x1c
    int32_t m_YieldChange;  // 0x20
    String::Basic m_BuildingType;  // 0x28
    String::Basic m_YieldType;  // 0x30
};

} // namespace xp2::GameCore::Definition

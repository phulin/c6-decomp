#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Building_YieldChangeBonusWithPower : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ee7a0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x21ee7e0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2227e20
    Building_YieldChangeBonusWithPower();
    // XP2 declaration 0x2227e80
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2227e90
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x2279770
    // XP2 declaration 0x22797a0
    virtual ~Building_YieldChangeBonusWithPower();
    // XP2 declaration 0x2287c50
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2287c70
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22b3420
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_BuildingTypeHash;  // 0x18
    int32_t m_YieldChange;  // 0x1c
    String::Basic m_BuildingType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::Yield * m_YieldReference;  // 0x30
};

} // namespace xp2::GameCore::Definition

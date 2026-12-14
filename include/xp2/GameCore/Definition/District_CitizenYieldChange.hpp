#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_CitizenYieldChange : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f57d0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f57f0
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2230690
    District_CitizenYieldChange();
    // XP2 declaration 0x22306f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230700
    void SetYieldChange(int32_t yieldChange);
    // XP2 declaration 0x227b1e0
    // XP2 declaration 0x227b210
    virtual ~District_CitizenYieldChange();
    // XP2 declaration 0x228e0c0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228fb70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x228fba0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x22c3c50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bab0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_YieldTypeHash;  // 0x18
    int32_t m_YieldChange;  // 0x1c
    String::Basic m_DistrictType;  // 0x20
    String::Basic m_YieldType;  // 0x28
    const GameCore::Definition::District * m_DistrictReference;  // 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

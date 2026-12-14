#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_Adjacency : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5460
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x21f5480
    void SetYieldChangeId(const char * yieldChangeId);
    // XP2 declaration 0x2230220
    District_Adjacency();
    // XP2 declaration 0x2230280
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227b0f0
    // XP2 declaration 0x227b120
    virtual ~District_Adjacency();
    // XP2 declaration 0x228d610
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228faa0
    void SetYieldChangeReference(const GameCore::Definition::Adjacency_YieldChange * yieldChangeReference);
    // XP2 declaration 0x22c3350
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ba60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_DistrictType;  // 0x18
    String::Basic m_YieldChangeId;  // 0x20
    const GameCore::Definition::Adjacency_YieldChange * m_YieldChangeReference;  // 0x28
};

} // namespace xp2::GameCore::Definition

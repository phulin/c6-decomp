#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class District_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f5be0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2230e30
    District_XP2();
    // XP2 declaration 0x2230e70
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2230e80
    void SetAttackRange(int32_t attackRange);
    // XP2 declaration 0x2230e90
    void SetIsCanal(bool canal);
    // XP2 declaration 0x2230ea0
    void SetIsOnePerRiver(bool onePerRiver);
    // XP2 declaration 0x2230eb0
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x2230ec0
    void SetIsPreventsFloods(bool preventsFloods);
    // XP2 declaration 0x227b2d0
    // XP2 declaration 0x227b300
    virtual ~District_XP2();
    // XP2 declaration 0x22c4570
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231bb00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231bb30
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DistrictTypeHash;  // 0x18
    int32_t m_AttackRange;  // 0x1c
    String::Basic m_DistrictType;  // 0x20
    bool m_Canal;  // 0x28
    bool m_OnePerRiver;  // 0x28
    bool m_PreventsDrought;  // 0x28
    bool m_PreventsFloods;  // 0x28
};

} // namespace xp2::GameCore::Definition

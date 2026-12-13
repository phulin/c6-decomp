#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class District_XP2 : public IProperties {
public:
    std::uint32_t m_DistrictTypeHash{};
    std::int32_t m_AttackRange{};

    // Linux XP2 RVA 0x2921af0
    [[nodiscard]] std::int32_t GetAttackRange() const { return m_AttackRange; }
    // Linux XP2 RVA 0x288c610
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x21d6dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DistrictTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::District_XP2
    // XP2 declaration 0x2230e30
    District_XP2();
    // XP2 declaration 0x227b2d0
    // XP2 declaration 0x227b300
    virtual ~District_XP2();  // virtual slot 0
    // No separate body
    District_XP2(const GameCore::Definition::District_XP2 &);
    // No separate body
    District_XP2(GameCore::Definition::District_XP2 &&);
    // No separate body
    GameCore::Definition::District_XP2 & operator=(const GameCore::Definition::District_XP2 &);
    // No separate body
    GameCore::Definition::District_XP2 & operator=(GameCore::Definition::District_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2230e70
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c4570
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231bb30
    const char * GetTypeName() const;
    // XP2 declaration 0x2230e80
    void SetAttackRange(int32 attackRange);
    // XP2 declaration 0x21d5a40  stock definition
    bool IsCanal() const;
    // XP2 declaration 0x2230e90
    void SetIsCanal(bool canal);
    // No separate body
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5be0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x285fe60  stock definition
    bool IsOnePerRiver() const;
    // XP2 declaration 0x2230ea0
    void SetIsOnePerRiver(bool onePerRiver);
    // XP2 declaration 0x288c600  stock definition
    bool IsPreventsDrought() const;
    // XP2 declaration 0x2230eb0
    void SetIsPreventsDrought(bool preventsDrought);
    // XP2 declaration 0x21d5720  stock definition
    bool IsPreventsFloods() const;
    // XP2 declaration 0x2230ec0
    void SetIsPreventsFloods(bool preventsFloods);
    // XP2 declaration 0x231bb00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_DistrictType;  // offset 0x20
    bool m_Canal : 1;  // offset 0x28
    bool m_OnePerRiver : 1;  // offset 0x28
    bool m_PreventsDrought : 1;  // offset 0x28
    bool m_PreventsFloods : 1;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::District_XP2CollectionBuilder
namespace GameCore::Definition {
class District_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f5c20
    static GameCore::Definition::District_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5d30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5d40
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

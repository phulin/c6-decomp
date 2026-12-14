#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class District_XP2 : public IProperties {
public:
    std::string m_DistrictType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2230e70
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c4570
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2230e80
    void SetAttackRange(std::int32_t attackRange) { m_AttackRange = attackRange; }
    // Linux XP2 RVA 0x2230e90
    void SetIsCanal(bool canal) { m_Canal = canal; }
    // Linux XP2 RVA 0x2230ea0
    void SetIsOnePerRiver(bool onePerRiver) { m_OnePerRiver = onePerRiver; }
    // Linux XP2 RVA 0x2230eb0
    void SetIsPreventsDrought(bool preventsDrought) { m_PreventsDrought = preventsDrought; }
    // Linux XP2 RVA 0x2230ec0
    void SetIsPreventsFloods(bool preventsFloods) { m_PreventsFloods = preventsFloods; }

    bool m_PreventsFloods{};
    bool m_Canal{};
    bool m_OnePerRiver{};
    bool m_PreventsDrought{};

    // Linux XP2 RVA 0x21d5a40
    [[nodiscard]] bool IsCanal() const { return m_Canal; }
    // Linux XP2 RVA 0x285fe60
    [[nodiscard]] bool IsOnePerRiver() const { return m_OnePerRiver; }
    // Linux XP2 RVA 0x288c600
    [[nodiscard]] bool IsPreventsDrought() const { return m_PreventsDrought; }
    // Linux XP2 RVA 0x21d5720
    [[nodiscard]] bool IsPreventsFloods() const { return m_PreventsFloods; }

    std::uint32_t m_DistrictTypeHash{};
    std::int32_t m_AttackRange{};

    // Linux XP2 RVA 0x2921af0
    [[nodiscard]] std::int32_t GetAttackRange() const { return m_AttackRange; }
    // Linux XP2 RVA 0x288c610
    [[nodiscard]] std::uint32_t GetDistrictTypeHash() const { return m_DistrictTypeHash; }
    // Linux XP2 RVA 0x21d6dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DistrictTypeHash; }

    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2230e30
    static void Construct();
    // XP2 declaration 0x227b2d0
    // XP2 declaration 0x227b300
    void Destruct();
    // XP2 declaration 0x231bb00
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

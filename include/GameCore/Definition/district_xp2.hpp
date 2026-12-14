#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class District_XP2 : public IProperties {
public:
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

};
}

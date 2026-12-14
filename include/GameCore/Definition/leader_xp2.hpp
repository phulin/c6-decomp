#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Leader_XP2 : public IProperties {
public:
    std::optional<std::string> m_MinorCivBonusType{};

    // Linux XP2 RVA 0x2b35350
    [[nodiscard]] const char* GetMinorCivBonusType() const { return m_MinorCivBonusType ? m_MinorCivBonusType->c_str() : nullptr; }

    std::uint32_t m_LeaderTypeHash{};

    // Linux XP2 RVA 0x22e2fc0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_LeaderTypeHash; }

};
}

#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit_MODE : public IProperties {
public:
    std::uint32_t m_UnitTypeHash{};
    std::int32_t m_ActionCharges{};

    // Linux XP2 RVA 0x21d64a0
    [[nodiscard]] std::int32_t GetActionCharges() const { return m_ActionCharges; }
    // Linux XP2 RVA 0x21d7440
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }

};
}

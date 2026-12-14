#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_DamagedUnit : public IProperties {
public:
    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_UnitTypeHash{};

    // Linux XP2 RVA 0x2a13960
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }
    // Linux XP2 RVA 0x2a13950
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

};
}

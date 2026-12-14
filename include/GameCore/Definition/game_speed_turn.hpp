#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Turn : public IProperties {
public:
    std::int32_t m_MonthIncrement{};
    std::int32_t m_TurnsPerIncrement{};

    // Linux XP2 RVA 0x2965230
    [[nodiscard]] std::int32_t GetMonthIncrement() const { return m_MonthIncrement; }
    // Linux XP2 RVA 0x26679a0
    [[nodiscard]] std::int32_t GetTurnsPerIncrement() const { return m_TurnsPerIncrement; }

};
}

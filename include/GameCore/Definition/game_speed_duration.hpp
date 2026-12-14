#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GameSpeed_Duration : public IProperties {
public:
    std::int32_t m_NumberOfTurnsOnStandard{};
    std::int32_t m_NumberOfTurnsScaled{};

    // Linux XP2 RVA 0x2be5a00
    [[nodiscard]] std::int32_t GetNumberOfTurnsOnStandard() const { return m_NumberOfTurnsOnStandard; }
    // Linux XP2 RVA 0x2be5a10
    [[nodiscard]] std::int32_t GetNumberOfTurnsScaled() const { return m_NumberOfTurnsScaled; }

};
}

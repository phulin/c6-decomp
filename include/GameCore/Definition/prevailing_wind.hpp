#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class PrevailingWind : public IProperties {
public:
    std::string m_DirectionType{};

    // Linux XP2 RVA 0x2974800
    [[nodiscard]] const char* GetDirectionType() const { return m_DirectionType.c_str(); }

    std::int32_t m_MaximumLatitude{};
    std::int32_t m_MinimumLatitude{};
    std::int32_t m_Weight{};

    // Linux XP2 RVA 0x2974820
    [[nodiscard]] std::int32_t GetMaximumLatitude() const { return m_MaximumLatitude; }
    // Linux XP2 RVA 0x2974810
    [[nodiscard]] std::int32_t GetMinimumLatitude() const { return m_MinimumLatitude; }
    // Linux XP2 RVA 0x2974830
    [[nodiscard]] std::int32_t GetWeight() const { return m_Weight; }

};
}

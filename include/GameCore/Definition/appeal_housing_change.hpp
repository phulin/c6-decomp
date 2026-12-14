#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class AppealHousingChange : public IProperties {
public:
    std::int32_t m_AppealChange{};
    std::int32_t m_MinimumValue{};

    // Linux XP2 RVA 0x288c710
    [[nodiscard]] std::int32_t GetAppealChange() const { return m_AppealChange; }
    // Linux XP2 RVA 0x288c700
    [[nodiscard]] std::int32_t GetMinimumValue() const { return m_MinimumValue; }

};
}

#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BoostName : public IProperties {
public:
    std::int32_t m_BoostValue{};

    // Linux XP2 RVA 0x1fccba0
    [[nodiscard]] std::int32_t GetBoostValue() const { return m_BoostValue; }

};
}

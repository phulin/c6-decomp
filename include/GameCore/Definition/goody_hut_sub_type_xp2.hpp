#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class GoodyHutSubType_XP2 : public IProperties {
public:
    bool m_CityState{};
    bool m_StrategicResources{};

    // Linux XP2 RVA 0x2b07c60
    [[nodiscard]] bool IsCityState() const { return m_CityState; }
    // Linux XP2 RVA 0x2b07c70
    [[nodiscard]] bool IsStrategicResources() const { return m_StrategicResources; }

    std::uint32_t m_SubTypeGoodyHutHash{};

    // Linux XP2 RVA 0x22d09a0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_SubTypeGoodyHutHash; }

};
}

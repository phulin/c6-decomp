#pragma once

#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Feature_YieldChange : public IProperties {
public:
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6a40
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x21d6750
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6a50
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

};
}

#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RealismSetting : public IProperties {
public:
    // Linux XP2 RVA 0x29aabc0
    [[nodiscard]] std::uint32_t GetRealismSettingTypeHash() const { return m_RealismSettingTypeHash; }

    bool m_ExtraRange{};

    // Linux XP2 RVA 0x2dd94c0
    [[nodiscard]] bool IsExtraRange() const { return m_ExtraRange; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_RealismSettingTypeHash{};
    std::int32_t m_ClimateChangePoints{};
    std::int32_t m_PercentVolcanoesActive{};

    // Linux XP2 RVA 0x2973da0
    [[nodiscard]] std::int32_t GetClimateChangePoints() const { return m_ClimateChangePoints; }
    // Linux XP2 RVA 0x295df90
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2a13740
    [[nodiscard]] std::int32_t GetPercentVolcanoesActive() const { return m_PercentVolcanoesActive; }
    // Linux XP2 RVA 0x22fb690
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_RealismSettingTypeHash; }

};
}

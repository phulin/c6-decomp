#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Happiness : public IProperties {
public:
    std::optional<float> m_NonFoodYieldModifier{};
    std::optional<float> m_GrowthModifier{};

    // Linux XP2 RVA 0x242d330
    [[nodiscard]] std::optional<float> GetNonFoodYieldModifier() const { return m_NonFoodYieldModifier; }
    // Linux XP2 RVA 0x2be58b0
    [[nodiscard]] std::optional<float> GetGrowthModifier() const { return m_GrowthModifier; }

    std::optional<std::int32_t> m_MaximumAmenityScore{};
    std::optional<std::int32_t> m_MinimumAmenityScore{};
    std::string m_HappinessType{};

    // Linux XP2 RVA 0x284bf80
    [[nodiscard]] std::optional<std::int32_t> GetMaximumAmenityScore() const { return m_MaximumAmenityScore; }
    // Linux XP2 RVA 0x2be5890
    [[nodiscard]] std::optional<std::int32_t> GetMinimumAmenityScore() const { return m_MinimumAmenityScore; }
    // Linux XP2 RVA 0x231c970
    [[nodiscard]] const char* GetTypeName() const { return m_HappinessType.c_str(); }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_HappinessTypeHash{};

    // Linux XP2 RVA 0x2473d90
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22dbf40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_HappinessTypeHash; }

};
}

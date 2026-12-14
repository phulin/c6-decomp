#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class LoyaltyLevel : public IProperties {
public:
    float m_GrowthChange{};
    float m_YieldChange{};
    std::string m_Name{};

    // Linux XP2 RVA 0x288c5b0
    [[nodiscard]] float GetGrowthChange() const { return m_GrowthChange; }
    // Linux XP2 RVA 0x289c240
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x289c230
    [[nodiscard]] float GetYieldChange() const { return m_YieldChange; }

    std::uint32_t m_CollectionIndex{};
    std::int32_t m_LoyaltyMax{};
    std::int32_t m_LoyaltyMin{};

    // Linux XP2 RVA 0x2878f60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2878f40
    [[nodiscard]] std::int32_t GetLoyaltyMax() const { return m_LoyaltyMax; }
    // Linux XP2 RVA 0x2878f50
    [[nodiscard]] std::int32_t GetLoyaltyMin() const { return m_LoyaltyMin; }

};
}

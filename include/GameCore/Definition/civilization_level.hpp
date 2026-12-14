#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class CivilizationLevel : public IProperties {
public:
    bool m_CanAnnexTilesWithCulture{};

    // Linux XP2 RVA 0x2882d40
    [[nodiscard]] bool IsCanAnnexTilesWithCulture() const { return m_CanAnnexTilesWithCulture; }

    bool m_CanAnnexTilesWithReceivedInfluence{};
    bool m_CanAnnexTilesWithGold{};
    bool m_CanEarnGreatPeople{};
    bool m_CanGiveInfluence{};
    bool m_CanReceiveInfluence{};
    bool m_CanFoundCities{};
    bool m_IgnoresUnitStrategicResourceRequirements{};

    // Linux XP2 RVA 0x28897f0
    [[nodiscard]] bool IsCanAnnexTilesWithGold() const { return m_CanAnnexTilesWithGold; }
    // Linux XP2 RVA 0x2883140
    [[nodiscard]] bool IsCanAnnexTilesWithReceivedInfluence() const { return m_CanAnnexTilesWithReceivedInfluence; }
    // Linux XP2 RVA 0x2b144e0
    [[nodiscard]] bool IsCanEarnGreatPeople() const { return m_CanEarnGreatPeople; }
    // Linux XP2 RVA 0x2bab5f0
    [[nodiscard]] bool IsCanFoundCities() const { return m_CanFoundCities; }
    // Linux XP2 RVA 0x2b25850
    [[nodiscard]] bool IsCanGiveInfluence() const { return m_CanGiveInfluence; }
    // Linux XP2 RVA 0x2b259a0
    [[nodiscard]] bool IsCanReceiveInfluence() const { return m_CanReceiveInfluence; }
    // Linux XP2 RVA 0x2bcd3b0
    [[nodiscard]] bool IsIgnoresUnitStrategicResourceRequirements() const { return m_IgnoresUnitStrategicResourceRequirements; }

    std::uint32_t m_CivilizationLevelTypeHash{};
    std::int32_t m_StartingTilesForCity{};

    // Linux XP2 RVA 0x2882d10
    [[nodiscard]] std::int32_t GetStartingTilesForCity() const { return m_StartingTilesForCity; }
    // Linux XP2 RVA 0x1fe8360
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CivilizationLevelTypeHash; }

};
}

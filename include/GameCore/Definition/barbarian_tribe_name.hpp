#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribeName : public IProperties {
public:
    std::optional<std::int32_t> m_NumMilitary{};
    std::optional<std::int32_t> m_NumScouts{};
    std::optional<std::int32_t> m_PercentRangedUnits{};
    std::optional<std::int32_t> m_RaidingBoldness{};
    std::optional<std::int32_t> m_TurnsToWarriorSpawn{};
    std::string m_TribeDisplayName{};
    const BarbarianTribe* m_TribeTypeReference{};

    // Linux XP2 RVA 0x28293f0
    [[nodiscard]] std::optional<std::int32_t> GetNumMilitary() const { return m_NumMilitary; }
    // Linux XP2 RVA 0x28293d0
    [[nodiscard]] std::optional<std::int32_t> GetNumScouts() const { return m_NumScouts; }
    // Linux XP2 RVA 0x2829430
    [[nodiscard]] std::optional<std::int32_t> GetPercentRangedUnits() const { return m_PercentRangedUnits; }
    // Linux XP2 RVA 0x28295e0
    [[nodiscard]] std::optional<std::int32_t> GetRaidingBoldness() const { return m_RaidingBoldness; }
    // Linux XP2 RVA 0x263da70
    [[nodiscard]] const char* GetTribeDisplayName() const { return m_TribeDisplayName.c_str(); }
    // Linux XP2 RVA 0x26b3290
    [[nodiscard]] const BarbarianTribe* GetTribeTypeReference() const { return m_TribeTypeReference; }
    // Linux XP2 RVA 0x2829410
    [[nodiscard]] std::optional<std::int32_t> GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x282a3b0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

};
}

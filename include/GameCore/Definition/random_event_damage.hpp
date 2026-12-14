#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent_Damage : public IProperties {
public:
    std::optional<std::int32_t> m_CoastalLowlandPercentage{};
    std::optional<std::int32_t> m_MaxTurn{};
    std::optional<std::int32_t> m_MinTurn{};
    const RandomEvent* m_RandomEventReference{};

    // Linux XP2 RVA 0x2974a80
    [[nodiscard]] std::optional<std::int32_t> GetCoastalLowlandPercentage() const { return m_CoastalLowlandPercentage; }
    // Linux XP2 RVA 0x2974a50
    [[nodiscard]] std::optional<std::int32_t> GetMaxTurn() const { return m_MaxTurn; }
    // Linux XP2 RVA 0x2974a30
    [[nodiscard]] std::optional<std::int32_t> GetMinTurn() const { return m_MinTurn; }
    // Linux XP2 RVA 0x2a13490
    [[nodiscard]] const RandomEvent* GetRandomEventReference() const { return m_RandomEventReference; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DamageTypeHash{};
    std::uint32_t m_RandomEventTypeHash{};
    std::int32_t m_ExtraRangePercentage{};
    std::int32_t m_FalloutDuration{};
    std::int32_t m_MaxHP{};
    std::int32_t m_MinHP{};
    std::int32_t m_Percentage{};

    // Linux XP2 RVA 0x2974aa0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2a133e0
    [[nodiscard]] std::uint32_t GetDamageTypeHash() const { return m_DamageTypeHash; }
    // Linux XP2 RVA 0x2dd94d0
    [[nodiscard]] std::int32_t GetExtraRangePercentage() const { return m_ExtraRangePercentage; }
    // Linux XP2 RVA 0x2a134a0
    [[nodiscard]] std::int32_t GetFalloutDuration() const { return m_FalloutDuration; }
    // Linux XP2 RVA 0x2a13430
    [[nodiscard]] std::int32_t GetMaxHP() const { return m_MaxHP; }
    // Linux XP2 RVA 0x2a13420
    [[nodiscard]] std::int32_t GetMinHP() const { return m_MinHP; }
    // Linux XP2 RVA 0x2974a70
    [[nodiscard]] std::int32_t GetPercentage() const { return m_Percentage; }
    // Linux XP2 RVA 0x2a13410
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

};
}

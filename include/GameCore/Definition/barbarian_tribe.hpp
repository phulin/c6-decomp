#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class BarbarianTribe : public IProperties {
public:
    std::string m_DefenderTag{};
    std::string m_MeleeTag{};
    std::string m_RangedTag{};
    std::string m_ScoutTag{};
    std::string m_SiegeTag{};
    std::optional<std::string> m_SupportTag{};
    bool m_IsCoastal{};
    const Resource* m_RequiredResourceReference{};
    DefinitionReferenceCollection<BarbarianTribeName> m_TribeNames{};

    // Linux XP2 RVA 0x263d460
    [[nodiscard]] const char* GetDefenderTag() const { return m_DefenderTag.c_str(); }
    // Linux XP2 RVA 0x263d430
    [[nodiscard]] const char* GetMeleeTag() const { return m_MeleeTag.c_str(); }
    // Linux XP2 RVA 0x263d440
    [[nodiscard]] const char* GetRangedTag() const { return m_RangedTag.c_str(); }
    // Linux XP2 RVA 0x2832cc0
    [[nodiscard]] const Resource* GetRequiredResourceReference() const { return m_RequiredResourceReference; }
    // Linux XP2 RVA 0x263d450
    [[nodiscard]] const char* GetScoutTag() const { return m_ScoutTag.c_str(); }
    // Linux XP2 RVA 0x263d470
    [[nodiscard]] const char* GetSiegeTag() const { return m_SiegeTag.c_str(); }
    // Linux XP2 RVA 0x263d480
    [[nodiscard]] const char* GetSupportTag() const { return m_SupportTag ? m_SupportTag->c_str() : nullptr; }
    // Linux XP2 RVA 0x2832fc0
    [[nodiscard]] const DefinitionReferenceCollection<BarbarianTribeName>& GetTribeNames() const { return m_TribeNames; }
    // Linux XP2 RVA 0x263cfa0
    [[nodiscard]] bool IsIsCoastal() const { return m_IsCoastal; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_TribeTypeHash{};
    std::int32_t m_CityAttackBoldness{};
    std::int32_t m_PercentRangedUnits{};
    std::int32_t m_RaidingBoldness{};
    std::int32_t m_ResourceRange{};
    std::int32_t m_TurnsToWarriorSpawn{};

    // Linux XP2 RVA 0x2829580
    [[nodiscard]] std::int32_t GetCityAttackBoldness() const { return m_CityAttackBoldness; }
    // Linux XP2 RVA 0x263cf60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2829450
    [[nodiscard]] std::int32_t GetPercentRangedUnits() const { return m_PercentRangedUnits; }
    // Linux XP2 RVA 0x2829600
    [[nodiscard]] std::int32_t GetRaidingBoldness() const { return m_RaidingBoldness; }
    // Linux XP2 RVA 0x2832cd0
    [[nodiscard]] std::int32_t GetResourceRange() const { return m_ResourceRange; }
    // Linux XP2 RVA 0x28298c0
    [[nodiscard]] std::uint32_t GetTribeTypeHash() const { return m_TribeTypeHash; }
    // Linux XP2 RVA 0x28299c0
    [[nodiscard]] std::int32_t GetTurnsToWarriorSpawn() const { return m_TurnsToWarriorSpawn; }

};
}

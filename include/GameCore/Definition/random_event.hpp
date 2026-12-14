#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class RandomEvent : public IProperties {
public:
    std::string m_Name{};
    std::string m_RandomEventType{};
    std::optional<std::string> m_LongDescription{};
    bool m_HaltsFloodFertility{};
    bool m_HaltsStormFertility{};
    bool m_Global{};
    bool m_AvoidTerritory{};
    bool m_TargetCities{};
    bool m_UnitTriggered{};
    DefinitionReferenceCollection<RandomEvent_Damage> m_DamageCollection{};
    DefinitionReferenceCollection<RandomEvent_Frequency> m_FrequencyCollection{};
    const Feature* m_NaturalWonderReference{};
    DefinitionReferenceCollection<RandomEvent_PillagedImprovement> m_PillagedImprovementCollection{};
    DefinitionReferenceCollection<RandomEvent_Terrain> m_TerrainCollection{};
    DefinitionReferenceCollection<RandomEvent_Yield> m_YieldCollection{};

    // Linux XP2 RVA 0x2974a00
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Damage>& GetDamageCollection() const { return m_DamageCollection; }
    // Linux XP2 RVA 0x29aab70
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Frequency>& GetFrequencyCollection() const { return m_FrequencyCollection; }
    // Linux XP2 RVA 0x2df21d0
    [[nodiscard]] const char* GetLongDescription() const { return m_LongDescription ? m_LongDescription->c_str() : nullptr; }
    // Linux XP2 RVA 0x295d840
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2a134e0
    [[nodiscard]] const Feature* GetNaturalWonderReference() const { return m_NaturalWonderReference; }
    // Linux XP2 RVA 0x2974080
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_PillagedImprovement>& GetPillagedImprovementCollection() const { return m_PillagedImprovementCollection; }
    // Linux XP2 RVA 0x2907850
    [[nodiscard]] const char* GetRandomEventType() const { return m_RandomEventType.c_str(); }
    // Linux XP2 RVA 0x2974960
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Terrain>& GetTerrainCollection() const { return m_TerrainCollection; }
    // Linux XP2 RVA 0x231da10
    [[nodiscard]] const char* GetTypeName() const { return m_RandomEventType.c_str(); }
    // Linux XP2 RVA 0x2974ad0
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Yield>& GetYieldCollection() const { return m_YieldCollection; }
    // Linux XP2 RVA 0x2974e60
    [[nodiscard]] bool IsAvoidTerritory() const { return m_AvoidTerritory; }
    // Linux XP2 RVA 0x2974670
    [[nodiscard]] bool IsGlobal() const { return m_Global; }
    // Linux XP2 RVA 0x29745a0
    [[nodiscard]] bool IsHaltsFloodFertility() const { return m_HaltsFloodFertility; }
    // Linux XP2 RVA 0x29745b0
    [[nodiscard]] bool IsHaltsStormFertility() const { return m_HaltsStormFertility; }
    // Linux XP2 RVA 0x2974e70
    [[nodiscard]] bool IsTargetCities() const { return m_TargetCities; }
    // Linux XP2 RVA 0x2a134f0
    [[nodiscard]] bool IsUnitTriggered() const { return m_UnitTriggered; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_RandomEventTypeHash{};
    std::uint32_t m_EffectOperatorTypeHash{};
    std::int32_t m_ChanceIncreasePerDegree{};
    std::int32_t m_ClimateChangePoints{};
    std::int32_t m_Duration{};
    std::int32_t m_FertilityRemovalChance{};
    std::int32_t m_Hexes{};
    std::int32_t m_IceLoss{};
    std::int32_t m_MinTurnAtRisk{};
    std::int32_t m_MitigatedYieldReduction{};
    std::int32_t m_Movement{};
    std::int32_t m_Severity{};
    std::int32_t m_Spacing{};

    // Linux XP2 RVA 0x29746e0
    [[nodiscard]] std::int32_t GetChanceIncreasePerDegree() const { return m_ChanceIncreasePerDegree; }
    // Linux XP2 RVA 0x2974410
    [[nodiscard]] std::int32_t GetClimateChangePoints() const { return m_ClimateChangePoints; }
    // Linux XP2 RVA 0x2602650
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2973d40
    [[nodiscard]] std::int32_t GetDuration() const { return m_Duration; }
    // Linux XP2 RVA 0x2752700
    [[nodiscard]] std::uint32_t GetEffectOperatorTypeHash() const { return m_EffectOperatorTypeHash; }
    // Linux XP2 RVA 0x29745c0
    [[nodiscard]] std::int32_t GetFertilityRemovalChance() const { return m_FertilityRemovalChance; }
    // Linux XP2 RVA 0x2973fd0
    [[nodiscard]] std::int32_t GetHexes() const { return m_Hexes; }
    // Linux XP2 RVA 0x2974440
    [[nodiscard]] std::int32_t GetIceLoss() const { return m_IceLoss; }
    // Linux XP2 RVA 0x2752710
    [[nodiscard]] std::int32_t GetMinTurnAtRisk() const { return m_MinTurnAtRisk; }
    // Linux XP2 RVA 0x2dea200
    [[nodiscard]] std::int32_t GetMitigatedYieldReduction() const { return m_MitigatedYieldReduction; }
    // Linux XP2 RVA 0x2974790
    [[nodiscard]] std::int32_t GetMovement() const { return m_Movement; }
    // Linux XP2 RVA 0x2974660
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }
    // Linux XP2 RVA 0x2752720
    [[nodiscard]] std::int32_t GetSeverity() const { return m_Severity; }
    // Linux XP2 RVA 0x2974940
    [[nodiscard]] std::int32_t GetSpacing() const { return m_Spacing; }
    // Linux XP2 RVA 0x22f8d60
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_RandomEventTypeHash; }

};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent : public IProperties {
public:
    std::string m_Description{};
    std::optional<std::string> m_EffectOperatorType{};
    std::optional<std::string> m_EffectString{};
    std::optional<std::string> m_IconLarge{};
    std::optional<std::string> m_IconSmall{};
    std::optional<std::string> m_NaturalWonder{};

    std::int32_t m_DatabaseRowId{};

    // Linux XP2 RVA 0x229c7f0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2245290
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f8830
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22452a0
    void SetIsAvoidTerritory(bool avoidTerritory) { m_AvoidTerritory = avoidTerritory; }
    // Linux XP2 RVA 0x22452c0
    void SetChanceIncreasePerDegree(std::int32_t chanceIncreasePerDegree) { m_ChanceIncreasePerDegree = chanceIncreasePerDegree; }
    // Linux XP2 RVA 0x22452d0
    void SetClimateChangePoints(std::int32_t climateChangePoints) { m_ClimateChangePoints = climateChangePoints; }
    // Linux XP2 RVA 0x22452e0
    void SetDuration(std::int32_t duration) { m_Duration = duration; }
    // Linux XP2 RVA 0x22452f0
    void SetFertilityRemovalChance(std::int32_t fertilityRemovalChance) { m_FertilityRemovalChance = fertilityRemovalChance; }
    // Linux XP2 RVA 0x2245300
    void SetIsGlobal(bool global) { m_Global = global; }
    // Linux XP2 RVA 0x2245320
    void SetIsHaltsFloodFertility(bool haltsFloodFertility) { m_HaltsFloodFertility = haltsFloodFertility; }
    // Linux XP2 RVA 0x2245340
    void SetIsHaltsStormFertility(bool haltsStormFertility) { m_HaltsStormFertility = haltsStormFertility; }
    // Linux XP2 RVA 0x2245360
    void SetHexes(std::int32_t hexes) { m_Hexes = hexes; }
    // Linux XP2 RVA 0x2245370
    void SetIceLoss(std::int32_t iceLoss) { m_IceLoss = iceLoss; }
    // Linux XP2 RVA 0x2245380
    void SetMinTurnAtRisk(std::int32_t minTurnAtRisk) { m_MinTurnAtRisk = minTurnAtRisk; }
    // Linux XP2 RVA 0x2245390
    void SetMitigatedYieldReduction(std::int32_t mitigatedYieldReduction) { m_MitigatedYieldReduction = mitigatedYieldReduction; }
    // Linux XP2 RVA 0x22453a0
    void SetMovement(std::int32_t movement) { m_Movement = movement; }
    // Linux XP2 RVA 0x22453b0
    void SetSeverity(std::int32_t severity) { m_Severity = severity; }
    // Linux XP2 RVA 0x22453c0
    void SetSpacing(std::int32_t spacing) { m_Spacing = spacing; }
    // Linux XP2 RVA 0x22453d0
    void SetIsTargetCities(bool targetCities) { m_TargetCities = targetCities; }
    // Linux XP2 RVA 0x22453f0
    void SetIsUnitTriggered(bool unitTriggered) { m_UnitTriggered = unitTriggered; }
    // Linux XP2 RVA 0x229cad0
    void SetDamageCollection(RandomEvent_DamageReferenceCollection&& damageCollection) { m_DamageCollection = std::move(damageCollection); }
    // Linux XP2 RVA 0x229ce50
    void SetFrequencyCollection(RandomEvent_FrequencyReferenceCollection&& frequencyCollection) { m_FrequencyCollection = std::move(frequencyCollection); }
    // Linux XP2 RVA 0x229cf10
    void SetNaturalWonderReference(const Feature* naturalWonderReference) { m_NaturalWonderReference = naturalWonderReference; }
    // Linux XP2 RVA 0x229d200
    void SetPillagedImprovementCollection(RandomEvent_PillagedImprovementReferenceCollection&& pillagedImprovementCollection) { m_PillagedImprovementCollection = std::move(pillagedImprovementCollection); }
    // Linux XP2 RVA 0x229d580
    void SetTerrainCollection(RandomEvent_TerrainReferenceCollection&& terrainCollection) { m_TerrainCollection = std::move(terrainCollection); }
    // Linux XP2 RVA 0x229d900
    void SetYieldCollection(RandomEvent_YieldReferenceCollection&& yieldCollection) { m_YieldCollection = std::move(yieldCollection); }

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

    void SetDescription(const char * description);
    void SetEffectOperatorType(const char * effectOperatorType);
    void SetEffectString(const char * effectString);
    void SetIconLarge(const char * iconLarge);
    void SetIconSmall(const char * iconSmall);
    void SetLongDescription(const char * longDescription);
    void SetName(const char * name);
    void SetNaturalWonder(const char * naturalWonder);
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245100
    static void Construct();
    // XP2 declaration 0x227f3c0
    // XP2 declaration 0x227f480
    void Destruct();
    // XP2 declaration 0x231d9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}

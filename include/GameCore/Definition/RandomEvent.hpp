#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class RandomEvent : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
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
    std::string m_Description{};
    std::string m_Name{};
    std::string m_RandomEventType{};
    std::optional<std::string> m_EffectOperatorType{};
    std::optional<std::string> m_EffectString{};
    std::optional<std::string> m_IconLarge{};
    std::optional<std::string> m_IconSmall{};
    std::optional<std::string> m_LongDescription{};
    std::optional<std::string> m_NaturalWonder{};
    bool m_AvoidTerritory{};
    bool m_Global{};
    bool m_HaltsFloodFertility{};
    bool m_HaltsStormFertility{};
    bool m_TargetCities{};
    bool m_UnitTriggered{};
    DefinitionReferenceCollection<RandomEvent_Damage> m_DamageCollection{};
    DefinitionReferenceCollection<RandomEvent_Frequency> m_FrequencyCollection{};
    const Feature* m_NaturalWonderReference{};
    DefinitionReferenceCollection<RandomEvent_PillagedImprovement> m_PillagedImprovementCollection{};
    DefinitionReferenceCollection<RandomEvent_Terrain> m_TerrainCollection{};
    DefinitionReferenceCollection<RandomEvent_Yield> m_YieldCollection{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAvoidTerritory(bool avoidTerritory);
    void SetChanceIncreasePerDegree(std::int32_t chanceIncreasePerDegree);
    void SetClimateChangePoints(std::int32_t climateChangePoints);
    void SetDuration(std::int32_t duration);
    void SetFertilityRemovalChance(std::int32_t fertilityRemovalChance);
    void SetIsGlobal(bool global);
    void SetIsHaltsFloodFertility(bool haltsFloodFertility);
    void SetIsHaltsStormFertility(bool haltsStormFertility);
    void SetHexes(std::int32_t hexes);
    void SetIceLoss(std::int32_t iceLoss);
    void SetMinTurnAtRisk(std::int32_t minTurnAtRisk);
    void SetMitigatedYieldReduction(std::int32_t mitigatedYieldReduction);
    void SetMovement(std::int32_t movement);
    void SetSeverity(std::int32_t severity);
    void SetSpacing(std::int32_t spacing);
    void SetIsTargetCities(bool targetCities);
    void SetIsUnitTriggered(bool unitTriggered);
    void SetDamageCollection(RandomEvent_DamageReferenceCollection&& damageCollection);
    void SetFrequencyCollection(RandomEvent_FrequencyReferenceCollection&& frequencyCollection);
    void SetNaturalWonderReference(const Feature* naturalWonderReference);
    void SetPillagedImprovementCollection(RandomEvent_PillagedImprovementReferenceCollection&& pillagedImprovementCollection);
    void SetTerrainCollection(RandomEvent_TerrainReferenceCollection&& terrainCollection);
    void SetYieldCollection(RandomEvent_YieldReferenceCollection&& yieldCollection);

    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Damage>& GetDamageCollection() const;
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Frequency>& GetFrequencyCollection() const;
    [[nodiscard]] const char* GetLongDescription() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const Feature* GetNaturalWonderReference() const;
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_PillagedImprovement>& GetPillagedImprovementCollection() const;
    [[nodiscard]] const char* GetRandomEventType() const;
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Terrain>& GetTerrainCollection() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Yield>& GetYieldCollection() const;
    [[nodiscard]] bool IsAvoidTerritory() const;
    [[nodiscard]] bool IsGlobal() const;
    [[nodiscard]] bool IsHaltsFloodFertility() const;
    [[nodiscard]] bool IsHaltsStormFertility() const;
    [[nodiscard]] bool IsTargetCities() const;
    [[nodiscard]] bool IsUnitTriggered() const;

    [[nodiscard]] std::int32_t GetChanceIncreasePerDegree() const;
    [[nodiscard]] std::int32_t GetClimateChangePoints() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetDuration() const;
    [[nodiscard]] std::uint32_t GetEffectOperatorTypeHash() const;
    [[nodiscard]] std::int32_t GetFertilityRemovalChance() const;
    [[nodiscard]] std::int32_t GetHexes() const;
    [[nodiscard]] std::int32_t GetIceLoss() const;
    [[nodiscard]] std::int32_t GetMinTurnAtRisk() const;
    [[nodiscard]] std::int32_t GetMitigatedYieldReduction() const;
    [[nodiscard]] std::int32_t GetMovement() const;
    [[nodiscard]] std::uint32_t GetRandomEventTypeHash() const;
    [[nodiscard]] std::int32_t GetSeverity() const;
    [[nodiscard]] std::int32_t GetSpacing() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetEffectOperatorType(const char * effectOperatorType);
    void SetEffectString(const char * effectString);
    void SetIconLarge(const char * iconLarge);
    void SetIconSmall(const char * iconSmall);
    void SetLongDescription(const char * longDescription);
    void SetName(const char * name);
    void SetNaturalWonder(const char * naturalWonder);
    void SetRandomEventType(const char * randomEventType);
    RandomEvent();
    ~RandomEvent() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}

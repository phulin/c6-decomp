#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208520
void RandomEvent::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2208540
void RandomEvent::SetEffectOperatorType(const char* effectOperatorType) {
    if (effectOperatorType) m_EffectOperatorType = effectOperatorType;
    else m_EffectOperatorType.reset();
    m_EffectOperatorTypeHash = effectOperatorType ? GameCore::Utilities::MakeHash(effectOperatorType) : 0;
}

// Linux XP2 RVA 0x22085c0
void RandomEvent::SetEffectString(const char* effectString) {
    if (effectString) m_EffectString = effectString;
    else m_EffectString.reset();
}

// Linux XP2 RVA 0x2208620
void RandomEvent::SetIconLarge(const char* iconLarge) {
    if (iconLarge) m_IconLarge = iconLarge;
    else m_IconLarge.reset();
}

// Linux XP2 RVA 0x2208690
void RandomEvent::SetIconSmall(const char* iconSmall) {
    if (iconSmall) m_IconSmall = iconSmall;
    else m_IconSmall.reset();
}

// Linux XP2 RVA 0x2208700
void RandomEvent::SetLongDescription(const char* longDescription) {
    if (longDescription) m_LongDescription = longDescription;
    else m_LongDescription.reset();
}

// Linux XP2 RVA 0x2208770
void RandomEvent::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2208790
void RandomEvent::SetNaturalWonder(const char* naturalWonder) {
    if (naturalWonder) m_NaturalWonder = naturalWonder;
    else m_NaturalWonder.reset();
}

// Linux XP2 RVA 0x2208800
void RandomEvent::SetRandomEventType(const char* randomEventType) {
    m_RandomEventType = randomEventType ? randomEventType : "";
    m_RandomEventTypeHash = randomEventType ? GameCore::Utilities::MakeHash(randomEventType) : 0;
}

// Linux XP2 RVA 0x2245100
RandomEvent::RandomEvent() = default;

// Linux XP2 RVA 0x227f3c0
// Linux XP2 RVA 0x227f480
RandomEvent::~RandomEvent() = default;

// Linux XP2 RVA 0x231d9e0
void RandomEvent::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229c7f0
    [[nodiscard]] std::int32_t RandomEvent::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2245290
    void RandomEvent::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f8830
    void RandomEvent::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22452a0
    void RandomEvent::SetIsAvoidTerritory(bool avoidTerritory) { m_AvoidTerritory = avoidTerritory; }

    // Linux XP2 RVA 0x22452c0
    void RandomEvent::SetChanceIncreasePerDegree(std::int32_t chanceIncreasePerDegree) { m_ChanceIncreasePerDegree = chanceIncreasePerDegree; }

    // Linux XP2 RVA 0x22452d0
    void RandomEvent::SetClimateChangePoints(std::int32_t climateChangePoints) { m_ClimateChangePoints = climateChangePoints; }

    // Linux XP2 RVA 0x22452e0
    void RandomEvent::SetDuration(std::int32_t duration) { m_Duration = duration; }

    // Linux XP2 RVA 0x22452f0
    void RandomEvent::SetFertilityRemovalChance(std::int32_t fertilityRemovalChance) { m_FertilityRemovalChance = fertilityRemovalChance; }

    // Linux XP2 RVA 0x2245300
    void RandomEvent::SetIsGlobal(bool global) { m_Global = global; }

    // Linux XP2 RVA 0x2245320
    void RandomEvent::SetIsHaltsFloodFertility(bool haltsFloodFertility) { m_HaltsFloodFertility = haltsFloodFertility; }

    // Linux XP2 RVA 0x2245340
    void RandomEvent::SetIsHaltsStormFertility(bool haltsStormFertility) { m_HaltsStormFertility = haltsStormFertility; }

    // Linux XP2 RVA 0x2245360
    void RandomEvent::SetHexes(std::int32_t hexes) { m_Hexes = hexes; }

    // Linux XP2 RVA 0x2245370
    void RandomEvent::SetIceLoss(std::int32_t iceLoss) { m_IceLoss = iceLoss; }

    // Linux XP2 RVA 0x2245380
    void RandomEvent::SetMinTurnAtRisk(std::int32_t minTurnAtRisk) { m_MinTurnAtRisk = minTurnAtRisk; }

    // Linux XP2 RVA 0x2245390
    void RandomEvent::SetMitigatedYieldReduction(std::int32_t mitigatedYieldReduction) { m_MitigatedYieldReduction = mitigatedYieldReduction; }

    // Linux XP2 RVA 0x22453a0
    void RandomEvent::SetMovement(std::int32_t movement) { m_Movement = movement; }

    // Linux XP2 RVA 0x22453b0
    void RandomEvent::SetSeverity(std::int32_t severity) { m_Severity = severity; }

    // Linux XP2 RVA 0x22453c0
    void RandomEvent::SetSpacing(std::int32_t spacing) { m_Spacing = spacing; }

    // Linux XP2 RVA 0x22453d0
    void RandomEvent::SetIsTargetCities(bool targetCities) { m_TargetCities = targetCities; }

    // Linux XP2 RVA 0x22453f0
    void RandomEvent::SetIsUnitTriggered(bool unitTriggered) { m_UnitTriggered = unitTriggered; }

    // Linux XP2 RVA 0x229cad0
    void RandomEvent::SetDamageCollection(RandomEvent_DamageReferenceCollection&& damageCollection) { m_DamageCollection = std::move(damageCollection); }

    // Linux XP2 RVA 0x229ce50
    void RandomEvent::SetFrequencyCollection(RandomEvent_FrequencyReferenceCollection&& frequencyCollection) { m_FrequencyCollection = std::move(frequencyCollection); }

    // Linux XP2 RVA 0x229cf10
    void RandomEvent::SetNaturalWonderReference(const Feature* naturalWonderReference) { m_NaturalWonderReference = naturalWonderReference; }

    // Linux XP2 RVA 0x229d200
    void RandomEvent::SetPillagedImprovementCollection(RandomEvent_PillagedImprovementReferenceCollection&& pillagedImprovementCollection) { m_PillagedImprovementCollection = std::move(pillagedImprovementCollection); }

    // Linux XP2 RVA 0x229d580
    void RandomEvent::SetTerrainCollection(RandomEvent_TerrainReferenceCollection&& terrainCollection) { m_TerrainCollection = std::move(terrainCollection); }

    // Linux XP2 RVA 0x229d900
    void RandomEvent::SetYieldCollection(RandomEvent_YieldReferenceCollection&& yieldCollection) { m_YieldCollection = std::move(yieldCollection); }

    // Linux XP2 RVA 0x2974a00
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Damage>& RandomEvent::GetDamageCollection() const { return m_DamageCollection; }

    // Linux XP2 RVA 0x29aab70
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Frequency>& RandomEvent::GetFrequencyCollection() const { return m_FrequencyCollection; }

    // Linux XP2 RVA 0x2df21d0
    [[nodiscard]] const char* RandomEvent::GetLongDescription() const { return m_LongDescription ? m_LongDescription->c_str() : nullptr; }

    // Linux XP2 RVA 0x295d840
    [[nodiscard]] const char* RandomEvent::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2a134e0
    [[nodiscard]] const Feature* RandomEvent::GetNaturalWonderReference() const { return m_NaturalWonderReference; }

    // Linux XP2 RVA 0x2974080
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_PillagedImprovement>& RandomEvent::GetPillagedImprovementCollection() const { return m_PillagedImprovementCollection; }

    // Linux XP2 RVA 0x2907850
    [[nodiscard]] const char* RandomEvent::GetRandomEventType() const { return m_RandomEventType.c_str(); }

    // Linux XP2 RVA 0x2974960
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Terrain>& RandomEvent::GetTerrainCollection() const { return m_TerrainCollection; }

    // Linux XP2 RVA 0x231da10
    [[nodiscard]] const char* RandomEvent::GetTypeName() const { return m_RandomEventType.c_str(); }

    // Linux XP2 RVA 0x2974ad0
    [[nodiscard]] const DefinitionReferenceCollection<RandomEvent_Yield>& RandomEvent::GetYieldCollection() const { return m_YieldCollection; }

    // Linux XP2 RVA 0x2974e60
    [[nodiscard]] bool RandomEvent::IsAvoidTerritory() const { return m_AvoidTerritory; }

    // Linux XP2 RVA 0x2974670
    [[nodiscard]] bool RandomEvent::IsGlobal() const { return m_Global; }

    // Linux XP2 RVA 0x29745a0
    [[nodiscard]] bool RandomEvent::IsHaltsFloodFertility() const { return m_HaltsFloodFertility; }

    // Linux XP2 RVA 0x29745b0
    [[nodiscard]] bool RandomEvent::IsHaltsStormFertility() const { return m_HaltsStormFertility; }

    // Linux XP2 RVA 0x2974e70
    [[nodiscard]] bool RandomEvent::IsTargetCities() const { return m_TargetCities; }

    // Linux XP2 RVA 0x2a134f0
    [[nodiscard]] bool RandomEvent::IsUnitTriggered() const { return m_UnitTriggered; }

    // Linux XP2 RVA 0x29746e0
    [[nodiscard]] std::int32_t RandomEvent::GetChanceIncreasePerDegree() const { return m_ChanceIncreasePerDegree; }

    // Linux XP2 RVA 0x2974410
    [[nodiscard]] std::int32_t RandomEvent::GetClimateChangePoints() const { return m_ClimateChangePoints; }

    // Linux XP2 RVA 0x2602650
    [[nodiscard]] std::uint32_t RandomEvent::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2973d40
    [[nodiscard]] std::int32_t RandomEvent::GetDuration() const { return m_Duration; }

    // Linux XP2 RVA 0x2752700
    [[nodiscard]] std::uint32_t RandomEvent::GetEffectOperatorTypeHash() const { return m_EffectOperatorTypeHash; }

    // Linux XP2 RVA 0x29745c0
    [[nodiscard]] std::int32_t RandomEvent::GetFertilityRemovalChance() const { return m_FertilityRemovalChance; }

    // Linux XP2 RVA 0x2973fd0
    [[nodiscard]] std::int32_t RandomEvent::GetHexes() const { return m_Hexes; }

    // Linux XP2 RVA 0x2974440
    [[nodiscard]] std::int32_t RandomEvent::GetIceLoss() const { return m_IceLoss; }

    // Linux XP2 RVA 0x2752710
    [[nodiscard]] std::int32_t RandomEvent::GetMinTurnAtRisk() const { return m_MinTurnAtRisk; }

    // Linux XP2 RVA 0x2dea200
    [[nodiscard]] std::int32_t RandomEvent::GetMitigatedYieldReduction() const { return m_MitigatedYieldReduction; }

    // Linux XP2 RVA 0x2974790
    [[nodiscard]] std::int32_t RandomEvent::GetMovement() const { return m_Movement; }

    // Linux XP2 RVA 0x2974660
    [[nodiscard]] std::uint32_t RandomEvent::GetRandomEventTypeHash() const { return m_RandomEventTypeHash; }

    // Linux XP2 RVA 0x2752720
    [[nodiscard]] std::int32_t RandomEvent::GetSeverity() const { return m_Severity; }

    // Linux XP2 RVA 0x2974940
    [[nodiscard]] std::int32_t RandomEvent::GetSpacing() const { return m_Spacing; }

    // Linux XP2 RVA 0x22f8d60
    [[nodiscard]] std::uint32_t RandomEvent::GetTypeHash() const { return m_RandomEventTypeHash; }

}

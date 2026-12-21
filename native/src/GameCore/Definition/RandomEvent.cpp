#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/RandomEvent.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2245290
void GameCore::Definition::RandomEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22452a0
void GameCore::Definition::RandomEvent::SetIsAvoidTerritory(bool avoidTerritory) {
    this->m_AvoidTerritory = avoidTerritory;
}

// Linux XP2 RVA 0x22452c0
void GameCore::Definition::RandomEvent::SetChanceIncreasePerDegree(int32 chanceIncreasePerDegree) {
    this->m_ChanceIncreasePerDegree = chanceIncreasePerDegree;
}

// Linux XP2 RVA 0x22452d0
void GameCore::Definition::RandomEvent::SetClimateChangePoints(int32 climateChangePoints) {
    this->m_ClimateChangePoints = climateChangePoints;
}

// Linux XP2 RVA 0x22452e0
void GameCore::Definition::RandomEvent::SetDuration(int32 duration) {
    this->m_Duration = duration;
}

// Linux XP2 RVA 0x22452f0
void GameCore::Definition::RandomEvent::SetFertilityRemovalChance(int32 fertilityRemovalChance) {
    this->m_FertilityRemovalChance = fertilityRemovalChance;
}

// Linux XP2 RVA 0x2245300
void GameCore::Definition::RandomEvent::SetIsGlobal(bool global) {
    this->m_Global = global;
}

// Linux XP2 RVA 0x2245320
void GameCore::Definition::RandomEvent::SetIsHaltsFloodFertility(bool haltsFloodFertility) {
    this->m_HaltsFloodFertility = haltsFloodFertility;
}

// Linux XP2 RVA 0x2245340
void GameCore::Definition::RandomEvent::SetIsHaltsStormFertility(bool haltsStormFertility) {
    this->m_HaltsStormFertility = haltsStormFertility;
}

// Linux XP2 RVA 0x2245360
void GameCore::Definition::RandomEvent::SetHexes(int32 hexes) {
    this->m_Hexes = hexes;
}

// Linux XP2 RVA 0x2245370
void GameCore::Definition::RandomEvent::SetIceLoss(int32 iceLoss) {
    this->m_IceLoss = iceLoss;
}

// Linux XP2 RVA 0x2245380
void GameCore::Definition::RandomEvent::SetMinTurnAtRisk(int32 minTurnAtRisk) {
    this->m_MinTurnAtRisk = minTurnAtRisk;
}

// Linux XP2 RVA 0x2245390
void GameCore::Definition::RandomEvent::SetMitigatedYieldReduction(int32 mitigatedYieldReduction) {
    this->m_MitigatedYieldReduction = mitigatedYieldReduction;
}

// Linux XP2 RVA 0x22453a0
void GameCore::Definition::RandomEvent::SetMovement(int32 movement) {
    this->m_Movement = movement;
}

// Linux XP2 RVA 0x22453b0
void GameCore::Definition::RandomEvent::SetSeverity(int32 severity) {
    this->m_Severity = severity;
}

// Linux XP2 RVA 0x22453c0
void GameCore::Definition::RandomEvent::SetSpacing(int32 spacing) {
    this->m_Spacing = spacing;
}

// Linux XP2 RVA 0x22453d0
void GameCore::Definition::RandomEvent::SetIsTargetCities(bool targetCities) {
    this->m_TargetCities = targetCities;
}

// Linux XP2 RVA 0x22453f0
void GameCore::Definition::RandomEvent::SetIsUnitTriggered(bool unitTriggered) {
    this->m_UnitTriggered = unitTriggered;
}

// Linux XP2 RVA 0x229c7f0
int32 GameCore::Definition::RandomEvent::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f8830
void GameCore::Definition::RandomEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f8d60
uint32 GameCore::Definition::RandomEvent::GetTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2602650
uint32 GameCore::Definition::RandomEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2752700
uint32 GameCore::Definition::RandomEvent::GetEffectOperatorTypeHash() const {
    return m_EffectOperatorTypeHash;
}

// Linux XP2 RVA 0x2752710
int32 GameCore::Definition::RandomEvent::GetMinTurnAtRisk() const {
    return m_MinTurnAtRisk;
}

// Linux XP2 RVA 0x2752720
int32 GameCore::Definition::RandomEvent::GetSeverity() const {
    return m_Severity;
}

// Linux XP2 RVA 0x2973d40
int32 GameCore::Definition::RandomEvent::GetDuration() const {
    return m_Duration;
}

// Linux XP2 RVA 0x2973fd0
int32 GameCore::Definition::RandomEvent::GetHexes() const {
    return m_Hexes;
}

// Linux XP2 RVA 0x2974410
int32 GameCore::Definition::RandomEvent::GetClimateChangePoints() const {
    return m_ClimateChangePoints;
}

// Linux XP2 RVA 0x2974440
int32 GameCore::Definition::RandomEvent::GetIceLoss() const {
    return m_IceLoss;
}

// Linux XP2 RVA 0x29745a0
bool GameCore::Definition::RandomEvent::IsHaltsFloodFertility() const {
    return m_HaltsFloodFertility;
}

// Linux XP2 RVA 0x29745b0
bool GameCore::Definition::RandomEvent::IsHaltsStormFertility() const {
    return m_HaltsStormFertility;
}

// Linux XP2 RVA 0x29745c0
int32 GameCore::Definition::RandomEvent::GetFertilityRemovalChance() const {
    return m_FertilityRemovalChance;
}

// Linux XP2 RVA 0x2974660
uint32 GameCore::Definition::RandomEvent::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x2974670
bool GameCore::Definition::RandomEvent::IsGlobal() const {
    return m_Global;
}

// Linux XP2 RVA 0x29746e0
int32 GameCore::Definition::RandomEvent::GetChanceIncreasePerDegree() const {
    return m_ChanceIncreasePerDegree;
}

// Linux XP2 RVA 0x2974790
int32 GameCore::Definition::RandomEvent::GetMovement() const {
    return m_Movement;
}

// Linux XP2 RVA 0x2974940
int32 GameCore::Definition::RandomEvent::GetSpacing() const {
    return m_Spacing;
}

// Linux XP2 RVA 0x2974e60
bool GameCore::Definition::RandomEvent::IsAvoidTerritory() const {
    return m_AvoidTerritory;
}

// Linux XP2 RVA 0x2974e70
bool GameCore::Definition::RandomEvent::IsTargetCities() const {
    return m_TargetCities;
}

// Linux XP2 RVA 0x2a134f0
bool GameCore::Definition::RandomEvent::IsUnitTriggered() const {
    return m_UnitTriggered;
}

// Linux XP2 RVA 0x2dea200
int32 GameCore::Definition::RandomEvent::GetMitigatedYieldReduction() const {
    return m_MitigatedYieldReduction;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208520
void RandomEvent::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2208540
void RandomEvent::SetEffectOperatorType(const char * effectOperatorType) {
    if (effectOperatorType) m_EffectOperatorType = effectOperatorType;
    else m_EffectOperatorType.Clear();
    m_EffectOperatorTypeHash = effectOperatorType ? GameCore::Utilities::MakeHash(effectOperatorType) : 0;
}

// Linux XP2 RVA 0x22085c0
void RandomEvent::SetEffectString(const char * effectString) {
    if (effectString) m_EffectString = effectString;
    else m_EffectString.Clear();
}

// Linux XP2 RVA 0x2208620
void RandomEvent::SetIconLarge(const char * iconLarge) {
    if (iconLarge) m_IconLarge = iconLarge;
    else m_IconLarge.Clear();
}

// Linux XP2 RVA 0x2208690
void RandomEvent::SetIconSmall(const char * iconSmall) {
    if (iconSmall) m_IconSmall = iconSmall;
    else m_IconSmall.Clear();
}

// Linux XP2 RVA 0x2208700
void RandomEvent::SetLongDescription(const char * longDescription) {
    if (longDescription) m_LongDescription = longDescription;
    else m_LongDescription.Clear();
}

// Linux XP2 RVA 0x2208770
void RandomEvent::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x2208790
void RandomEvent::SetNaturalWonder(const char * naturalWonder) {
    if (naturalWonder) m_NaturalWonder = naturalWonder;
    else m_NaturalWonder.Clear();
}

// Linux XP2 RVA 0x2208800
void RandomEvent::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x229cf10
void RandomEvent::SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference) { m_NaturalWonderReference = naturalWonderReference; }

// Linux XP2 RVA 0x231d9e0
void RandomEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231da10
const char * RandomEvent::GetTypeName() const { return m_RandomEventType.c_str(); }

// Linux XP2 RVA 0x2907850
const char * RandomEvent::GetRandomEventType() const { return m_RandomEventType.c_str(); }

// Linux XP2 RVA 0x295d840
const char * RandomEvent::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x2a134e0
const GameCore::Definition::Feature * RandomEvent::GetNaturalWonderReference() const { return m_NaturalWonderReference; }

// Linux XP2 RVA 0x2df21d0
const char * RandomEvent::GetLongDescription() const { return m_LongDescription.IsValid() ? m_LongDescription.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2245100
RandomEvent::RandomEvent() = default;

// Linux XP2 RVA 0x227f3c0
// Linux XP2 RVA 0x227f480
RandomEvent::~RandomEvent() = default;

// Linux XP2 RVA 0x2974a00
const RandomEvent_DamageReferenceCollection & RandomEvent::GetDamageCollection() const {
    return m_DamageCollection;
}

// Linux XP2 RVA 0x229cad0
void RandomEvent::SetDamageCollection(RandomEvent_DamageReferenceCollection && damageCollection) {
    m_DamageCollection = std::move(damageCollection);
}

// Linux XP2 RVA 0x29aab70
const RandomEvent_FrequencyReferenceCollection & RandomEvent::GetFrequencyCollection() const {
    return m_FrequencyCollection;
}

// Linux XP2 RVA 0x229ce50
void RandomEvent::SetFrequencyCollection(RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    m_FrequencyCollection = std::move(frequencyCollection);
}

// Linux XP2 RVA 0x2974080
const RandomEvent_PillagedImprovementReferenceCollection & RandomEvent::GetPillagedImprovementCollection() const {
    return m_PillagedImprovementCollection;
}

// Linux XP2 RVA 0x229d200
void RandomEvent::SetPillagedImprovementCollection(RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    m_PillagedImprovementCollection = std::move(pillagedImprovementCollection);
}

// Linux XP2 RVA 0x2974960
const RandomEvent_TerrainReferenceCollection & RandomEvent::GetTerrainCollection() const {
    return m_TerrainCollection;
}

// Linux XP2 RVA 0x229d580
void RandomEvent::SetTerrainCollection(RandomEvent_TerrainReferenceCollection && terrainCollection) {
    m_TerrainCollection = std::move(terrainCollection);
}

// Linux XP2 RVA 0x2974ad0
const RandomEvent_YieldReferenceCollection & RandomEvent::GetYieldCollection() const {
    return m_YieldCollection;
}

// Linux XP2 RVA 0x229d900
void RandomEvent::SetYieldCollection(RandomEvent_YieldReferenceCollection && yieldCollection) {
    m_YieldCollection = std::move(yieldCollection);
}

} // namespace GameCore::Definition

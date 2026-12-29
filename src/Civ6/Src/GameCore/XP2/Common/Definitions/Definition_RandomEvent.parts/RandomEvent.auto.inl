#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEventIndex.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent::SetIsAvoidTerritory(bool avoidTerritory) {
    this->m_AvoidTerritory = avoidTerritory;
}
inline void GameCore::Definition::RandomEvent::SetChanceIncreasePerDegree(int32 chanceIncreasePerDegree) {
    this->m_ChanceIncreasePerDegree = chanceIncreasePerDegree;
}
inline void GameCore::Definition::RandomEvent::SetClimateChangePoints(int32 climateChangePoints) {
    this->m_ClimateChangePoints = climateChangePoints;
}
inline void GameCore::Definition::RandomEvent::SetDuration(int32 duration) {
    this->m_Duration = duration;
}
inline void GameCore::Definition::RandomEvent::SetFertilityRemovalChance(int32 fertilityRemovalChance) {
    this->m_FertilityRemovalChance = fertilityRemovalChance;
}
inline void GameCore::Definition::RandomEvent::SetIsGlobal(bool global) {
    this->m_Global = global;
}
inline void GameCore::Definition::RandomEvent::SetIsHaltsFloodFertility(bool haltsFloodFertility) {
    this->m_HaltsFloodFertility = haltsFloodFertility;
}
inline void GameCore::Definition::RandomEvent::SetIsHaltsStormFertility(bool haltsStormFertility) {
    this->m_HaltsStormFertility = haltsStormFertility;
}
inline void GameCore::Definition::RandomEvent::SetHexes(int32 hexes) {
    this->m_Hexes = hexes;
}
inline void GameCore::Definition::RandomEvent::SetIceLoss(int32 iceLoss) {
    this->m_IceLoss = iceLoss;
}
inline void GameCore::Definition::RandomEvent::SetMinTurnAtRisk(int32 minTurnAtRisk) {
    this->m_MinTurnAtRisk = minTurnAtRisk;
}
inline void GameCore::Definition::RandomEvent::SetMitigatedYieldReduction(int32 mitigatedYieldReduction) {
    this->m_MitigatedYieldReduction = mitigatedYieldReduction;
}
inline void GameCore::Definition::RandomEvent::SetMovement(int32 movement) {
    this->m_Movement = movement;
}
inline void GameCore::Definition::RandomEvent::SetSeverity(int32 severity) {
    this->m_Severity = severity;
}
inline void GameCore::Definition::RandomEvent::SetSpacing(int32 spacing) {
    this->m_Spacing = spacing;
}
inline void GameCore::Definition::RandomEvent::SetIsTargetCities(bool targetCities) {
    this->m_TargetCities = targetCities;
}
inline void GameCore::Definition::RandomEvent::SetIsUnitTriggered(bool unitTriggered) {
    this->m_UnitTriggered = unitTriggered;
}
inline int32 GameCore::Definition::RandomEvent::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::RandomEvent::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::RandomEvent::GetMinTurnAtRisk() const {
    return m_MinTurnAtRisk;
}
inline int32 GameCore::Definition::RandomEvent::GetIceLoss() const {
    return m_IceLoss;
}
inline bool GameCore::Definition::RandomEvent::IsHaltsFloodFertility() const {
    return m_HaltsFloodFertility;
}
inline bool GameCore::Definition::RandomEvent::IsHaltsStormFertility() const {
    return m_HaltsStormFertility;
}
inline int32 GameCore::Definition::RandomEvent::GetFertilityRemovalChance() const {
    return m_FertilityRemovalChance;
}
inline int32 GameCore::Definition::RandomEvent::GetChanceIncreasePerDegree() const {
    return m_ChanceIncreasePerDegree;
}
inline bool GameCore::Definition::RandomEvent::IsAvoidTerritory() const {
    return m_AvoidTerritory;
}
inline bool GameCore::Definition::RandomEvent::IsTargetCities() const {
    return m_TargetCities;
}
inline int32 GameCore::Definition::RandomEvent::GetMitigatedYieldReduction() const {
    return m_MitigatedYieldReduction;
}
namespace GameCore::Definition {
inline void RandomEvent::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference) { m_NaturalWonderReference = naturalWonderReference; }
}
namespace GameCore::Definition {
inline void RandomEvent::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * RandomEvent::GetTypeName() const { return m_RandomEventType.c_str(); }
}
namespace GameCore::Definition {
inline const char * RandomEvent::GetRandomEventType() const { return m_RandomEventType.c_str(); }
}
namespace GameCore::Definition {
inline const char * RandomEvent::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * RandomEvent::GetLongDescription() const { return m_LongDescription.IsValid() ? m_LongDescription.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline void RandomEvent::SetDamageCollection(RandomEvent_DamageReferenceCollection && damageCollection) {
    m_DamageCollection = std::move(damageCollection);
}
}
namespace GameCore::Definition {
inline const RandomEvent_FrequencyReferenceCollection & RandomEvent::GetFrequencyCollection() const {
    return m_FrequencyCollection;
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetFrequencyCollection(RandomEvent_FrequencyReferenceCollection && frequencyCollection) {
    m_FrequencyCollection = std::move(frequencyCollection);
}
}
namespace GameCore::Definition {
inline const RandomEvent_PillagedImprovementReferenceCollection & RandomEvent::GetPillagedImprovementCollection() const {
    return m_PillagedImprovementCollection;
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetPillagedImprovementCollection(RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection) {
    m_PillagedImprovementCollection = std::move(pillagedImprovementCollection);
}
}
namespace GameCore::Definition {
inline const RandomEvent_TerrainReferenceCollection & RandomEvent::GetTerrainCollection() const {
    return m_TerrainCollection;
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetTerrainCollection(RandomEvent_TerrainReferenceCollection && terrainCollection) {
    m_TerrainCollection = std::move(terrainCollection);
}
}
namespace GameCore::Definition {
inline void RandomEvent::SetYieldCollection(RandomEvent_YieldReferenceCollection && yieldCollection) {
    m_YieldCollection = std::move(yieldCollection);
}
}

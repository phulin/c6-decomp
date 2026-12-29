#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class RandomEvent final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RandomEventTypeHash;
    uint32 m_EffectOperatorTypeHash;
    int32 m_ChanceIncreasePerDegree;
    int32 m_ClimateChangePoints;
    int32 m_Duration;
    int32 m_FertilityRemovalChance;
    int32 m_Hexes;
    int32 m_IceLoss;
    int32 m_MinTurnAtRisk;
    int32 m_MitigatedYieldReduction;
    int32 m_Movement;
    int32 m_Severity;
    int32 m_Spacing;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    ::String::Basic m_RandomEventType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EffectOperatorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EffectString;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_IconLarge;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_IconSmall;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LongDescription;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_NaturalWonder;
    bool m_AvoidTerritory : 1;
    bool m_Global : 1;
    bool m_HaltsFloodFertility : 1;
    bool m_HaltsStormFertility : 1;
    bool m_TargetCities : 1;
    bool m_UnitTriggered : 1;
    GameCore::Definition::RandomEvent_DamageReferenceCollection m_DamageCollection;
    GameCore::Definition::RandomEvent_FrequencyReferenceCollection m_FrequencyCollection;
    const GameCore::Definition::Feature * m_NaturalWonderReference;
    GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection m_PillagedImprovementCollection;
    GameCore::Definition::RandomEvent_TerrainReferenceCollection m_TerrainCollection;
    GameCore::Definition::RandomEvent_YieldReferenceCollection m_YieldCollection;
public:
    // XP2 declaration 0x2245100
    RandomEvent() = default;
    // XP2 declaration 0x227f3c0
    // XP2 declaration 0x227f480
    RandomEvent(const GameCore::Definition::RandomEvent &);
    RandomEvent(GameCore::Definition::RandomEvent &&);
    GameCore::Definition::RandomEvent & operator=(const GameCore::Definition::RandomEvent &);
    GameCore::Definition::RandomEvent & operator=(GameCore::Definition::RandomEvent &&);
    // XP2 declaration 0x229c7f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2245290
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2602650
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f8830
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f8d60
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231da10
    const char * GetTypeName() const;
    // XP2 declaration 0x2974e60
    bool IsAvoidTerritory() const;
    // XP2 declaration 0x22452a0
    void SetIsAvoidTerritory(bool avoidTerritory);
    // XP2 declaration 0x29746e0
    int32 GetChanceIncreasePerDegree() const;
    // XP2 declaration 0x22452c0
    void SetChanceIncreasePerDegree(int32 chanceIncreasePerDegree);
    // XP2 declaration 0x2974410
    int32 GetClimateChangePoints() const;
    // XP2 declaration 0x22452d0
    void SetClimateChangePoints(int32 climateChangePoints);
    const char * GetDescription() const;
    // XP2 declaration 0x2208520
    void SetDescription(const char * description);
    // XP2 declaration 0x2973d40
    int32 GetDuration() const;
    // XP2 declaration 0x22452e0
    void SetDuration(int32 duration);
    const char * GetEffectOperatorType() const;
    // XP2 declaration 0x2752700
    uint32 GetEffectOperatorTypeHash() const;
    // XP2 declaration 0x2208540
    void SetEffectOperatorType(const char * effectOperatorType);
    const char * GetEffectString() const;
    // XP2 declaration 0x22085c0
    void SetEffectString(const char * effectString);
    // XP2 declaration 0x29745c0
    int32 GetFertilityRemovalChance() const;
    // XP2 declaration 0x22452f0
    void SetFertilityRemovalChance(int32 fertilityRemovalChance);
    // XP2 declaration 0x2974670
    bool IsGlobal() const;
    // XP2 declaration 0x2245300
    void SetIsGlobal(bool global);
    // XP2 declaration 0x29745a0
    bool IsHaltsFloodFertility() const;
    // XP2 declaration 0x2245320
    void SetIsHaltsFloodFertility(bool haltsFloodFertility);
    // XP2 declaration 0x29745b0
    bool IsHaltsStormFertility() const;
    // XP2 declaration 0x2245340
    void SetIsHaltsStormFertility(bool haltsStormFertility);
    // XP2 declaration 0x2973fd0
    int32 GetHexes() const;
    // XP2 declaration 0x2245360
    void SetHexes(int32 hexes);
    // XP2 declaration 0x2974440
    int32 GetIceLoss() const;
    // XP2 declaration 0x2245370
    void SetIceLoss(int32 iceLoss);
    const char * GetIconLarge() const;
    // XP2 declaration 0x2208620
    void SetIconLarge(const char * iconLarge);
    const char * GetIconSmall() const;
    // XP2 declaration 0x2208690
    void SetIconSmall(const char * iconSmall);
    // XP2 declaration 0x2df21d0
    const char * GetLongDescription() const;
    // XP2 declaration 0x2208700
    void SetLongDescription(const char * longDescription);
    // XP2 declaration 0x2752710
    int32 GetMinTurnAtRisk() const;
    // XP2 declaration 0x2245380
    void SetMinTurnAtRisk(int32 minTurnAtRisk);
    // XP2 declaration 0x2dea200
    int32 GetMitigatedYieldReduction() const;
    // XP2 declaration 0x2245390
    void SetMitigatedYieldReduction(int32 mitigatedYieldReduction);
    // XP2 declaration 0x2974790
    int32 GetMovement() const;
    // XP2 declaration 0x22453a0
    void SetMovement(int32 movement);
    // XP2 declaration 0x295d840
    const char * GetName() const;
    // XP2 declaration 0x2208770
    void SetName(const char * name);
    const char * GetNaturalWonder() const;
    // XP2 declaration 0x2208790
    void SetNaturalWonder(const char * naturalWonder);
    // XP2 declaration 0x2907850
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2974660
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2208800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2752720
    int32 GetSeverity() const;
    // XP2 declaration 0x22453b0
    void SetSeverity(int32 severity);
    // XP2 declaration 0x2974940
    int32 GetSpacing() const;
    // XP2 declaration 0x22453c0
    void SetSpacing(int32 spacing);
    // XP2 declaration 0x2974e70
    bool IsTargetCities() const;
    // XP2 declaration 0x22453d0
    void SetIsTargetCities(bool targetCities);
    // XP2 declaration 0x2a134f0
    bool IsUnitTriggered() const;
    // XP2 declaration 0x22453f0
    void SetIsUnitTriggered(bool unitTriggered);
    // XP2 declaration 0x2974a00
    const GameCore::Definition::RandomEvent_DamageReferenceCollection & GetDamageCollection() const;
    // XP2 declaration 0x229cad0
    void SetDamageCollection(GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
    // XP2 declaration 0x29aab70
    const GameCore::Definition::RandomEvent_FrequencyReferenceCollection & GetFrequencyCollection() const;
    // XP2 declaration 0x229ce50
    void SetFrequencyCollection(GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
    // XP2 declaration 0x2a134e0
    const GameCore::Definition::Feature * GetNaturalWonderReference() const;
    // XP2 declaration 0x229cf10
    void SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference);
    // XP2 declaration 0x2974080
    const GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection & GetPillagedImprovementCollection() const;
    // XP2 declaration 0x229d200
    void SetPillagedImprovementCollection(GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
    // XP2 declaration 0x2974960
    const GameCore::Definition::RandomEvent_TerrainReferenceCollection & GetTerrainCollection() const;
    // XP2 declaration 0x229d580
    void SetTerrainCollection(GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
    // XP2 declaration 0x2974ad0
    const GameCore::Definition::RandomEvent_YieldReferenceCollection & GetYieldCollection() const;
    // XP2 declaration 0x229d900
    void SetYieldCollection(GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
    // XP2 declaration 0x231d9e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent; }

namespace GameCore::Definition {

class RandomEventCollectionBuilder {
public:
    // XP2 declaration 0x2208840
    static GameCore::Definition::RandomEvent * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208c30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

// Linux XP2 RVA 0x2973fd0
inline int32 GameCore::Definition::RandomEvent::GetHexes() const {
    return m_Hexes;
}

// Linux XP2 RVA 0x2974670
inline bool GameCore::Definition::RandomEvent::IsGlobal() const {
    return m_Global;
}

// Linux XP2 RVA 0x2974940
inline int32 GameCore::Definition::RandomEvent::GetSpacing() const {
    return m_Spacing;
}

// Linux XP2 RVA 0x2752700
inline uint32 GameCore::Definition::RandomEvent::GetEffectOperatorTypeHash() const {
    return m_EffectOperatorTypeHash;
}

// Linux XP2 RVA 0x2a134e0
inline const GameCore::Definition::Feature * GameCore::Definition::RandomEvent::GetNaturalWonderReference() const { return m_NaturalWonderReference; }

// Linux XP2 RVA 0x2a134f0
inline bool GameCore::Definition::RandomEvent::IsUnitTriggered() const {
    return m_UnitTriggered;
}

// Linux XP2 RVA 0x2752720
inline int32 GameCore::Definition::RandomEvent::GetSeverity() const {
    return m_Severity;
}

// Linux XP2 RVA 0x2974a00
inline const GameCore::Definition::RandomEvent_DamageReferenceCollection & GameCore::Definition::RandomEvent::GetDamageCollection() const {
    return m_DamageCollection;
}

// Linux XP2 RVA 0x2973d40
inline int32 GameCore::Definition::RandomEvent::GetDuration() const {
    return m_Duration;
}

// Linux XP2 RVA 0x2974790
inline int32 GameCore::Definition::RandomEvent::GetMovement() const {
    return m_Movement;
}

// Linux XP2 RVA 0x2974ad0
inline const GameCore::Definition::RandomEvent_YieldReferenceCollection & GameCore::Definition::RandomEvent::GetYieldCollection() const {
    return m_YieldCollection;
}

// Linux XP2 RVA 0x2974660
inline uint32 GameCore::Definition::RandomEvent::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}

// Linux XP2 RVA 0x22f8d60
inline uint32 GameCore::Definition::RandomEvent::GetTypeHash() const {
    return m_RandomEventTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2602650
inline uint32 RandomEvent::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2974410
inline int32 RandomEvent::GetClimateChangePoints() const {
    return m_ClimateChangePoints;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2208c40
void ResolveReferences_RandomEventDamageCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & randomEvent, const GameCore::Definition::RandomEvent_DamageCollection & randomEvent_DamageDefinitions);
// XP2 declaration 0x2208c50
void ResolveReferences_RandomEventFrequencyCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & randomEvent, const GameCore::Definition::RandomEvent_FrequencyCollection & randomEvent_FrequencyDefinitions);
// XP2 declaration 0x2208c60
void ResolveReferences_RandomEventNaturalWonderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & randomEvent, const GameCore::Definition::FeatureCollection & featureDefinitions);
// XP2 declaration 0x2208c70
void ResolveReferences_RandomEventPillagedImprovementCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & randomEvent, const GameCore::Definition::RandomEvent_PillagedImprovementCollection & randomEvent_PillagedImprovementDefinitions);
// XP2 declaration 0x2208c80
void ResolveReferences_RandomEventTerrainCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & randomEvent, const GameCore::Definition::RandomEvent_TerrainCollection & randomEvent_TerrainDefinitions);
// XP2 declaration 0x2208c90
void ResolveReferences_RandomEventYieldCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomEventCollection & randomEvent, const GameCore::Definition::RandomEvent_YieldCollection & randomEvent_YieldDefinitions);

} // namespace GameCore::Definition

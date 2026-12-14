#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class RandomEvent : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2208520
    void SetDescription(const char * description);
    // XP2 declaration 0x2208540
    void SetEffectOperatorType(const char * effectOperatorType);
    // XP2 declaration 0x22085c0
    void SetEffectString(const char * effectString);
    // XP2 declaration 0x2208620
    void SetIconLarge(const char * iconLarge);
    // XP2 declaration 0x2208690
    void SetIconSmall(const char * iconSmall);
    // XP2 declaration 0x2208700
    void SetLongDescription(const char * longDescription);
    // XP2 declaration 0x2208770
    void SetName(const char * name);
    // XP2 declaration 0x2208790
    void SetNaturalWonder(const char * naturalWonder);
    // XP2 declaration 0x2208800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2245100
    RandomEvent();
    // XP2 declaration 0x2245290
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x22452a0
    void SetIsAvoidTerritory(bool avoidTerritory);
    // XP2 declaration 0x22452c0
    void SetChanceIncreasePerDegree(int32_t chanceIncreasePerDegree);
    // XP2 declaration 0x22452d0
    void SetClimateChangePoints(int32_t climateChangePoints);
    // XP2 declaration 0x22452e0
    void SetDuration(int32_t duration);
    // XP2 declaration 0x22452f0
    void SetFertilityRemovalChance(int32_t fertilityRemovalChance);
    // XP2 declaration 0x2245300
    void SetIsGlobal(bool global);
    // XP2 declaration 0x2245320
    void SetIsHaltsFloodFertility(bool haltsFloodFertility);
    // XP2 declaration 0x2245340
    void SetIsHaltsStormFertility(bool haltsStormFertility);
    // XP2 declaration 0x2245360
    void SetHexes(int32_t hexes);
    // XP2 declaration 0x2245370
    void SetIceLoss(int32_t iceLoss);
    // XP2 declaration 0x2245380
    void SetMinTurnAtRisk(int32_t minTurnAtRisk);
    // XP2 declaration 0x2245390
    void SetMitigatedYieldReduction(int32_t mitigatedYieldReduction);
    // XP2 declaration 0x22453a0
    void SetMovement(int32_t movement);
    // XP2 declaration 0x22453b0
    void SetSeverity(int32_t severity);
    // XP2 declaration 0x22453c0
    void SetSpacing(int32_t spacing);
    // XP2 declaration 0x22453d0
    void SetIsTargetCities(bool targetCities);
    // XP2 declaration 0x22453f0
    void SetIsUnitTriggered(bool unitTriggered);
    // XP2 declaration 0x227f3c0
    // XP2 declaration 0x227f480
    virtual ~RandomEvent();
    // XP2 declaration 0x229c7f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229cad0
    void SetDamageCollection(GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
    // XP2 declaration 0x229ce50
    void SetFrequencyCollection(GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
    // XP2 declaration 0x229cf10
    void SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference);
    // XP2 declaration 0x229d200
    void SetPillagedImprovementCollection(GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
    // XP2 declaration 0x229d580
    void SetTerrainCollection(GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
    // XP2 declaration 0x229d900
    void SetYieldCollection(GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
    // XP2 declaration 0x22f8830
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RandomEventTypeHash;  // 0x18
    uint32_t m_EffectOperatorTypeHash;  // 0x1c
    int32_t m_ChanceIncreasePerDegree;  // 0x20
    int32_t m_ClimateChangePoints;  // 0x24
    int32_t m_Duration;  // 0x28
    int32_t m_FertilityRemovalChance;  // 0x2c
    int32_t m_Hexes;  // 0x30
    int32_t m_IceLoss;  // 0x34
    int32_t m_MinTurnAtRisk;  // 0x38
    int32_t m_MitigatedYieldReduction;  // 0x3c
    int32_t m_Movement;  // 0x40
    int32_t m_Severity;  // 0x44
    int32_t m_Spacing;  // 0x48
    String::Basic m_Description;  // 0x50
    String::Basic m_Name;  // 0x58
    String::Basic m_RandomEventType;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EffectOperatorType;  // 0x68
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_EffectString;  // 0x78
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_IconLarge;  // 0x88
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_IconSmall;  // 0x98
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_LongDescription;  // 0xa8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_NaturalWonder;  // 0xb8
    bool m_AvoidTerritory;  // 0xc8
    bool m_Global;  // 0xc8
    bool m_HaltsFloodFertility;  // 0xc8
    bool m_HaltsStormFertility;  // 0xc8
    bool m_TargetCities;  // 0xc8
    bool m_UnitTriggered;  // 0xc8
    GameCore::Definition::RandomEvent_DamageReferenceCollection m_DamageCollection;  // 0xd0
    GameCore::Definition::RandomEvent_FrequencyReferenceCollection m_FrequencyCollection;  // 0xe8
    const GameCore::Definition::Feature * m_NaturalWonderReference;  // 0x100
    GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection m_PillagedImprovementCollection;  // 0x108
    GameCore::Definition::RandomEvent_TerrainReferenceCollection m_TerrainCollection;  // 0x120
    GameCore::Definition::RandomEvent_YieldReferenceCollection m_YieldCollection;  // 0x138
};

} // namespace xp2::GameCore::Definition

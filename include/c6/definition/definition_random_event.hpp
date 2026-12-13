#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEvent
namespace GameCore::Definition {
class RandomEvent : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2245100
    RandomEvent();
    // XP2 declaration 0x227f3c0
    // XP2 declaration 0x227f480
    virtual ~RandomEvent();  // virtual slot 0
    // No separate body
    RandomEvent(const GameCore::Definition::RandomEvent &);
    // No separate body
    RandomEvent(GameCore::Definition::RandomEvent &&);
    // No separate body
    GameCore::Definition::RandomEvent & operator=(const GameCore::Definition::RandomEvent &);
    // No separate body
    GameCore::Definition::RandomEvent & operator=(GameCore::Definition::RandomEvent &&);
    // XP2 declaration 0x229c7f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2245290
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2602650  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f8830
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22f8d60  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231da10  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x2974e60  stock definition
    bool IsAvoidTerritory() const;
    // XP2 declaration 0x22452a0
    void SetIsAvoidTerritory(bool avoidTerritory);
    // XP2 declaration 0x29746e0  stock definition
    int32 GetChanceIncreasePerDegree() const;
    // XP2 declaration 0x22452c0
    void SetChanceIncreasePerDegree(int32 chanceIncreasePerDegree);
    // XP2 declaration 0x2974410  stock definition
    int32 GetClimateChangePoints() const;
    // XP2 declaration 0x22452d0
    void SetClimateChangePoints(int32 climateChangePoints);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2208520
    void SetDescription(const char * description);
    // XP2 declaration 0x2973d40  stock definition
    int32 GetDuration() const;
    // XP2 declaration 0x22452e0
    void SetDuration(int32 duration);
    // No separate body
    const char * GetEffectOperatorType() const;
    // XP2 declaration 0x2752700  stock definition
    uint32 GetEffectOperatorTypeHash() const;
    // XP2 declaration 0x2208540
    void SetEffectOperatorType(const char * effectOperatorType);
    // No separate body
    const char * GetEffectString() const;
    // XP2 declaration 0x22085c0
    void SetEffectString(const char * effectString);
    // XP2 declaration 0x29745c0  stock definition
    int32 GetFertilityRemovalChance() const;
    // XP2 declaration 0x22452f0
    void SetFertilityRemovalChance(int32 fertilityRemovalChance);
    // XP2 declaration 0x2974670  stock definition
    bool IsGlobal() const;
    // XP2 declaration 0x2245300
    void SetIsGlobal(bool global);
    // XP2 declaration 0x29745a0  stock definition
    bool IsHaltsFloodFertility() const;
    // XP2 declaration 0x2245320
    void SetIsHaltsFloodFertility(bool haltsFloodFertility);
    // XP2 declaration 0x29745b0  stock definition
    bool IsHaltsStormFertility() const;
    // XP2 declaration 0x2245340
    void SetIsHaltsStormFertility(bool haltsStormFertility);
    // XP2 declaration 0x2973fd0  stock definition
    int32 GetHexes() const;
    // XP2 declaration 0x2245360
    void SetHexes(int32 hexes);
    // XP2 declaration 0x2974440  stock definition
    int32 GetIceLoss() const;
    // XP2 declaration 0x2245370
    void SetIceLoss(int32 iceLoss);
    // No separate body
    const char * GetIconLarge() const;
    // XP2 declaration 0x2208620
    void SetIconLarge(const char * iconLarge);
    // No separate body
    const char * GetIconSmall() const;
    // XP2 declaration 0x2208690
    void SetIconSmall(const char * iconSmall);
    // XP2 declaration 0x2df21d0  stock definition
    const char * GetLongDescription() const;
    // XP2 declaration 0x2208700
    void SetLongDescription(const char * longDescription);
    // XP2 declaration 0x2752710  stock definition
    int32 GetMinTurnAtRisk() const;
    // XP2 declaration 0x2245380
    void SetMinTurnAtRisk(int32 minTurnAtRisk);
    // XP2 declaration 0x2dea200  stock definition
    int32 GetMitigatedYieldReduction() const;
    // XP2 declaration 0x2245390
    void SetMitigatedYieldReduction(int32 mitigatedYieldReduction);
    // XP2 declaration 0x2974790  stock definition
    int32 GetMovement() const;
    // XP2 declaration 0x22453a0
    void SetMovement(int32 movement);
    // XP2 declaration 0x295d840
    const char * GetName() const;
    // XP2 declaration 0x2208770
    void SetName(const char * name);
    // No separate body
    const char * GetNaturalWonder() const;
    // XP2 declaration 0x2208790
    void SetNaturalWonder(const char * naturalWonder);
    // XP2 declaration 0x2907850  stock definition
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2974660  stock definition
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2208800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x2752720  stock definition
    int32 GetSeverity() const;
    // XP2 declaration 0x22453b0
    void SetSeverity(int32 severity);
    // XP2 declaration 0x2974940  stock definition
    int32 GetSpacing() const;
    // XP2 declaration 0x22453c0
    void SetSpacing(int32 spacing);
    // XP2 declaration 0x2974e70  stock definition
    bool IsTargetCities() const;
    // XP2 declaration 0x22453d0
    void SetIsTargetCities(bool targetCities);
    // XP2 declaration 0x2a134f0  stock definition
    bool IsUnitTriggered() const;
    // XP2 declaration 0x22453f0
    void SetIsUnitTriggered(bool unitTriggered);
    // XP2 declaration 0x2974a00  stock definition
    const GameCore::Definition::RandomEvent_DamageReferenceCollection & GetDamageCollection() const;
    // XP2 declaration 0x229cad0
    void SetDamageCollection(GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
    // XP2 declaration 0x29aab70  stock definition
    const GameCore::Definition::RandomEvent_FrequencyReferenceCollection & GetFrequencyCollection() const;
    // XP2 declaration 0x229ce50
    void SetFrequencyCollection(GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
    // XP2 declaration 0x2a134e0  stock definition
    const GameCore::Definition::Feature * GetNaturalWonderReference() const;
    // XP2 declaration 0x229cf10
    void SetNaturalWonderReference(const GameCore::Definition::Feature * naturalWonderReference);
    // XP2 declaration 0x2974080  stock definition
    const GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection & GetPillagedImprovementCollection() const;
    // XP2 declaration 0x229d200
    void SetPillagedImprovementCollection(GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
    // XP2 declaration 0x2974960  stock definition
    const GameCore::Definition::RandomEvent_TerrainReferenceCollection & GetTerrainCollection() const;
    // XP2 declaration 0x229d580
    void SetTerrainCollection(GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
    // XP2 declaration 0x2974ad0  stock definition
    const GameCore::Definition::RandomEvent_YieldReferenceCollection & GetYieldCollection() const;
    // XP2 declaration 0x229d900
    void SetYieldCollection(GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
    // XP2 declaration 0x231d9e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_RandomEventTypeHash;  // offset 0x18
    uint32 m_EffectOperatorTypeHash;  // offset 0x1c
    int32 m_ChanceIncreasePerDegree;  // offset 0x20
    int32 m_ClimateChangePoints;  // offset 0x24
    int32 m_Duration;  // offset 0x28
    int32 m_FertilityRemovalChance;  // offset 0x2c
    int32 m_Hexes;  // offset 0x30
    int32 m_IceLoss;  // offset 0x34
    int32 m_MinTurnAtRisk;  // offset 0x38
    int32 m_MitigatedYieldReduction;  // offset 0x3c
    int32 m_Movement;  // offset 0x40
    int32 m_Severity;  // offset 0x44
    int32 m_Spacing;  // offset 0x48
    String::Basic m_Description;  // offset 0x50
    String::Basic m_Name;  // offset 0x58
    String::Basic m_RandomEventType;  // offset 0x60
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EffectOperatorType;  // offset 0x68
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_EffectString;  // offset 0x78
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_IconLarge;  // offset 0x88
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_IconSmall;  // offset 0x98
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_LongDescription;  // offset 0xa8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_NaturalWonder;  // offset 0xb8
    bool m_AvoidTerritory : 1;  // offset 0xc8
    bool m_Global : 1;  // offset 0xc8
    bool m_HaltsFloodFertility : 1;  // offset 0xc8
    bool m_HaltsStormFertility : 1;  // offset 0xc8
    bool m_TargetCities : 1;  // offset 0xc8
    bool m_UnitTriggered : 1;  // offset 0xc8
    GameCore::Definition::RandomEvent_DamageReferenceCollection m_DamageCollection;  // offset 0xd0
    GameCore::Definition::RandomEvent_FrequencyReferenceCollection m_FrequencyCollection;  // offset 0xe8
    const GameCore::Definition::Feature * m_NaturalWonderReference;  // offset 0x100
    GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection m_PillagedImprovementCollection;  // offset 0x108
    GameCore::Definition::RandomEvent_TerrainReferenceCollection m_TerrainCollection;  // offset 0x120
    GameCore::Definition::RandomEvent_YieldReferenceCollection m_YieldCollection;  // offset 0x138
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventCollectionBuilder
namespace GameCore::Definition {
class RandomEventCollectionBuilder {
public:
    // XP2 declaration 0x2208840
    static GameCore::Definition::RandomEvent * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2208c20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2208c30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventDamageCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomEventDamageCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventDamageCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Damage> > {
public:
    // XP2 declaration 0x229c7c0
    static const char * GetPropertySql();
    // XP2 declaration 0x229c880
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_DamageReferenceCollection && damageCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomEventFrequencyCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventFrequencyCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Frequency> > {
public:
    // XP2 declaration 0x229cb70
    static const char * GetPropertySql();
    // XP2 declaration 0x229cc00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_FrequencyReferenceCollection && frequencyCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder
namespace GameCore::Definition {
class RandomEventNaturalWonderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomEventNaturalWonderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229cef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229cf00
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, const GameCore::Definition::Feature * naturalWonderReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomEventPillagedImprovementCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventPillagedImprovementCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_PillagedImprovement> > {
public:
    // XP2 declaration 0x229cf20
    static const char * GetPropertySql();
    // XP2 declaration 0x229cfb0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_PillagedImprovementReferenceCollection && pillagedImprovementCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomEventTerrainCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventTerrainCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Terrain> > {
public:
    // XP2 declaration 0x229d2a0
    static const char * GetPropertySql();
    // XP2 declaration 0x229d330
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_TerrainReferenceCollection && terrainCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::RandomEventYieldCollectionPropertyBuilder
namespace GameCore::Definition {
class RandomEventYieldCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomEventYieldCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomEvent_Yield> > {
public:
    // XP2 declaration 0x229d620
    static const char * GetPropertySql();
    // XP2 declaration 0x229d6b0
    static void AssignProperty(GameCore::Definition::RandomEvent * randomEvent, GameCore::Definition::RandomEvent_YieldReferenceCollection && yieldCollection);
};
}
#endif // XP2 scaffold

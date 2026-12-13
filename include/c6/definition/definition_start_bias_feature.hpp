#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeature
namespace GameCore::Definition {
class StartBiasFeature : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226e510
    StartBiasFeature();
    // XP2 declaration 0x2280450
    // XP2 declaration 0x2280480
    virtual ~StartBiasFeature();  // virtual slot 0
    // No separate body
    StartBiasFeature(const GameCore::Definition::StartBiasFeature &);
    // No separate body
    StartBiasFeature(GameCore::Definition::StartBiasFeature &&);
    // No separate body
    GameCore::Definition::StartBiasFeature & operator=(const GameCore::Definition::StartBiasFeature &);
    // No separate body
    GameCore::Definition::StartBiasFeature & operator=(GameCore::Definition::StartBiasFeature &&);
    // XP2 declaration 0x228a220
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226e570
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23054a0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivilizationType() const;
    // No separate body
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217c00
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x2217c40
    void SetFeatureType(const char * featureType);
    // No separate body
    int32 GetTier() const;
    // XP2 declaration 0x226e580
    void SetTier(int32 tier);
    // No separate body
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2320f90
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // No separate body
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2320fc0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x231e450
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivilizationTypeHash;  // offset 0x18
    int32 m_Tier;  // offset 0x1c
    String::Basic m_CivilizationType;  // offset 0x20
    String::Basic m_FeatureType;  // offset 0x28
    const GameCore::Definition::Civilization * m_CivilizationReference;  // offset 0x30
    const GameCore::Definition::Feature * m_FeatureReference;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasFeatureCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2320f80
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Civilization * civilizationReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeatureCollectionBuilder
namespace GameCore::Definition {
class StartBiasFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2217c60
    static GameCore::Definition::StartBiasFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217d20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217d30
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2320fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2320fb0
    static void AssignProperty(GameCore::Definition::StartBiasFeature * startBiasFeature, const GameCore::Definition::Feature * featureReference);
};
}
#endif // XP2 scaffold

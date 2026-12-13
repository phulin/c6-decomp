#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrain
namespace GameCore::Definition {
class StartBiasTerrain : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226eb70
    StartBiasTerrain();
    // XP2 declaration 0x2280540
    // XP2 declaration 0x2280570
    virtual ~StartBiasTerrain();  // virtual slot 0
    // No separate body
    StartBiasTerrain(const GameCore::Definition::StartBiasTerrain &);
    // No separate body
    StartBiasTerrain(GameCore::Definition::StartBiasTerrain &&);
    // No separate body
    GameCore::Definition::StartBiasTerrain & operator=(const GameCore::Definition::StartBiasTerrain &);
    // No separate body
    GameCore::Definition::StartBiasTerrain & operator=(GameCore::Definition::StartBiasTerrain &&);
    // XP2 declaration 0x228aca0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226ebd0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23062d0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivilizationType() const;
    // No separate body
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217f80
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetTerrainType() const;
    // XP2 declaration 0x2217fc0
    void SetTerrainType(const char * terrainType);
    // No separate body
    int32 GetTier() const;
    // XP2 declaration 0x226ebe0
    void SetTier(int32 tier);
    // No separate body
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2321080
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // No separate body
    const GameCore::Definition::Terrain * GetTerrainReference() const;
    // XP2 declaration 0x23210b0
    void SetTerrainReference(const GameCore::Definition::Terrain * terrainReference);
    // XP2 declaration 0x231e510
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivilizationTypeHash;  // offset 0x18
    int32 m_Tier;  // offset 0x1c
    String::Basic m_CivilizationType;  // offset 0x20
    String::Basic m_TerrainType;  // offset 0x28
    const GameCore::Definition::Civilization * m_CivilizationReference;  // offset 0x30
    const GameCore::Definition::Terrain * m_TerrainReference;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasTerrainCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321060
    static const char * GetPropertySql();
    // XP2 declaration 0x2321070
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Civilization * civilizationReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrainCollectionBuilder
namespace GameCore::Definition {
class StartBiasTerrainCollectionBuilder {
public:
    // XP2 declaration 0x2217fe0
    static GameCore::Definition::StartBiasTerrain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22180a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22180b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasTerrainTerrainReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasTerrainTerrainReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321090
    static const char * GetPropertySql();
    // XP2 declaration 0x23210a0
    static void AssignProperty(GameCore::Definition::StartBiasTerrain * startBiasTerrain, const GameCore::Definition::Terrain * terrainReference);
};
}
#endif // XP2 scaffold

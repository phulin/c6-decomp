#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasRiver
namespace GameCore::Definition {
class StartBiasRiver : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226ea10
    StartBiasRiver();
    // XP2 declaration 0x22804f0
    // XP2 declaration 0x2280520
    virtual ~StartBiasRiver();  // virtual slot 0
    // No separate body
    StartBiasRiver(const GameCore::Definition::StartBiasRiver &);
    // No separate body
    StartBiasRiver(GameCore::Definition::StartBiasRiver &&);
    // No separate body
    GameCore::Definition::StartBiasRiver & operator=(const GameCore::Definition::StartBiasRiver &);
    // No separate body
    GameCore::Definition::StartBiasRiver & operator=(GameCore::Definition::StartBiasRiver &&);
    // XP2 declaration 0x228a920
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226ea50
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2305ac0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2305ff0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e4e0
    const char * GetTypeName() const;
    // No separate body
    const char * GetCivilizationType() const;
    // No separate body
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217e80
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    int32 GetTier() const;
    // XP2 declaration 0x226ea60
    void SetTier(int32 tier);
    // No separate body
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2321050
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // XP2 declaration 0x231e4b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_CivilizationTypeHash;  // offset 0x18
    int32 m_Tier;  // offset 0x1c
    String::Basic m_CivilizationType;  // offset 0x20
    const GameCore::Definition::Civilization * m_CivilizationReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder
namespace GameCore::Definition {
class StartBiasRiverCivilizationReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartBiasRiverCivilizationReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321030
    static const char * GetPropertySql();
    // XP2 declaration 0x2321040
    static void AssignProperty(GameCore::Definition::StartBiasRiver * startBiasRiver, const GameCore::Definition::Civilization * civilizationReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartBiasRiverCollectionBuilder
namespace GameCore::Definition {
class StartBiasRiverCollectionBuilder {
public:
    // XP2 declaration 0x2217ec0
    static GameCore::Definition::StartBiasRiver * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217f60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217f70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

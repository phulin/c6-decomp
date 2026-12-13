#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCivilization
namespace GameCore::Definition {
class NamedRiverCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2240800
    NamedRiverCivilization();
    // XP2 declaration 0x227e540
    // XP2 declaration 0x227e570
    virtual ~NamedRiverCivilization();  // virtual slot 0
    // No separate body
    NamedRiverCivilization(const GameCore::Definition::NamedRiverCivilization &);
    // No separate body
    NamedRiverCivilization(GameCore::Definition::NamedRiverCivilization &&);
    // No separate body
    GameCore::Definition::NamedRiverCivilization & operator=(const GameCore::Definition::NamedRiverCivilization &);
    // No separate body
    GameCore::Definition::NamedRiverCivilization & operator=(GameCore::Definition::NamedRiverCivilization &&);
    // XP2 declaration 0x229a3c0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240860
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ec320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dea240  stock definition
    const char * GetCivilizationType() const;
    // XP2 declaration 0x22041c0
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedRiverType() const;
    // XP2 declaration 0x22041e0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2dea250
    const GameCore::Definition::NamedRiver * GetNamedRiverReference() const;
    // XP2 declaration 0x229a430
    void SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference);
    // XP2 declaration 0x231d270
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CivilizationType;  // offset 0x18
    String::Basic m_NamedRiverType;  // offset 0x20
    const GameCore::Definition::NamedRiver * m_NamedRiverReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedRiverCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x2204200
    static GameCore::Definition::NamedRiverCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22042a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22042b0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder
namespace GameCore::Definition {
class NamedRiverCivilizationNamedRiverReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedRiverCivilizationNamedRiverReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a390
    static const char * GetPropertySql();
    // XP2 declaration 0x229a420
    static void AssignProperty(GameCore::Definition::NamedRiverCivilization * namedRiverCivilization, const GameCore::Definition::NamedRiver * namedRiverReference);
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCivilization
namespace GameCore::Definition {
class NamedVolcanoCivilization : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2240e40
    NamedVolcanoCivilization();
    // XP2 declaration 0x227e6a0
    // XP2 declaration 0x227e6d0
    virtual ~NamedVolcanoCivilization();  // virtual slot 0
    // No separate body
    NamedVolcanoCivilization(const GameCore::Definition::NamedVolcanoCivilization &);
    // No separate body
    NamedVolcanoCivilization(GameCore::Definition::NamedVolcanoCivilization &&);
    // No separate body
    GameCore::Definition::NamedVolcanoCivilization & operator=(const GameCore::Definition::NamedVolcanoCivilization &);
    // No separate body
    GameCore::Definition::NamedVolcanoCivilization & operator=(GameCore::Definition::NamedVolcanoCivilization &&);
    // XP2 declaration 0x229a5e0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2240ea0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ed980
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dd9650  stock definition
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2204660
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetNamedVolcanoType() const;
    // XP2 declaration 0x2204680
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2dd9660
    const GameCore::Definition::NamedVolcano * GetNamedVolcanoReference() const;
    // XP2 declaration 0x229a650
    void SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference);
    // XP2 declaration 0x231d310
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CivilizationType;  // offset 0x18
    String::Basic m_NamedVolcanoType;  // offset 0x20
    const GameCore::Definition::NamedVolcano * m_NamedVolcanoReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCivilizationCollectionBuilder
namespace GameCore::Definition {
class NamedVolcanoCivilizationCollectionBuilder {
public:
    // XP2 declaration 0x22046a0
    static GameCore::Definition::NamedVolcanoCivilization * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204740
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204750
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder
namespace GameCore::Definition {
class NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::NamedVolcanoCivilizationNamedVolcanoReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229a5b0
    static const char * GetPropertySql();
    // XP2 declaration 0x229a640
    static void AssignProperty(GameCore::Definition::NamedVolcanoCivilization * namedVolcanoCivilization, const GameCore::Definition::NamedVolcano * namedVolcanoReference);
};
}
#endif // XP2 scaffold

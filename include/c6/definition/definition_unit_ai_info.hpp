#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfo
namespace GameCore::Definition {
class UnitAiInfo : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2275480
    UnitAiInfo();
    // XP2 declaration 0x2281530
    // XP2 declaration 0x2281560
    virtual ~UnitAiInfo();  // virtual slot 0
    // No separate body
    UnitAiInfo(const GameCore::Definition::UnitAiInfo &);
    // No separate body
    UnitAiInfo(GameCore::Definition::UnitAiInfo &&);
    // No separate body
    GameCore::Definition::UnitAiInfo & operator=(const GameCore::Definition::UnitAiInfo &);
    // No separate body
    GameCore::Definition::UnitAiInfo & operator=(GameCore::Definition::UnitAiInfo &&);
    // XP2 declaration 0x2323900
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22754e0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312870
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAiType() const;
    // XP2 declaration 0x216a5e0
    uint32 GetAiTypeHash() const;
    // XP2 declaration 0x221c520
    void SetAiType(const char * aiType);
    // XP2 declaration 0x2702be0
    const char * GetUnitType() const;
    // XP2 declaration 0x221c560
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x21c0ff0
    const GameCore::Definition::UnitAiType * GetUnitAiTypeReference() const;
    // XP2 declaration 0x2324da0
    void SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference);
    // XP2 declaration 0x231eef0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AiTypeHash;  // offset 0x18
    String::Basic m_AiType;  // offset 0x20
    String::Basic m_UnitType;  // offset 0x28
    const GameCore::Definition::UnitAiType * m_UnitAiTypeReference;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoCollectionBuilder
namespace GameCore::Definition {
class UnitAiInfoCollectionBuilder {
public:
    // XP2 declaration 0x221c580
    static GameCore::Definition::UnitAiInfo * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c630
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder
namespace GameCore::Definition {
class UnitAiInfoUnitAiTypeReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitAiInfoUnitAiTypeReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324d20
    static const char * GetPropertySql();
    // XP2 declaration 0x2324d80
    static void AssignProperty(GameCore::Definition::UnitAiInfo * unitAiInfo, const GameCore::Definition::UnitAiType * unitAiTypeReference);
};
}
#endif // XP2 scaffold

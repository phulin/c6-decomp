#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Alliance
namespace GameCore::Definition {
class Alliance : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221860
    Alliance();
    // XP2 declaration 0x2278570
    // XP2 declaration 0x22785b0
    virtual ~Alliance();  // virtual slot 0
    // No separate body
    Alliance(const GameCore::Definition::Alliance &);
    // No separate body
    Alliance(GameCore::Definition::Alliance &&);
    // No separate body
    GameCore::Definition::Alliance & operator=(const GameCore::Definition::Alliance &);
    // No separate body
    GameCore::Definition::Alliance & operator=(GameCore::Definition::Alliance &&);
    // XP2 declaration 0x2112910
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22218f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x208ed30  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22aa2a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2082e90  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231abc0
    const char * GetTypeName() const;
    // XP2 declaration 0x2104270  stock definition
    const char * GetAllianceType() const;
    // XP2 declaration 0x208ebd0
    uint32 GetAllianceTypeHash() const;
    // XP2 declaration 0x21e8dd0
    void SetAllianceType(const char * allianceType);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21e8e50
    void SetDescription(const char * description);
    // XP2 declaration 0x295c0b0
    const char * GetName() const;
    // XP2 declaration 0x21e8e70
    void SetName(const char * name);
    // XP2 declaration 0x206de60
    const GameCore::Definition::DiplomaticActionReferenceCollection & GetActionCollection() const;
    // XP2 declaration 0x2283240
    void SetActionCollection(GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
    // XP2 declaration 0x231ab90
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AllianceTypeHash;  // offset 0x18
    String::Basic m_Description;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AllianceType;  // offset 0x30
    GameCore::Definition::DiplomaticActionReferenceCollection m_ActionCollection;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceActionCollectionPropertyBuilder
namespace GameCore::Definition {
class AllianceActionCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AllianceActionCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticAction> > {
public:
    // XP2 declaration 0x2282fa0
    static const char * GetPropertySql();
    // XP2 declaration 0x2283000
    static void AssignProperty(GameCore::Definition::Alliance * alliance, GameCore::Definition::DiplomaticActionReferenceCollection && actionCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceCollectionBuilder
namespace GameCore::Definition {
class AllianceCollectionBuilder {
public:
    // XP2 declaration 0x21e8e90
    static GameCore::Definition::Alliance * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8f90
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

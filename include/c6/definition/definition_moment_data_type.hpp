#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::MomentDataType
namespace GameCore::Definition {
class MomentDataType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223f320
    MomentDataType();
    // XP2 declaration 0x227e030
    // XP2 declaration 0x227e060
    virtual ~MomentDataType();  // virtual slot 0
    // No separate body
    MomentDataType(const GameCore::Definition::MomentDataType &);
    // No separate body
    MomentDataType(GameCore::Definition::MomentDataType &&);
    // No separate body
    GameCore::Definition::MomentDataType & operator=(const GameCore::Definition::MomentDataType &);
    // No separate body
    GameCore::Definition::MomentDataType & operator=(GameCore::Definition::MomentDataType &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f370
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e6cc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e71f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cfd0
    const char * GetTypeName() const;
    // No separate body
    const char * GetMomentDataType() const;
    // No separate body
    uint32 GetMomentDataTypeHash() const;
    // XP2 declaration 0x2203030
    void SetMomentDataType(const char * momentDataType);
    // No separate body
    GameCore::Optional<int> GetName() const;
    // XP2 declaration 0x223f380
    void SetName(const GameCore::Optional<int> & name);
    // XP2 declaration 0x231cfa0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_MomentDataTypeHash;  // offset 0x18
    GameCore::Optional<int> m_Name;  // offset 0x1c
    String::Basic m_MomentDataType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::MomentDataTypeCollectionBuilder
namespace GameCore::Definition {
class MomentDataTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203070
    static GameCore::Definition::MomentDataType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203160
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203170
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

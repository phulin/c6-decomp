#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AiOperationType
namespace GameCore::Definition {
class AiOperationType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22217b0
    AiOperationType();
    // XP2 declaration 0x22784c0
    // XP2 declaration 0x22784f0
    virtual ~AiOperationType();  // virtual slot 0
    // No separate body
    AiOperationType(const GameCore::Definition::AiOperationType &);
    // No separate body
    AiOperationType(GameCore::Definition::AiOperationType &&);
    // No separate body
    GameCore::Definition::AiOperationType & operator=(const GameCore::Definition::AiOperationType &);
    // No separate body
    GameCore::Definition::AiOperationType & operator=(GameCore::Definition::AiOperationType &&);
    // XP2 declaration 0x21143b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22217f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x21143a0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a9280
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20801f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ab20
    const char * GetTypeName() const;
    // No separate body
    const char * GetOperationType() const;
    // No separate body
    uint32 GetOperationTypeHash() const;
    // XP2 declaration 0x21e8bf0
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x206ddd0
    int32 GetValue() const;
    // XP2 declaration 0x2221800
    void SetValue(int32 value);
    // XP2 declaration 0x231aaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_OperationTypeHash;  // offset 0x18
    int32 m_Value;  // offset 0x1c
    String::Basic m_OperationType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiOperationTypeCollectionBuilder
namespace GameCore::Definition {
class AiOperationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21e8c30
    static GameCore::Definition::AiOperationType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8cd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8ce0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

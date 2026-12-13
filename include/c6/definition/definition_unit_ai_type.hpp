#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiType
namespace GameCore::Definition {
class UnitAiType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22755f0
    UnitAiType();
    // XP2 declaration 0x2281580
    // XP2 declaration 0x22815b0
    virtual ~UnitAiType();  // virtual slot 0
    // No separate body
    UnitAiType(const GameCore::Definition::UnitAiType &);
    // No separate body
    UnitAiType(GameCore::Definition::UnitAiType &&);
    // No separate body
    GameCore::Definition::UnitAiType & operator=(const GameCore::Definition::UnitAiType &);
    // No separate body
    GameCore::Definition::UnitAiType & operator=(GameCore::Definition::UnitAiType &&);
    // XP2 declaration 0x2324d90
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2275650
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x214f220
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312b80
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21a6270
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ef50
    const char * GetTypeName() const;
    // No separate body
    const char * GetAiType() const;
    // XP2 declaration 0x2159a40
    uint32 GetAiTypeHash() const;
    // XP2 declaration 0x221c640
    void SetAiType(const char * aiType);
    // XP2 declaration 0x21c1410
    GameCore::Optional<bool> IsPriority() const;
    // XP2 declaration 0x2275660
    void SetIsPriority(const GameCore::Optional<bool> & priority);
    // No separate body
    GameCore::Optional<int> GetTypeValue() const;
    // XP2 declaration 0x2275670
    void SetTypeValue(const GameCore::Optional<int> & typeValue);
    // XP2 declaration 0x231ef20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_AiTypeHash;  // offset 0x18
    GameCore::Optional<int> m_TypeValue;  // offset 0x1c
    String::Basic m_AiType;  // offset 0x28
    GameCore::Optional<bool> m_Priority;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiTypeCollectionBuilder
namespace GameCore::Definition {
class UnitAiTypeCollectionBuilder {
public:
    // XP2 declaration 0x221c680
    static GameCore::Definition::UnitAiType * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c7e0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

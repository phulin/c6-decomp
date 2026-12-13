#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_Priority
namespace GameCore::Definition {
class Strategy_Priority : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2270660
    Strategy_Priority();
    // XP2 declaration 0x2280960
    // XP2 declaration 0x2280990
    virtual ~Strategy_Priority();  // virtual slot 0
    // No separate body
    Strategy_Priority(const GameCore::Definition::Strategy_Priority &);
    // No separate body
    Strategy_Priority(GameCore::Definition::Strategy_Priority &&);
    // No separate body
    GameCore::Definition::Strategy_Priority & operator=(const GameCore::Definition::Strategy_Priority &);
    // No separate body
    GameCore::Definition::Strategy_Priority & operator=(GameCore::Definition::Strategy_Priority &&);
    // XP2 declaration 0x2321750
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22706c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2308d40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21dd5d0
    const char * GetListType() const;
    // XP2 declaration 0x2219060
    void SetListType(const char * listType);
    // No separate body
    const char * GetStrategyType() const;
    // XP2 declaration 0x2219080
    void SetStrategyType(const char * strategyType);
    // XP2 declaration 0x231e770
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ListType;  // offset 0x18
    String::Basic m_StrategyType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Strategy_PriorityCollectionBuilder
namespace GameCore::Definition {
class Strategy_PriorityCollectionBuilder {
public:
    // XP2 declaration 0x22190a0
    static GameCore::Definition::Strategy_Priority * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2219140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219150
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

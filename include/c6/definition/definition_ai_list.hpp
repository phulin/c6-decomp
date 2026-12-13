#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AiList
namespace GameCore::Definition {
class AiList : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22214d0
    AiList();
    // XP2 declaration 0x2278440
    // XP2 declaration 0x22784a0
    virtual ~AiList();  // virtual slot 0
    // No separate body
    AiList(const GameCore::Definition::AiList &);
    // No separate body
    AiList(GameCore::Definition::AiList &&);
    // No separate body
    GameCore::Definition::AiList & operator=(const GameCore::Definition::AiList &);
    // No separate body
    GameCore::Definition::AiList & operator=(GameCore::Definition::AiList &&);
    // XP2 declaration 0x2282ee0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22215a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8f60
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e8850
    void SetAgendaType(const char * agendaType);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x21e88b0
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x21dd600
    const char * GetListType() const;
    // XP2 declaration 0x21e8910
    void SetListType(const char * listType);
    // No separate body
    const char * GetMaxDifficulty() const;
    // XP2 declaration 0x21e8930
    void SetMaxDifficulty(const char * maxDifficulty);
    // No separate body
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x21e8990
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x21dd610
    const char * GetSystem() const;
    // XP2 declaration 0x21e89f0
    void SetSystem(const char * system);
    // No separate body
    const GameCore::Definition::Difficulty * GetMaxDifficultyReference() const;
    // XP2 declaration 0x2282f60
    void SetMaxDifficultyReference(const GameCore::Definition::Difficulty * maxDifficultyReference);
    // No separate body
    const GameCore::Definition::Difficulty * GetMinDifficultyReference() const;
    // XP2 declaration 0x2282f90
    void SetMinDifficultyReference(const GameCore::Definition::Difficulty * minDifficultyReference);
    // XP2 declaration 0x231aac0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ListType;  // offset 0x18
    String::Basic m_System;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AgendaType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_LeaderType;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MaxDifficulty;  // offset 0x48
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MinDifficulty;  // offset 0x58
    const GameCore::Definition::Difficulty * m_MaxDifficultyReference;  // offset 0x68
    const GameCore::Definition::Difficulty * m_MinDifficultyReference;  // offset 0x70
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiListCollectionBuilder
namespace GameCore::Definition {
class AiListCollectionBuilder {
public:
    // XP2 declaration 0x21e8a10
    static GameCore::Definition::AiList * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8bb0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8bc0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class AiListMaxDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMaxDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282eb0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f40
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * maxDifficultyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder
namespace GameCore::Definition {
class AiListMinDifficultyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AiListMinDifficultyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282f70
    static const char * GetPropertySql();
    // XP2 declaration 0x2282f80
    static void AssignProperty(GameCore::Definition::AiList * aiList, const GameCore::Definition::Difficulty * minDifficultyReference);
};
}
#endif // XP2 scaffold

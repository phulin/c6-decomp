#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLeader
namespace GameCore::Definition {
class CivilizationLeader : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222a4b0
    CivilizationLeader();
    // XP2 declaration 0x227a000
    // XP2 declaration 0x227a040
    virtual ~CivilizationLeader();  // virtual slot 0
    // No separate body
    CivilizationLeader(const GameCore::Definition::CivilizationLeader &);
    // No separate body
    CivilizationLeader(GameCore::Definition::CivilizationLeader &&);
    // No separate body
    GameCore::Definition::CivilizationLeader & operator=(const GameCore::Definition::CivilizationLeader &);
    // No separate body
    GameCore::Definition::CivilizationLeader & operator=(GameCore::Definition::CivilizationLeader &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222a530
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b8000
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCapitalName() const;
    // XP2 declaration 0x21efdd0
    void SetCapitalName(const char * capitalName);
    // No separate body
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21efdf0
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x21efe10
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x231b3c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_CapitalName;  // offset 0x18
    String::Basic m_CivilizationType;  // offset 0x20
    String::Basic m_LeaderType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivilizationLeaderCollectionBuilder
namespace GameCore::Definition {
class CivilizationLeaderCollectionBuilder {
public:
    // XP2 declaration 0x21efe30
    static GameCore::Definition::CivilizationLeader * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21efef0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eff00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

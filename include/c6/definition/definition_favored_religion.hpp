#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::FavoredReligion
namespace GameCore::Definition {
class FavoredReligion : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2233670
    FavoredReligion();
    // XP2 declaration 0x227bc40
    // XP2 declaration 0x227bc80
    virtual ~FavoredReligion();  // virtual slot 0
    // No separate body
    FavoredReligion(const GameCore::Definition::FavoredReligion &);
    // No separate body
    FavoredReligion(GameCore::Definition::FavoredReligion &&);
    // No separate body
    GameCore::Definition::FavoredReligion & operator=(const GameCore::Definition::FavoredReligion &);
    // No separate body
    GameCore::Definition::FavoredReligion & operator=(GameCore::Definition::FavoredReligion &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22336f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca8e0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21f8740
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x21f87a0
    void SetLeaderType(const char * leaderType);
    // No separate body
    const char * GetReligionType() const;
    // XP2 declaration 0x21f8800
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x231bef0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ReligionType;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CivilizationType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_LeaderType;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::FavoredReligionCollectionBuilder
namespace GameCore::Definition {
class FavoredReligionCollectionBuilder {
public:
    // XP2 declaration 0x21f8820
    static GameCore::Definition::FavoredReligion * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8930
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CityName
namespace GameCore::Definition {
class CityName : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2228470
    CityName();
    // XP2 declaration 0x2279910
    // XP2 declaration 0x2279950
    virtual ~CityName();  // virtual slot 0
    // No separate body
    CityName(const GameCore::Definition::CityName &);
    // No separate body
    CityName(GameCore::Definition::CityName &&);
    // No separate body
    GameCore::Definition::CityName & operator=(const GameCore::Definition::CityName &);
    // No separate body
    GameCore::Definition::CityName & operator=(GameCore::Definition::CityName &&);
    // XP2 declaration 0x2289b20
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2228510
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b5ba0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCityName() const;
    // XP2 declaration 0x21eee20
    void SetCityName(const char * cityName);
    // No separate body
    const char * GetCivilizationType() const;
    // XP2 declaration 0x21eee40
    void SetCivilizationType(const char * civilizationType);
    // No separate body
    const char * GetContinentType() const;
    // XP2 declaration 0x21eeea0
    void SetContinentType(const char * continentType);
    // No separate body
    GameCore::Optional<int> GetID() const;
    // XP2 declaration 0x2228520
    void SetID(const GameCore::Optional<int> & iD);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x21eef00
    void SetLeaderType(const char * leaderType);
    // No separate body
    int32 GetSortIndex() const;
    // XP2 declaration 0x2228530
    void SetSortIndex(int32 sortIndex);
    // XP2 declaration 0x231b260
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_SortIndex;  // offset 0x18
    GameCore::Optional<int> m_ID;  // offset 0x1c
    String::Basic m_CityName;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CivilizationType;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ContinentType;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_LeaderType;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CityNameCollectionBuilder
namespace GameCore::Definition {
class CityNameCollectionBuilder {
public:
    // XP2 declaration 0x21eef60
    static GameCore::Definition::CityName * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ef120
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef130
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

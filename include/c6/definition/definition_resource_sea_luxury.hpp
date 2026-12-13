#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_SeaLuxury
namespace GameCore::Definition {
class Resource_SeaLuxury : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226cc00
    Resource_SeaLuxury();
    // XP2 declaration 0x227fea0
    virtual ~Resource_SeaLuxury();  // virtual slot 0
    // No separate body
    Resource_SeaLuxury(const GameCore::Definition::Resource_SeaLuxury &);
    // No separate body
    Resource_SeaLuxury(GameCore::Definition::Resource_SeaLuxury &&);
    // No separate body
    GameCore::Definition::Resource_SeaLuxury & operator=(const GameCore::Definition::Resource_SeaLuxury &);
    // No separate body
    GameCore::Definition::Resource_SeaLuxury & operator=(GameCore::Definition::Resource_SeaLuxury &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cc50
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22feaf0
    void SetCollectionIndex(uint32 index);
    // No separate body
    int32 GetDuel() const;
    // XP2 declaration 0x226cc60
    void SetDuel(int32 duel);
    // No separate body
    GameCore::Optional<int> GetHuge() const;
    // XP2 declaration 0x226cc70
    void SetHuge(const GameCore::Optional<int> & huge);
    // No separate body
    GameCore::Optional<int> GetLarge() const;
    // XP2 declaration 0x226cc80
    void SetLarge(const GameCore::Optional<int> & large);
    // No separate body
    int32 GetMapArgument() const;
    // XP2 declaration 0x226cc90
    void SetMapArgument(int32 mapArgument);
    // No separate body
    GameCore::Optional<int> GetSmall() const;
    // XP2 declaration 0x226cca0
    void SetSmall(const GameCore::Optional<int> & small_);
    // No separate body
    GameCore::Optional<int> GetStandard() const;
    // XP2 declaration 0x226ccb0
    void SetStandard(const GameCore::Optional<int> & standard);
    // No separate body
    GameCore::Optional<int> GetTiny() const;
    // XP2 declaration 0x226ccc0
    void SetTiny(const GameCore::Optional<int> & tiny);
    // XP2 declaration 0x231def0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Duel;  // offset 0x18
    int32 m_MapArgument;  // offset 0x1c
    GameCore::Optional<int> m_Huge;  // offset 0x20
    GameCore::Optional<int> m_Large;  // offset 0x28
    GameCore::Optional<int> m_Small;  // offset 0x30
    GameCore::Optional<int> m_Standard;  // offset 0x38
    GameCore::Optional<int> m_Tiny;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_SeaLuxuryCollectionBuilder
namespace GameCore::Definition {
class Resource_SeaLuxuryCollectionBuilder {
public:
    // XP2 declaration 0x2215fa0
    static GameCore::Definition::Resource_SeaLuxury * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216240
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

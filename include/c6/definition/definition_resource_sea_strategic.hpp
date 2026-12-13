#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Resource_SeaStrategic
namespace GameCore::Definition {
class Resource_SeaStrategic : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226ccd0
    Resource_SeaStrategic();
    // XP2 declaration 0x227fec0
    virtual ~Resource_SeaStrategic();  // virtual slot 0
    // No separate body
    Resource_SeaStrategic(const GameCore::Definition::Resource_SeaStrategic &);
    // No separate body
    Resource_SeaStrategic(GameCore::Definition::Resource_SeaStrategic &&);
    // No separate body
    GameCore::Definition::Resource_SeaStrategic & operator=(const GameCore::Definition::Resource_SeaStrategic &);
    // No separate body
    GameCore::Definition::Resource_SeaStrategic & operator=(GameCore::Definition::Resource_SeaStrategic &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cd20
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fedf0
    void SetCollectionIndex(uint32 index);
    // No separate body
    int32 GetDuel() const;
    // XP2 declaration 0x226cd30
    void SetDuel(int32 duel);
    // No separate body
    GameCore::Optional<int> GetHuge() const;
    // XP2 declaration 0x226cd40
    void SetHuge(const GameCore::Optional<int> & huge);
    // No separate body
    GameCore::Optional<int> GetLarge() const;
    // XP2 declaration 0x226cd50
    void SetLarge(const GameCore::Optional<int> & large);
    // No separate body
    int32 GetMapArgument() const;
    // XP2 declaration 0x226cd60
    void SetMapArgument(int32 mapArgument);
    // No separate body
    GameCore::Optional<int> GetSmall() const;
    // XP2 declaration 0x226cd70
    void SetSmall(const GameCore::Optional<int> & small_);
    // No separate body
    GameCore::Optional<int> GetStandard() const;
    // XP2 declaration 0x226cd80
    void SetStandard(const GameCore::Optional<int> & standard);
    // No separate body
    GameCore::Optional<int> GetTiny() const;
    // XP2 declaration 0x226cd90
    void SetTiny(const GameCore::Optional<int> & tiny);
    // XP2 declaration 0x231df20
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
// GameCore::Definition::Resource_SeaStrategicCollectionBuilder
namespace GameCore::Definition {
class Resource_SeaStrategicCollectionBuilder {
public:
    // XP2 declaration 0x2216250
    static GameCore::Definition::Resource_SeaStrategic * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22164e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22164f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

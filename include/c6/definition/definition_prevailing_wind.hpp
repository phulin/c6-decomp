#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::PrevailingWind
namespace GameCore::Definition {
class PrevailingWind : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2241f40
    PrevailingWind();
    // XP2 declaration 0x227ea40
    // XP2 declaration 0x227ea70
    virtual ~PrevailingWind();  // virtual slot 0
    // No separate body
    PrevailingWind(const GameCore::Definition::PrevailingWind &);
    // No separate body
    PrevailingWind(GameCore::Definition::PrevailingWind &&);
    // No separate body
    GameCore::Definition::PrevailingWind & operator=(const GameCore::Definition::PrevailingWind &);
    // No separate body
    GameCore::Definition::PrevailingWind & operator=(GameCore::Definition::PrevailingWind &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2241f80
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0e30
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2974800  stock definition
    const char * GetDirectionType() const;
    // XP2 declaration 0x2205c70
    void SetDirectionType(const char * directionType);
    // XP2 declaration 0x2974820  stock definition
    int32 GetMaximumLatitude() const;
    // XP2 declaration 0x2241f90
    void SetMaximumLatitude(int32 maximumLatitude);
    // XP2 declaration 0x2974810  stock definition
    int32 GetMinimumLatitude() const;
    // XP2 declaration 0x2241fa0
    void SetMinimumLatitude(int32 minimumLatitude);
    // XP2 declaration 0x2974830  stock definition
    int32 GetWeight() const;
    // XP2 declaration 0x2241fb0
    void SetWeight(int32 weight);
    // XP2 declaration 0x231d550
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_MaximumLatitude;  // offset 0x18
    int32 m_MinimumLatitude;  // offset 0x1c
    int32 m_Weight;  // offset 0x20
    String::Basic m_DirectionType;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::PrevailingWindCollectionBuilder
namespace GameCore::Definition {
class PrevailingWindCollectionBuilder {
public:
    // XP2 declaration 0x2205c90
    static GameCore::Definition::PrevailingWind * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205d60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205d70
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

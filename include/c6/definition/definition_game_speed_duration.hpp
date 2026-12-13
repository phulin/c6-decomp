#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_Duration
namespace GameCore::Definition {
class GameSpeed_Duration : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22353e0
    GameSpeed_Duration();
    // XP2 declaration 0x227c1d0
    // XP2 declaration 0x227c200
    virtual ~GameSpeed_Duration();  // virtual slot 0
    // No separate body
    GameSpeed_Duration(const GameCore::Definition::GameSpeed_Duration &);
    // No separate body
    GameSpeed_Duration(GameCore::Definition::GameSpeed_Duration &&);
    // No separate body
    GameCore::Definition::GameSpeed_Duration & operator=(const GameCore::Definition::GameSpeed_Duration &);
    // No separate body
    GameCore::Definition::GameSpeed_Duration & operator=(GameCore::Definition::GameSpeed_Duration &&);
    // XP2 declaration 0x2294240
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235420
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ce5c0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGameSpeedScalingType() const;
    // XP2 declaration 0x21f9d20
    void SetGameSpeedScalingType(const char * gameSpeedScalingType);
    // XP2 declaration 0x2be5a00  stock definition
    int32 GetNumberOfTurnsOnStandard() const;
    // XP2 declaration 0x2235430
    void SetNumberOfTurnsOnStandard(int32 numberOfTurnsOnStandard);
    // XP2 declaration 0x2be5a10  stock definition
    int32 GetNumberOfTurnsScaled() const;
    // XP2 declaration 0x2235440
    void SetNumberOfTurnsScaled(int32 numberOfTurnsScaled);
    // XP2 declaration 0x231c140
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_NumberOfTurnsOnStandard;  // offset 0x18
    int32 m_NumberOfTurnsScaled;  // offset 0x1c
    String::Basic m_GameSpeedScalingType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::GameSpeed_DurationCollectionBuilder
namespace GameCore::Definition {
class GameSpeed_DurationCollectionBuilder {
public:
    // XP2 declaration 0x21f9d40
    static GameCore::Definition::GameSpeed_Duration * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9e00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9e10
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

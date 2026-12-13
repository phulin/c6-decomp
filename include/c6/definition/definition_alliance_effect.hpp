#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceEffect
namespace GameCore::Definition {
class AllianceEffect : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2221a30
    AllianceEffect();
    // XP2 declaration 0x2278600
    // XP2 declaration 0x2278630
    virtual ~AllianceEffect();  // virtual slot 0
    // No separate body
    AllianceEffect(const GameCore::Definition::AllianceEffect &);
    // No separate body
    AllianceEffect(GameCore::Definition::AllianceEffect &&);
    // No separate body
    GameCore::Definition::AllianceEffect & operator=(const GameCore::Definition::AllianceEffect &);
    // No separate body
    GameCore::Definition::AllianceEffect & operator=(GameCore::Definition::AllianceEffect &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221a90
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22aaa90
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAllianceType() const;
    // XP2 declaration 0x21e8fb0
    void SetAllianceType(const char * allianceType);
    // No separate body
    int32 GetLevelRequirement() const;
    // XP2 declaration 0x2221aa0
    void SetLevelRequirement(int32 levelRequirement);
    // No separate body
    const char * GetModifierID() const;
    // XP2 declaration 0x21e9010
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x231ac20
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_LevelRequirement;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AllianceType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ModifierID;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::AllianceEffectCollectionBuilder
namespace GameCore::Definition {
class AllianceEffectCollectionBuilder {
public:
    // XP2 declaration 0x21e9070
    static GameCore::Definition::AllianceEffect * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e9170
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e9180
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeForce
namespace GameCore::Definition {
class BarbarianTribeForce : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22224e0
    BarbarianTribeForce();
    // XP2 declaration 0x22788c0
    // XP2 declaration 0x2278900
    virtual ~BarbarianTribeForce();  // virtual slot 0
    // No separate body
    BarbarianTribeForce(const GameCore::Definition::BarbarianTribeForce &);
    // No separate body
    BarbarianTribeForce(GameCore::Definition::BarbarianTribeForce &&);
    // No separate body
    GameCore::Definition::BarbarianTribeForce & operator=(const GameCore::Definition::BarbarianTribeForce &);
    // No separate body
    GameCore::Definition::BarbarianTribeForce & operator=(GameCore::Definition::BarbarianTribeForce &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2222560
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ada30
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetAttackForceType() const;
    // XP2 declaration 0x21e9f70
    void SetAttackForceType(const char * attackForceType);
    // No separate body
    const char * GetSpecificTribeType() const;
    // XP2 declaration 0x21e9f90
    void SetSpecificTribeType(const char * specificTribeType);
    // No separate body
    const char * GetTribeType() const;
    // XP2 declaration 0x21e9ff0
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x231ae10
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_AttackForceType;  // offset 0x18
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_SpecificTribeType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TribeType;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeForceCollectionBuilder
namespace GameCore::Definition {
class BarbarianTribeForceCollectionBuilder {
public:
    // XP2 declaration 0x21ea050
    static GameCore::Definition::BarbarianTribeForce * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ea150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ea160
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

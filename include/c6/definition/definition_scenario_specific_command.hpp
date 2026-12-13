#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::ScenarioSpecificCommand
namespace GameCore::Definition {
class ScenarioSpecificCommand : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226dc10
    ScenarioSpecificCommand();
    // XP2 declaration 0x22801c0
    // XP2 declaration 0x2280200
    virtual ~ScenarioSpecificCommand();  // virtual slot 0
    // No separate body
    ScenarioSpecificCommand(const GameCore::Definition::ScenarioSpecificCommand &);
    // No separate body
    ScenarioSpecificCommand(GameCore::Definition::ScenarioSpecificCommand &&);
    // No separate body
    GameCore::Definition::ScenarioSpecificCommand & operator=(const GameCore::Definition::ScenarioSpecificCommand &);
    // No separate body
    GameCore::Definition::ScenarioSpecificCommand & operator=(GameCore::Definition::ScenarioSpecificCommand &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226dc90
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23028d0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCommandName() const;
    // XP2 declaration 0x2216fa0
    void SetCommandName(const char * commandName);
    // No separate body
    const char * GetTargetHeuristic() const;
    // No separate body
    uint32 GetTargetHeuristicHash() const;
    // XP2 declaration 0x2216fc0
    void SetTargetHeuristic(const char * targetHeuristic);
    // No separate body
    const char * GetTraitName() const;
    // XP2 declaration 0x2217040
    void SetTraitName(const char * traitName);
    // XP2 declaration 0x231e220
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_TargetHeuristicHash;  // offset 0x18
    String::Basic m_CommandName;  // offset 0x20
    String::Basic m_TraitName;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TargetHeuristic;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ScenarioSpecificCommandCollectionBuilder
namespace GameCore::Definition {
class ScenarioSpecificCommandCollectionBuilder {
public:
    // XP2 declaration 0x2217060
    static GameCore::Definition::ScenarioSpecificCommand * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217150
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

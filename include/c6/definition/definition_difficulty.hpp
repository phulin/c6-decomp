#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Difficulty
namespace GameCore::Definition {
class Difficulty : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x222b7e0
    Difficulty();
    // XP2 declaration 0x227a5e0
    // XP2 declaration 0x227a610
    virtual ~Difficulty();  // virtual slot 0
    // No separate body
    Difficulty(const GameCore::Definition::Difficulty &);
    // No separate body
    Difficulty(GameCore::Definition::Difficulty &&);
    // No separate body
    GameCore::Definition::Difficulty & operator=(const GameCore::Definition::Difficulty &);
    // No separate body
    GameCore::Definition::Difficulty & operator=(GameCore::Definition::Difficulty &&);
    // XP2 declaration 0x2282f50
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b840
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e9eb0  stock catalog-id
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bd380
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e9360  stock catalog-id
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b7b0  stock catalog-id
    const char * GetTypeName() const;
    // XP2 declaration 0x26db250
    const char * GetDifficultyType() const;
    // No separate body
    uint32 GetDifficultyTypeHash() const;
    // XP2 declaration 0x21f2280
    void SetDifficultyType(const char * difficultyType);
    // XP2 declaration 0x295c0a0
    const char * GetName() const;
    // XP2 declaration 0x21f22c0
    void SetName(const char * name);
    // XP2 declaration 0x231b780
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_DifficultyTypeHash;  // offset 0x18
    String::Basic m_DifficultyType;  // offset 0x20
    String::Basic m_Name;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DifficultyCollectionBuilder
namespace GameCore::Definition {
class DifficultyCollectionBuilder {
public:
    // XP2 declaration 0x21f22e0
    static GameCore::Definition::Difficulty * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2380
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2390
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldsOutsideTerritory
namespace GameCore::Definition {
class Improvement_YieldsOutsideTerritory : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x223d8b0
    Improvement_YieldsOutsideTerritory();
    // XP2 declaration 0x227da70
    // XP2 declaration 0x227daa0
    virtual ~Improvement_YieldsOutsideTerritory();  // virtual slot 0
    // No separate body
    Improvement_YieldsOutsideTerritory(const GameCore::Definition::Improvement_YieldsOutsideTerritory &);
    // No separate body
    Improvement_YieldsOutsideTerritory(GameCore::Definition::Improvement_YieldsOutsideTerritory &&);
    // No separate body
    GameCore::Definition::Improvement_YieldsOutsideTerritory & operator=(const GameCore::Definition::Improvement_YieldsOutsideTerritory &);
    // No separate body
    GameCore::Definition::Improvement_YieldsOutsideTerritory & operator=(GameCore::Definition::Improvement_YieldsOutsideTerritory &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d8f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1740
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e1c70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cc50
    const char * GetTypeName() const;
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x289c440  stock definition
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2201190
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x231cc20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    uint32 m_ImprovementTypeHash;  // offset 0x18
    String::Basic m_ImprovementType;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldsOutsideTerritoryCollectionBuilder
namespace GameCore::Definition {
class Improvement_YieldsOutsideTerritoryCollectionBuilder {
public:
    // XP2 declaration 0x22011d0
    static GameCore::Definition::Improvement_YieldsOutsideTerritory * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201250
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201260
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

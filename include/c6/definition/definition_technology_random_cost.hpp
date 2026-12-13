#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyRandomCost
namespace GameCore::Definition {
class TechnologyRandomCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2271d10
    TechnologyRandomCost();
    // XP2 declaration 0x2280c30
    // XP2 declaration 0x2280c60
    virtual ~TechnologyRandomCost();  // virtual slot 0
    // No separate body
    TechnologyRandomCost(const GameCore::Definition::TechnologyRandomCost &);
    // No separate body
    TechnologyRandomCost(GameCore::Definition::TechnologyRandomCost &&);
    // No separate body
    GameCore::Definition::TechnologyRandomCost & operator=(const GameCore::Definition::TechnologyRandomCost &);
    // No separate body
    GameCore::Definition::TechnologyRandomCost & operator=(GameCore::Definition::TechnologyRandomCost &&);
    // XP2 declaration 0x23227f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2271d50
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230b190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a2e570  stock definition
    int32 GetCost() const;
    // XP2 declaration 0x2271d60
    void SetCost(int32 cost);
    // No separate body
    const char * GetTechnologyType() const;
    // XP2 declaration 0x22199e0
    void SetTechnologyType(const char * technologyType);
    // XP2 declaration 0x2a2e550  stock definition
    const GameCore::Definition::Technology * GetTechnologyReference() const;
    // XP2 declaration 0x2322810
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Cost;  // offset 0x18
    String::Basic m_TechnologyType;  // offset 0x20
    const GameCore::Definition::Technology * m_TechnologyReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder
namespace GameCore::Definition {
class TechnologyRandomCostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23227e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322800
    static void AssignProperty(GameCore::Definition::TechnologyRandomCost * technologyRandomCost, const GameCore::Definition::Technology * technologyReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyRandomCostCollectionBuilder
namespace GameCore::Definition {
class TechnologyRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x2219aa0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2219ab0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#pragma once

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCost
namespace GameCore::Definition {
class CivicRandomCost : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2229780
    CivicRandomCost();
    // XP2 declaration 0x2279c80
    // XP2 declaration 0x2279cb0
    virtual ~CivicRandomCost();  // virtual slot 0
    // No separate body
    CivicRandomCost(const GameCore::Definition::CivicRandomCost &);
    // No separate body
    CivicRandomCost(GameCore::Definition::CivicRandomCost &&);
    // No separate body
    GameCore::Definition::CivicRandomCost & operator=(const GameCore::Definition::CivicRandomCost &);
    // No separate body
    GameCore::Definition::CivicRandomCost & operator=(GameCore::Definition::CivicRandomCost &&);
    // XP2 declaration 0x22896a0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22297c0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b71e0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivicType() const;
    // XP2 declaration 0x21ef720
    void SetCivicType(const char * civicType);
    // XP2 declaration 0x297ace0  stock definition
    int32 GetCost() const;
    // XP2 declaration 0x22297d0
    void SetCost(int32 cost);
    // XP2 declaration 0x297acc0  stock definition
    const GameCore::Definition::Civic * GetCivicReference() const;
    // XP2 declaration 0x22896c0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x231b320
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Cost;  // offset 0x18
    String::Basic m_CivicType;  // offset 0x20
    const GameCore::Definition::Civic * m_CivicReference;  // offset 0x28
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder
namespace GameCore::Definition {
class CivicRandomCostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2289670
    static const char * GetPropertySql();
    // XP2 declaration 0x22896b0
    static void AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCostCollectionBuilder
namespace GameCore::Definition {
class CivicRandomCostCollectionBuilder {
public:
    // XP2 declaration 0x21ef7e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ef7f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

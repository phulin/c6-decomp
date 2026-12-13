#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class CivicRandomCost : public IProperties {
public:
    std::string m_CivicType{};

    // Linux XP2 RVA 0x21ef720
    void SetCivicType(const char* value) {
        m_CivicType = value ? value : "";
    }
    // Linux XP2 RVA 0x2229780
    CivicRandomCost() = default;

    const Civic* m_CivicReference{};

    // Linux XP2 RVA 0x297acc0
    [[nodiscard]] const Civic* GetCivicReference() const { return m_CivicReference; }

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Cost{};

    // Linux XP2 RVA 0x297ace0
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x22297d0
    void SetCost(std::int32_t value) { m_Cost = value; }
    // Linux XP2 RVA 0x22297c0
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

#if 0 // XP2 scaffold
// GameCore::Definition::CivicRandomCost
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
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b71e0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetCivicType() const;
    // XP2 declaration 0x22896c0
    void SetCivicReference(const GameCore::Definition::Civic * civicReference);
    // XP2 declaration 0x231b320
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    uint32 m_CollectionIndex;  // offset 0x14
#endif // XP2 scaffold
};
}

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

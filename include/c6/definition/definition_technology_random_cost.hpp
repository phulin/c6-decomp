#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class TechnologyRandomCost : public IProperties {
public:
    std::string m_TechnologyType{};

    // Linux XP2 RVA 0x22199e0
    void SetTechnologyType(const char* value) {
        m_TechnologyType = value ? value : "";
    }
    // Linux XP2 RVA 0x2271d10
    TechnologyRandomCost() = default;

    const Technology* m_TechnologyReference{};

    // Linux XP2 RVA 0x2a2e550
    [[nodiscard]] const Technology* GetTechnologyReference() const { return m_TechnologyReference; }

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_Cost{};

    // Linux XP2 RVA 0x2a2e570
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x2271d60
    void SetCost(std::int32_t value) { m_Cost = value; }
    // Linux XP2 RVA 0x2271d50
    void SetDatabaseRowId(std::int32_t value) { m_DatabaseRowId = value; }

#if 0 // XP2 scaffold
// GameCore::Definition::TechnologyRandomCost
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
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230b190
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetTechnologyType() const;
    // XP2 declaration 0x2322810
    void SetTechnologyReference(const GameCore::Definition::Technology * technologyReference);
    // XP2 declaration 0x231e950
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    uint32 m_CollectionIndex;  // offset 0x14
#endif // XP2 scaffold
};
}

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

#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_YieldChange : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d5db0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x21d5da0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChange
    // XP2 declaration 0x223d630
    Improvement_YieldChange();
    // XP2 declaration 0x227da20
    // XP2 declaration 0x227da50
    virtual ~Improvement_YieldChange();  // virtual slot 0
    // No separate body
    Improvement_YieldChange(const GameCore::Definition::Improvement_YieldChange &);
    // No separate body
    Improvement_YieldChange(GameCore::Definition::Improvement_YieldChange &&);
    // No separate body
    GameCore::Definition::Improvement_YieldChange & operator=(const GameCore::Definition::Improvement_YieldChange &);
    // No separate body
    GameCore::Definition::Improvement_YieldChange & operator=(GameCore::Definition::Improvement_YieldChange &&);
    // XP2 declaration 0x22986d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d690
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1420
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2201050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x223d6a0
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x2201070
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2299000
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2299030
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231cbf0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_ImprovementType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class Improvement_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x2201090
    static GameCore::Definition::Improvement_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201150
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201160
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_YieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298fc0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ff0
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299010
    static const char * GetPropertySql();
    // XP2 declaration 0x2299020
    static void AssignProperty(GameCore::Definition::Improvement_YieldChange * improvement_YieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

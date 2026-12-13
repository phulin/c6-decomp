#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Feature_AdjacentYield : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2bf6ac0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6ad0
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_AdjacentYield
    // XP2 declaration 0x2234970
    Feature_AdjacentYield();
    // XP2 declaration 0x227beb0
    // XP2 declaration 0x227bee0
    virtual ~Feature_AdjacentYield();  // virtual slot 0
    // No separate body
    Feature_AdjacentYield(const GameCore::Definition::Feature_AdjacentYield &);
    // No separate body
    Feature_AdjacentYield(GameCore::Definition::Feature_AdjacentYield &&);
    // No separate body
    GameCore::Definition::Feature_AdjacentYield & operator=(const GameCore::Definition::Feature_AdjacentYield &);
    // No separate body
    GameCore::Definition::Feature_AdjacentYield & operator=(GameCore::Definition::Feature_AdjacentYield &&);
    // XP2 declaration 0x2292ae0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22349d0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cb3f0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9220
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x22349e0
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9240
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x2293970
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bf30
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_FeatureType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_AdjacentYieldCollectionBuilder
namespace GameCore::Definition {
class Feature_AdjacentYieldCollectionBuilder {
public:
    // XP2 declaration 0x21f9260
    static GameCore::Definition::Feature_AdjacentYield * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9320
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9330
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Feature_AdjacentYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293930
    static const char * GetPropertySql();
    // XP2 declaration 0x2293960
    static void AssignProperty(GameCore::Definition::Feature_AdjacentYield * feature_AdjacentYield, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

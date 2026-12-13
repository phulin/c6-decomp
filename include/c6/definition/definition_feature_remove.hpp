#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Feature_Remove : public IProperties {
public:
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x21d67b0
    [[nodiscard]] const Yield* GetYieldReference() const { return m_YieldReference; }

    std::int32_t m_Yield{};

    // Linux XP2 RVA 0x21d67c0
    [[nodiscard]] std::int32_t GetYield() const { return m_Yield; }

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_Remove
    // XP2 declaration 0x2234b40
    Feature_Remove();
    // XP2 declaration 0x227bf50
    // XP2 declaration 0x227bf80
    virtual ~Feature_Remove();  // virtual slot 0
    // No separate body
    Feature_Remove(const GameCore::Definition::Feature_Remove &);
    // No separate body
    Feature_Remove(GameCore::Definition::Feature_Remove &&);
    // No separate body
    GameCore::Definition::Feature_Remove & operator=(const GameCore::Definition::Feature_Remove &);
    // No separate body
    GameCore::Definition::Feature_Remove & operator=(GameCore::Definition::Feature_Remove &&);
    // XP2 declaration 0x2292e60
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234ba0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cbf20
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9430
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234bb0
    void SetYield(int32 yield);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9450
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x22939c0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x22939f0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bfa0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_FeatureType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    const GameCore::Definition::Feature * m_FeatureReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_RemoveCollectionBuilder
namespace GameCore::Definition {
class Feature_RemoveCollectionBuilder {
public:
    // XP2 declaration 0x21f9470
    static GameCore::Definition::Feature_Remove * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9530
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9540
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder
namespace GameCore::Definition {
class Feature_RemoveFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293980
    static const char * GetPropertySql();
    // XP2 declaration 0x22939b0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Feature * featureReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Feature_RemoveYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_RemoveYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22939d0
    static const char * GetPropertySql();
    // XP2 declaration 0x22939e0
    static void AssignProperty(GameCore::Definition::Feature_Remove * feature_Remove, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

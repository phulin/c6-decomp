#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Feature_YieldChange : public IProperties {
public:
    std::uint32_t m_FeatureTypeHash{};
    std::uint32_t m_YieldTypeHash{};
    std::int32_t m_YieldChange{};

    // Linux XP2 RVA 0x2bf6a40
    [[nodiscard]] std::uint32_t GetFeatureTypeHash() const { return m_FeatureTypeHash; }
    // Linux XP2 RVA 0x21d6750
    [[nodiscard]] std::int32_t GetYieldChange() const { return m_YieldChange; }
    // Linux XP2 RVA 0x2bf6a50
    [[nodiscard]] std::uint32_t GetYieldTypeHash() const { return m_YieldTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_YieldChange
    // XP2 declaration 0x2234ed0
    Feature_YieldChange();
    // XP2 declaration 0x227c040
    // XP2 declaration 0x227c070
    virtual ~Feature_YieldChange();  // virtual slot 0
    // No separate body
    Feature_YieldChange(const GameCore::Definition::Feature_YieldChange &);
    // No separate body
    Feature_YieldChange(GameCore::Definition::Feature_YieldChange &&);
    // No separate body
    GameCore::Definition::Feature_YieldChange & operator=(const GameCore::Definition::Feature_YieldChange &);
    // No separate body
    GameCore::Definition::Feature_YieldChange & operator=(GameCore::Definition::Feature_YieldChange &&);
    // XP2 declaration 0x2293650
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234f30
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cd270
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x21f9800
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234f40
    void SetYieldChange(int32 yieldChange);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21f9840
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21d6760
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2293a40
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231c070
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_FeatureType;  // offset 0x28
    String::Basic m_YieldType;  // offset 0x30
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x38
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_YieldChangeCollectionBuilder
namespace GameCore::Definition {
class Feature_YieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f9880
    static GameCore::Definition::Feature_YieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9940
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9950
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Feature_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293a00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293a30
    static void AssignProperty(GameCore::Definition::Feature_YieldChange * feature_YieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

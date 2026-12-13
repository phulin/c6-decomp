#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeature : public IProperties {
public:
    const Feature* m_FeatureReference{};

    // Linux XP2 RVA 0x2a3e4a0
    [[nodiscard]] const Feature* GetFeatureReference() const { return m_FeatureReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeature
    // XP2 declaration 0x223bde0
    Improvement_InvalidAdjacentFeature();
    // XP2 declaration 0x227d6d0
    // XP2 declaration 0x227d700
    virtual ~Improvement_InvalidAdjacentFeature();  // virtual slot 0
    // No separate body
    Improvement_InvalidAdjacentFeature(const GameCore::Definition::Improvement_InvalidAdjacentFeature &);
    // No separate body
    Improvement_InvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeature &&);
    // No separate body
    GameCore::Definition::Improvement_InvalidAdjacentFeature & operator=(const GameCore::Definition::Improvement_InvalidAdjacentFeature &);
    // No separate body
    GameCore::Definition::Improvement_InvalidAdjacentFeature & operator=(GameCore::Definition::Improvement_InvalidAdjacentFeature &&);
    // XP2 declaration 0x2297430
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223be40
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de690
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetFeatureType() const;
    // XP2 declaration 0x2200030
    void SetFeatureType(const char * featureType);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200050
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2298b50
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // No separate body
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298b80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x231ca80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_FeatureType;  // offset 0x18
    String::Basic m_ImprovementType;  // offset 0x20
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x30
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeatureCollectionBuilder
namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2200070
    static GameCore::Definition::Improvement_InvalidAdjacentFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200110
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200120
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b40
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Feature * featureReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_InvalidAdjacentFeatureImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b60
    static const char * GetPropertySql();
    // XP2 declaration 0x2298b70
    static void AssignProperty(GameCore::Definition::Improvement_InvalidAdjacentFeature * improvement_InvalidAdjacentFeature, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

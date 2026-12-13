#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidFeature : public IProperties {
public:
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e4f0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeature
    // XP2 declaration 0x223cae0
    Improvement_ValidFeature();
    // XP2 declaration 0x227d8c0
    // XP2 declaration 0x227d900
    virtual ~Improvement_ValidFeature();  // virtual slot 0
    // No separate body
    Improvement_ValidFeature(const GameCore::Definition::Improvement_ValidFeature &);
    // No separate body
    Improvement_ValidFeature(GameCore::Definition::Improvement_ValidFeature &&);
    // No separate body
    GameCore::Definition::Improvement_ValidFeature & operator=(const GameCore::Definition::Improvement_ValidFeature &);
    // No separate body
    GameCore::Definition::Improvement_ValidFeature & operator=(GameCore::Definition::Improvement_ValidFeature &&);
    // XP2 declaration 0x2298dc0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223cb70
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22e02f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2a3e500  stock definition
    const char * GetFeatureType() const;
    // XP2 declaration 0x22008d0
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2a3e510  stock definition
    const char * GetImprovementType() const;
    // XP2 declaration 0x22008f0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2a3e540  stock definition
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x2200910
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2a3e570  stock definition
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2200970
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const GameCore::Definition::Feature * GetFeatureReference() const;
    // XP2 declaration 0x2298de0
    void SetFeatureReference(const GameCore::Definition::Feature * featureReference);
    // XP2 declaration 0x2a3e520  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298e10
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a3e530  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298e40
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x231cb60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    String::Basic m_FeatureType;  // offset 0x18
    String::Basic m_ImprovementType;  // offset 0x20
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x38
    const GameCore::Definition::Feature * m_FeatureReference;  // offset 0x48
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x50
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x58
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeatureCollectionBuilder
namespace GameCore::Definition {
class Improvement_ValidFeatureCollectionBuilder {
public:
    // XP2 declaration 0x22009d0
    static GameCore::Definition::Improvement_ValidFeature * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200af0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200b00
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidFeatureFeatureReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeatureFeatureReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298dd0
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Feature * featureReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298df0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e00
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_ValidFeaturePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidFeaturePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298e20
    static const char * GetPropertySql();
    // XP2 declaration 0x2298e30
    static void AssignProperty(GameCore::Definition::Improvement_ValidFeature * improvement_ValidFeature, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

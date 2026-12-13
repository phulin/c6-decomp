#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_Tourism : public IProperties {
public:
    std::uint32_t m_ImprovementTypeHash{};
    std::uint32_t m_TourismSourceHash{};

    // Linux XP2 RVA 0x21d5e60
    [[nodiscard]] std::uint32_t GetTourismSourceHash() const { return m_TourismSourceHash; }
    // Linux XP2 RVA 0x22df710
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_ImprovementTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_Tourism
    // XP2 declaration 0x223c0c0
    Improvement_Tourism();
    // XP2 declaration 0x227d770
    // XP2 declaration 0x227d7b0
    virtual ~Improvement_Tourism();  // virtual slot 0
    // No separate body
    Improvement_Tourism(const GameCore::Definition::Improvement_Tourism &);
    // No separate body
    Improvement_Tourism(GameCore::Definition::Improvement_Tourism &&);
    // No separate body
    GameCore::Definition::Improvement_Tourism & operator=(const GameCore::Definition::Improvement_Tourism &);
    // No separate body
    GameCore::Definition::Improvement_Tourism & operator=(GameCore::Definition::Improvement_Tourism &&);
    // XP2 declaration 0x2288860
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223c150
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22df1e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231cb20
    const char * GetTypeName() const;
    // No separate body
    const char * GetImprovementType() const;
    // No separate body
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2200270
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x22002b0
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2200310
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21d5e70
    int32 GetScalingFactor() const;
    // XP2 declaration 0x223c160
    void SetScalingFactor(int32 scalingFactor);
    // No separate body
    const char * GetTourismSource() const;
    // XP2 declaration 0x2200370
    void SetTourismSource(const char * tourismSource);
    // XP2 declaration 0x21d6290
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298bd0
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x28831d0  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298c00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x28831e0  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298c30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x231caf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_ScalingFactor;  // offset 0x20
    String::Basic m_ImprovementType;  // offset 0x28
    String::Basic m_TourismSource;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x38
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x48
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x58
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x60
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x68
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_TourismCollectionBuilder
namespace GameCore::Definition {
class Improvement_TourismCollectionBuilder {
public:
    // XP2 declaration 0x22003b0
    static GameCore::Definition::Improvement_Tourism * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22004f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200500
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_TourismImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298b90
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bc0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_TourismPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298bf0
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_TourismPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_TourismPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298c10
    static const char * GetPropertySql();
    // XP2 declaration 0x2298c20
    static void AssignProperty(GameCore::Definition::Improvement_Tourism * improvement_Tourism, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

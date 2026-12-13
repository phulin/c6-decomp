#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Improvement_BonusYieldChange : public IProperties {
public:
    std::int32_t m_BonusYieldChange{};

    // Linux XP2 RVA 0x2a41510
    [[nodiscard]] std::int32_t GetBonusYieldChange() const { return m_BonusYieldChange; }

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_BonusYieldChange
    // XP2 declaration 0x223b920
    Improvement_BonusYieldChange();
    // XP2 declaration 0x227d670
    // XP2 declaration 0x227d6b0
    virtual ~Improvement_BonusYieldChange();  // virtual slot 0
    // No separate body
    Improvement_BonusYieldChange(const GameCore::Definition::Improvement_BonusYieldChange &);
    // No separate body
    Improvement_BonusYieldChange(GameCore::Definition::Improvement_BonusYieldChange &&);
    // No separate body
    GameCore::Definition::Improvement_BonusYieldChange & operator=(const GameCore::Definition::Improvement_BonusYieldChange &);
    // No separate body
    GameCore::Definition::Improvement_BonusYieldChange & operator=(GameCore::Definition::Improvement_BonusYieldChange &&);
    // XP2 declaration 0x22970b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223b9b0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22de390
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x223b9c0
    void SetBonusYieldChange(int32 bonusYieldChange);
    // No separate body
    int32 GetId() const;
    // XP2 declaration 0x223b9d0
    void SetId(int32 id);
    // No separate body
    const char * GetImprovementType() const;
    // XP2 declaration 0x21ffd70
    void SetImprovementType(const char * improvementType);
    // No separate body
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x21ffd90
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x21ffdf0
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const char * GetYieldType() const;
    // XP2 declaration 0x21ffe50
    void SetYieldType(const char * yieldType);
    // No separate body
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298a70
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x2a41520  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2298aa0
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2a41500  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2298ad0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x2a414f0  stock definition
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2298b00
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231ca70
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    int32 m_Id;  // offset 0x1c
    String::Basic m_ImprovementType;  // offset 0x20
    String::Basic m_YieldType;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x30
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x40
    const GameCore::Definition::Improvement * m_ImprovementReference;  // offset 0x50
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x58
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x60
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x68
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_BonusYieldChangeCollectionBuilder
namespace GameCore::Definition {
class Improvement_BonusYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21ffe70
    static GameCore::Definition::Improvement_BonusYieldChange * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fffd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fffe0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_BonusYieldChangeImprovementReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeImprovementReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a30
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a60
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Improvement * improvementReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298a80
    static const char * GetPropertySql();
    // XP2 declaration 0x2298a90
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangePrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298ac0
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder
namespace GameCore::Definition {
class Improvement_BonusYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_BonusYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298ae0
    static const char * GetPropertySql();
    // XP2 declaration 0x2298af0
    static void AssignProperty(GameCore::Definition::Improvement_BonusYieldChange * improvement_BonusYieldChange, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

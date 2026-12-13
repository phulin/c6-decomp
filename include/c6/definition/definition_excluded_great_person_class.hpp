#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class ExcludedGreatPersonClass : public IProperties {
public:
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x29d3cf0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedGreatPersonClass
    // XP2 declaration 0x2233290
    ExcludedGreatPersonClass();
    // XP2 declaration 0x227bba0
    // XP2 declaration 0x227bbd0
    virtual ~ExcludedGreatPersonClass();  // virtual slot 0
    // No separate body
    ExcludedGreatPersonClass(const GameCore::Definition::ExcludedGreatPersonClass &);
    // No separate body
    ExcludedGreatPersonClass(GameCore::Definition::ExcludedGreatPersonClass &&);
    // No separate body
    GameCore::Definition::ExcludedGreatPersonClass & operator=(const GameCore::Definition::ExcludedGreatPersonClass &);
    // No separate body
    GameCore::Definition::ExcludedGreatPersonClass & operator=(GameCore::Definition::ExcludedGreatPersonClass &&);
    // XP2 declaration 0x22928d0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22332f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca2e0
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f8510
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // No separate body
    const char * GetTraitType() const;
    // XP2 declaration 0x21f8530
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x22928f0
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x231beb0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_GreatPersonClassType;  // offset 0x18
    String::Basic m_TraitType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedGreatPersonClassCollectionBuilder
namespace GameCore::Definition {
class ExcludedGreatPersonClassCollectionBuilder {
public:
    // XP2 declaration 0x21f8550
    static GameCore::Definition::ExcludedGreatPersonClass * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f85f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8600
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder
namespace GameCore::Definition {
class ExcludedGreatPersonClassTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22928a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22928e0
    static void AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

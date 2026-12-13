#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Trait : public IProperties {
public:
    std::optional<std::string> m_Name{};

    // Linux XP2 RVA 0x29d3d00
    [[nodiscard]] const char* GetName() const { return m_Name ? m_Name->c_str() : nullptr; }

    std::uint32_t m_TraitTypeHash{};

    // Linux XP2 RVA 0x263d670
    [[nodiscard]] std::uint32_t GetTraitTypeHash() const { return m_TraitTypeHash; }
    // Linux XP2 RVA 0x230cd20
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_TraitTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Trait
    // XP2 declaration 0x2272960
    Trait();
    // XP2 declaration 0x2280ee0
    // XP2 declaration 0x2280f20
    virtual ~Trait();  // virtual slot 0
    // No separate body
    Trait(const GameCore::Definition::Trait &);
    // No separate body
    Trait(GameCore::Definition::Trait &&);
    // No separate body
    GameCore::Definition::Trait & operator=(const GameCore::Definition::Trait &);
    // No separate body
    GameCore::Definition::Trait & operator=(GameCore::Definition::Trait &&);
    // XP2 declaration 0x2282a00
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22729f0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230c7f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231ea90
    const char * GetTypeName() const;
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221a140
    void SetDescription(const char * description);
    // No separate body
    bool IsInternalOnly() const;
    // XP2 declaration 0x2272a00
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x221a1a0
    void SetName(const char * name);
    // XP2 declaration 0x263d5c0
    const char * GetTraitType() const;
    // XP2 declaration 0x221a200
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2915680
    const GameCore::Definition::TraitModifierReferenceCollection & GetModifierCollection() const;
    // XP2 declaration 0x23235e0
    void SetModifierCollection(GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
    // XP2 declaration 0x231ea60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_TraitType;  // offset 0x20
    bool m_InternalOnly : 1;  // offset 0x28
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x30
    GameCore::Definition::TraitModifierReferenceCollection m_ModifierCollection;  // offset 0x50
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::TraitCollectionBuilder
namespace GameCore::Definition {
class TraitCollectionBuilder {
public:
    // XP2 declaration 0x221a240
    static GameCore::Definition::Trait * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a360
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a370
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::TraitModifierCollectionPropertyBuilder
namespace GameCore::Definition {
class TraitModifierCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::TraitModifierCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TraitModifier> > {
public:
    // XP2 declaration 0x2323300
    static const char * GetPropertySql();
    // XP2 declaration 0x2323390
    static void AssignProperty(GameCore::Definition::Trait * trait, GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
};
}
#endif // XP2 scaffold

#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Trait : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221a140
    void SetDescription(const char * description);
    // XP2 declaration 0x221a1a0
    void SetName(const char * name);
    // XP2 declaration 0x221a200
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2272960
    Trait();
    // XP2 declaration 0x22729f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2272a00
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x2280ee0
    // XP2 declaration 0x2280f20
    virtual ~Trait();
    // XP2 declaration 0x2282a00
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x230c7f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ea60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ea90
    const char * GetTypeName() const;
    // XP2 declaration 0x23235e0
    void SetModifierCollection(GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
    // XP2 declaration 0x263d5c0
    const char * GetTraitType() const;
    // XP2 declaration 0x2915680
    const GameCore::Definition::TraitModifierReferenceCollection & GetModifierCollection() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TraitTypeHash;  // 0x18
    String::Basic m_TraitType;  // 0x20
    bool m_InternalOnly;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x30
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x40
    GameCore::Definition::TraitModifierReferenceCollection m_ModifierCollection;  // 0x50
};

} // namespace xp2::GameCore::Definition

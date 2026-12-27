#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class TraitModifier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ModifierIdHash;
    ::String::Basic m_ModifierId;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x2272b40
    TraitModifier() = default;
    // XP2 declaration 0x2280f70
    // XP2 declaration 0x2280fa0
    virtual ~TraitModifier();
    TraitModifier(const GameCore::Definition::TraitModifier &);
    TraitModifier(GameCore::Definition::TraitModifier &&);
    GameCore::Definition::TraitModifier & operator=(const GameCore::Definition::TraitModifier &);
    GameCore::Definition::TraitModifier & operator=(GameCore::Definition::TraitModifier &&);
    // XP2 declaration 0x23233a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2272ba0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230d000
    void SetCollectionIndex(uint32 index);
    const char * GetModifierId() const;
    // XP2 declaration 0x29156b0
    uint32 GetModifierIdHash() const;
    // XP2 declaration 0x221a380
    void SetModifierId(const char * modifierId);
    const char * GetTraitType() const;
    // XP2 declaration 0x221a3c0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231eac0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

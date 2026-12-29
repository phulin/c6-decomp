#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TraitModifier; }

namespace GameCore::Definition {

class TraitModifierCollectionBuilder {
public:
    // XP2 declaration 0x221a3e0
    static GameCore::Definition::TraitModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a480
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a490
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::TraitModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TraitModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::TraitModifier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void TraitModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

// Linux XP2 RVA 0x29156b0
inline uint32 GameCore::Definition::TraitModifier::GetModifierIdHash() const {
    return m_ModifierIdHash;
}

#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Trait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TraitTypeHash;
    ::String::Basic m_TraitType;
    bool m_InternalOnly : 1;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Definition::TraitModifierReferenceCollection m_ModifierCollection;
public:
    // XP2 declaration 0x2272960
    Trait() = default;
    // XP2 declaration 0x2280ee0
    // XP2 declaration 0x2280f20
    Trait(const GameCore::Definition::Trait &);
    Trait(GameCore::Definition::Trait &&);
    GameCore::Definition::Trait & operator=(const GameCore::Definition::Trait &);
    GameCore::Definition::Trait & operator=(GameCore::Definition::Trait &&);
    // XP2 declaration 0x2282a00
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22729f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230c7f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230cd20
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ea90
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x221a140
    void SetDescription(const char * description);
    bool IsInternalOnly() const;
    // XP2 declaration 0x2272a00
    void SetIsInternalOnly(bool internalOnly);
    // XP2 declaration 0x29d3d00
    const char * GetName() const;
    // XP2 declaration 0x221a1a0
    void SetName(const char * name);
    // XP2 declaration 0x263d5c0
    const char * GetTraitType() const;
    // XP2 declaration 0x263d670
    uint32 GetTraitTypeHash() const;
    // XP2 declaration 0x221a200
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x2915680
    const GameCore::Definition::TraitModifierReferenceCollection & GetModifierCollection() const;
    // XP2 declaration 0x23235e0
    void SetModifierCollection(GameCore::Definition::TraitModifierReferenceCollection && modifierCollection);
    // XP2 declaration 0x231ea60
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Trait; }

namespace GameCore::Definition {

class TraitCollectionBuilder {
public:
    // XP2 declaration 0x221a240
    static GameCore::Definition::Trait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221a360
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221a370
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Trait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Trait::SetIsInternalOnly(bool internalOnly) {
    this->m_InternalOnly = internalOnly;
}
inline int32 GameCore::Definition::Trait::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Trait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Trait::GetTypeHash() const {
    return m_TraitTypeHash;
}
inline uint32 GameCore::Definition::Trait::GetTraitTypeHash() const {
    return m_TraitTypeHash;
}

namespace GameCore::Definition {
inline void Trait::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Trait::GetTraitType() const {
    return m_TraitType.c_str();
}
}
namespace GameCore::Definition {
inline const char * Trait::GetName() const { return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline void Trait::SetModifierCollection(TraitModifierReferenceCollection && modifierCollection) {
    m_ModifierCollection = std::move(modifierCollection);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ea90
inline const char * Trait::GetTypeName() const {
    return m_TraitType.c_str();
}

// Linux XP2 RVA 0x2915680
inline const TraitModifierReferenceCollection & Trait::GetModifierCollection() const {
    return m_ModifierCollection;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2211de0
void ResolveReferences_TraitModifierCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::TraitCollection & trait, const GameCore::Definition::TraitModifierCollection & traitModifierDefinitions);

} // namespace GameCore::Definition

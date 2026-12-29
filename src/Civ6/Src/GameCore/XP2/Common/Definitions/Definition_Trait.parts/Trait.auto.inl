#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void Trait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
        m_TraitTypeHash = GameCore::Utilities::MakeHash(traitType);
    } else {
        m_TraitType.Empty();
        m_TraitTypeHash = 0;
    }
}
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
}
namespace GameCore::Definition {
inline void Trait::SetModifierCollection(TraitModifierReferenceCollection && modifierCollection) {
    m_ModifierCollection = std::move(modifierCollection);
}
}

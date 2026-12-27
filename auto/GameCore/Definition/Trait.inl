#pragma once
#include "GameCore/Definition/Trait.hpp"
#include "Database/IDatabaseQuery1.hpp"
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
inline Trait::~Trait() = default;
}
namespace GameCore::Definition {
inline void Trait::SetModifierCollection(TraitModifierReferenceCollection && modifierCollection) {
    m_ModifierCollection = std::move(modifierCollection);
}
}

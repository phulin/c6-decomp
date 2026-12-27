#pragma once
#include "GameCore/Definition/TraitModifier.hpp"
#include "String/BasicT.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
inline void TraitModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
        m_ModifierIdHash = GameCore::Utilities::MakeHash(modifierId);
    } else {
        m_ModifierId.Empty();
        m_ModifierIdHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void TraitModifier::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void TraitModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline TraitModifier::~TraitModifier() = default;
}

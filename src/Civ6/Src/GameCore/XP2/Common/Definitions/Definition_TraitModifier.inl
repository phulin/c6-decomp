#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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
}

namespace GameCore::Definition {
inline const char * TraitModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TraitModifiers";
}
}
namespace GameCore::Definition {
inline const char * TraitModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ModifierId, TraitType FROM TraitModifiers ORDER BY rowid";
}
}

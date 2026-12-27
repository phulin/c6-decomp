#pragma once
#include "GameCore/Definition/GreatWorkModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GreatWorkModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWorkModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GreatWorkModifier::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
    } else {
        m_GreatWorkType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkModifier::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
    } else {
        m_ModifierID.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline GreatWorkModifier::~GreatWorkModifier() = default;
}

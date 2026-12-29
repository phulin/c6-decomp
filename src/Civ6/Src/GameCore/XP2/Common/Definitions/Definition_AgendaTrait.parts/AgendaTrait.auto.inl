#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AgendaTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AgendaTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AgendaTrait::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
inline void GameCore::Definition::StartingGovernment::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartingGovernment::SetIsChange(bool change) {
    this->m_Change = change;
}
inline int32 GameCore::Definition::StartingGovernment::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingGovernment::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::StartingGovernment::IsChange() const {
    return m_Change;
}
namespace GameCore::Definition {
inline void StartingGovernment::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingGovernment::SetGovernment(const char * government) {
    if (government) {
        m_Government = government;
    } else {
        m_Government.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingGovernment::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingGovernment::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline void StartingGovernment::SetGovernmentReference(const GameCore::Definition::Government * governmentReference) { m_GovernmentReference = governmentReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Government * StartingGovernment::GetGovernmentReference() const { return m_GovernmentReference; }
}
namespace GameCore::Definition {
}

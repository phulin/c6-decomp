#pragma once
#include "GameCore/Definition/StartingGovernment.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Government.hpp"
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
inline StartingGovernment::~StartingGovernment() = default;
}

#pragma once
#include "GameCore/Definition/StartingBoostedCivic.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
inline void GameCore::Definition::StartingBoostedCivic::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::StartingBoostedCivic::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingBoostedCivic::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void StartingBoostedCivic::SetCivic(const char * civic) {
    if (civic) {
        m_Civic = civic;
    } else {
        m_Civic.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingBoostedCivic::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartingBoostedCivic::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingBoostedCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) { m_CivicReference = civicReference; }
}
namespace GameCore::Definition {
inline void StartingBoostedCivic::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * StartingBoostedCivic::GetCivicReference() const { return m_CivicReference; }
}
namespace GameCore::Definition {
inline StartingBoostedCivic::~StartingBoostedCivic() = default;
}

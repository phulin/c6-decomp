#pragma once
#include "GameCore/Definition/RandomEvent_PillagedDistrict.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::RandomEvent_PillagedDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_PillagedDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedDistrict::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedDistrict::GetDistrictTypeHash() const {
    return m_DistrictTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline RandomEvent_PillagedDistrict::~RandomEvent_PillagedDistrict() = default;
}

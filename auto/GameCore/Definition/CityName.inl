#pragma once
#include "GameCore/Definition/CityName.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Optional.inl"
inline void GameCore::Definition::CityName::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::CityName::SetSortIndex(int32 sortIndex) {
    this->m_SortIndex = sortIndex;
}
inline int32 GameCore::Definition::CityName::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CityName::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CityName::SetCityName(const char * cityName) {
    if (cityName) {
        m_CityName = cityName;
    } else {
        m_CityName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CityName::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline CityName::~CityName() = default;
}
namespace GameCore::Definition {
inline void CityName::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}
}

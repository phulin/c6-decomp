#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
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
}
namespace GameCore::Definition {
inline void CityName::SetID(const GameCore::Optional<int> & iD) {
    m_ID = iD;
}
}

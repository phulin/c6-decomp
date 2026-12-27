#pragma once
#include "GameCore/Definition/PrevailingWind.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::PrevailingWind::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::PrevailingWind::SetMaximumLatitude(int32 maximumLatitude) {
    this->m_MaximumLatitude = maximumLatitude;
}
inline void GameCore::Definition::PrevailingWind::SetMinimumLatitude(int32 minimumLatitude) {
    this->m_MinimumLatitude = minimumLatitude;
}
inline void GameCore::Definition::PrevailingWind::SetWeight(int32 weight) {
    this->m_Weight = weight;
}
inline void GameCore::Definition::PrevailingWind::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void PrevailingWind::SetDirectionType(const char * directionType) {
    if (directionType) {
        m_DirectionType = directionType;
    } else {
        m_DirectionType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void PrevailingWind::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * PrevailingWind::GetDirectionType() const { return m_DirectionType.c_str(); }
}
namespace GameCore::Definition {
inline PrevailingWind::~PrevailingWind() = default;
}

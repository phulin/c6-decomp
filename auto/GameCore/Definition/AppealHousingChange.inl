#pragma once
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AppealHousingChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AppealHousingChange::SetAppealChange(int32 appealChange) {
    this->m_AppealChange = appealChange;
}
inline void GameCore::Definition::AppealHousingChange::SetMinimumValue(int32 minimumValue) {
    this->m_MinimumValue = minimumValue;
}
inline int32 GameCore::Definition::AppealHousingChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AppealHousingChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::AppealHousingChange::GetMinimumValue() const {
    return m_MinimumValue;
}
inline int32 GameCore::Definition::AppealHousingChange::GetAppealChange() const {
    return m_AppealChange;
}
namespace GameCore::Definition {
inline void AppealHousingChange::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AppealHousingChange::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AppealHousingChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline AppealHousingChange::~AppealHousingChange() = default;
}

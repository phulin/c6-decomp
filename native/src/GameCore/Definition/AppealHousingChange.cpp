#include "String/BasicT.inl"
#include "GameCore/Definition/AppealHousingChange.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x2221b90
void GameCore::Definition::AppealHousingChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2221ba0
void GameCore::Definition::AppealHousingChange::SetAppealChange(int32 appealChange) {
    this->m_AppealChange = appealChange;
}

// Linux XP2 RVA 0x2221bb0
void GameCore::Definition::AppealHousingChange::SetMinimumValue(int32 minimumValue) {
    this->m_MinimumValue = minimumValue;
}

// Linux XP2 RVA 0x228d990
int32 GameCore::Definition::AppealHousingChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ab5a0
void GameCore::Definition::AppealHousingChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x288c700
int32 GameCore::Definition::AppealHousingChange::GetMinimumValue() const {
    return m_MinimumValue;
}

// Linux XP2 RVA 0x288c710
int32 GameCore::Definition::AppealHousingChange::GetAppealChange() const {
    return m_AppealChange;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e92d0
void AppealHousingChange::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21e92f0
void AppealHousingChange::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x231acb0
void AppealHousingChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2221b30
AppealHousingChange::AppealHousingChange() = default;

// Linux XP2 RVA 0x22786a0
// Linux XP2 RVA 0x22786d0
AppealHousingChange::~AppealHousingChange() = default;

} // namespace GameCore::Definition

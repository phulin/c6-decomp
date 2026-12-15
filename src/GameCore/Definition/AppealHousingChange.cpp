#include "GameCore/Definition/AppealHousingChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e92d0
void AppealHousingChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e92f0
void AppealHousingChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x2221b30
AppealHousingChange::AppealHousingChange() = default;

// Linux XP2 RVA 0x22786a0
// Linux XP2 RVA 0x22786d0
AppealHousingChange::~AppealHousingChange() = default;

// Linux XP2 RVA 0x231acb0
void AppealHousingChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228d990
    [[nodiscard]] std::int32_t AppealHousingChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2221b90
    void AppealHousingChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ab5a0
    void AppealHousingChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2221ba0
    void AppealHousingChange::SetAppealChange(std::int32_t appealChange) { m_AppealChange = appealChange; }

    // Linux XP2 RVA 0x2221bb0
    void AppealHousingChange::SetMinimumValue(std::int32_t minimumValue) { m_MinimumValue = minimumValue; }

    // Linux XP2 RVA 0x288c710
    [[nodiscard]] std::int32_t AppealHousingChange::GetAppealChange() const { return m_AppealChange; }

    // Linux XP2 RVA 0x288c700
    [[nodiscard]] std::int32_t AppealHousingChange::GetMinimumValue() const { return m_MinimumValue; }

}

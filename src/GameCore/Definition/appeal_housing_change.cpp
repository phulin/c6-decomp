#include "GameCore/Definition/appeal_housing_change.hpp"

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

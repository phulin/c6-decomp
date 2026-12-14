#include "GameCore/Definition/adjacent_appeal_yield_change.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7d50
void Adjacent_AppealYieldChange::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21e7d90
void Adjacent_AppealYieldChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7db0
void Adjacent_AppealYieldChange::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21e7dd0
void Adjacent_AppealYieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x22205b0
Adjacent_AppealYieldChange::Adjacent_AppealYieldChange() = default;

// Linux XP2 RVA 0x22780f0
// Linux XP2 RVA 0x2278130
Adjacent_AppealYieldChange::~Adjacent_AppealYieldChange() = default;

// Linux XP2 RVA 0x231a980
void Adjacent_AppealYieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

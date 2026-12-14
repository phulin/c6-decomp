#include "GameCore/Definition/building_condition.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed6f0
void BuildingCondition::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? c6::initialization::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2226870
BuildingCondition::BuildingCondition() = default;

// Linux XP2 RVA 0x22793b0
// Linux XP2 RVA 0x22793e0
BuildingCondition::~BuildingCondition() = default;

// Linux XP2 RVA 0x231b120
void BuildingCondition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b150
const char* BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition

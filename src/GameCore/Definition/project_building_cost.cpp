#include "GameCore/Definition/project_building_cost.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char* consumedBuildingType) {
    m_ConsumedBuildingType = consumedBuildingType ? consumedBuildingType : "";
    m_ConsumedBuildingTypeHash = consumedBuildingType ? c6::initialization::MakeHash(consumedBuildingType) : 0;
}

// Linux XP2 RVA 0x2206880
void Project_BuildingCost::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? c6::initialization::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2242fe0
Project_BuildingCost::Project_BuildingCost() = default;

// Linux XP2 RVA 0x227eca0
// Linux XP2 RVA 0x227ecd0
Project_BuildingCost::~Project_BuildingCost() = default;

// Linux XP2 RVA 0x231d590
void Project_BuildingCost::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition

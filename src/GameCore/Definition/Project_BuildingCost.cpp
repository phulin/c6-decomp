#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char* consumedBuildingType) {
    m_ConsumedBuildingType = consumedBuildingType ? consumedBuildingType : "";
    m_ConsumedBuildingTypeHash = consumedBuildingType ? GameCore::Utilities::MakeHash(consumedBuildingType) : 0;
}

// Linux XP2 RVA 0x2206880
void Project_BuildingCost::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2242fe0
Project_BuildingCost::Project_BuildingCost() = default;

// Linux XP2 RVA 0x227eca0
// Linux XP2 RVA 0x227ecd0
Project_BuildingCost::~Project_BuildingCost() = default;

// Linux XP2 RVA 0x231d590
void Project_BuildingCost::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229b880
    [[nodiscard]] std::int32_t Project_BuildingCost::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2243040
    void Project_BuildingCost::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f1940
    void Project_BuildingCost::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229b8a0
    void Project_BuildingCost::SetConsumedBuildingReference(const Building* consumedBuildingReference) { m_ConsumedBuildingReference = consumedBuildingReference; }

    // Linux XP2 RVA 0x229b8d0
    void Project_BuildingCost::SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    // Linux XP2 RVA 0x21d6200
    [[nodiscard]] const Building* Project_BuildingCost::GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

    // Linux XP2 RVA 0x285fd90
    [[nodiscard]] std::uint32_t Project_BuildingCost::GetProjectTypeHash() const { return m_ProjectTypeHash; }

}

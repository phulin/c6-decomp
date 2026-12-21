#include "String/BasicT.inl"
#include "GameCore/Definition/Project_BuildingCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2243040
void GameCore::Definition::Project_BuildingCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x229b880
int32 GameCore::Definition::Project_BuildingCost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f1940
void GameCore::Definition::Project_BuildingCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285fd90
uint32 GameCore::Definition::Project_BuildingCost::GetProjectTypeHash() const {
    return m_ProjectTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6200
const GameCore::Definition::Building * Project_BuildingCost::GetConsumedBuildingReference() const { return m_ConsumedBuildingReference; }

// Linux XP2 RVA 0x2206840
void Project_BuildingCost::SetConsumedBuildingType(const char * consumedBuildingType) {
    if (consumedBuildingType) {
        m_ConsumedBuildingType = consumedBuildingType;
        m_ConsumedBuildingTypeHash = GameCore::Utilities::MakeHash(consumedBuildingType);
    } else {
        m_ConsumedBuildingType.Empty();
        m_ConsumedBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206880
void Project_BuildingCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x229b8a0
void Project_BuildingCost::SetConsumedBuildingReference(const GameCore::Definition::Building * consumedBuildingReference) { m_ConsumedBuildingReference = consumedBuildingReference; }

// Linux XP2 RVA 0x229b8d0
void Project_BuildingCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }

// Linux XP2 RVA 0x231d590
void Project_BuildingCost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2242fe0
Project_BuildingCost::Project_BuildingCost() = default;

// Linux XP2 RVA 0x227eca0
// Linux XP2 RVA 0x227ecd0
Project_BuildingCost::~Project_BuildingCost() = default;

} // namespace GameCore::Definition

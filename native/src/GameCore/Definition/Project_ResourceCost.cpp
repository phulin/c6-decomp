#include "String/BasicT.inl"
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"

// Linux XP2 RVA 0x22435f0
void GameCore::Definition::Project_ResourceCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2243600
void GameCore::Definition::Project_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    this->m_StartProductionCost = startProductionCost;
}

// Linux XP2 RVA 0x229b990
int32 GameCore::Definition::Project_ResourceCost::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f2770
void GameCore::Definition::Project_ResourceCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285f6b0
int32 GameCore::Definition::Project_ResourceCost::GetStartProductionCost() const {
    return m_StartProductionCost;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206dc0
void Project_ResourceCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2206de0
void Project_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x229b9b0
void Project_ResourceCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }

// Linux XP2 RVA 0x229b9e0
void Project_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x231d610
void Project_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x285f690
const GameCore::Definition::Project * Project_ResourceCost::GetProjectReference() const { return m_ProjectReference; }

// Linux XP2 RVA 0x285f6a0
const GameCore::Definition::Resource * Project_ResourceCost::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x2243590
Project_ResourceCost::Project_ResourceCost() = default;

// Linux XP2 RVA 0x227edb0
// Linux XP2 RVA 0x227ede0
Project_ResourceCost::~Project_ResourceCost() = default;

} // namespace GameCore::Definition

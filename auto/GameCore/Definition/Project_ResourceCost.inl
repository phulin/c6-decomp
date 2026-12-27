#pragma once
#include "GameCore/Definition/Project_ResourceCost.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Project_ResourceCost::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_ResourceCost::SetStartProductionCost(int32 startProductionCost) {
    this->m_StartProductionCost = startProductionCost;
}
inline int32 GameCore::Definition::Project_ResourceCost::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_ResourceCost::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Project_ResourceCost::GetStartProductionCost() const {
    return m_StartProductionCost;
}
namespace GameCore::Definition {
inline void Project_ResourceCost::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Project_ResourceCost::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Project_ResourceCost::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_ResourceCost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline void Project_ResourceCost::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Project * Project_ResourceCost::GetProjectReference() const { return m_ProjectReference; }
}
namespace GameCore::Definition {
inline Project_ResourceCost::~Project_ResourceCost() = default;
}

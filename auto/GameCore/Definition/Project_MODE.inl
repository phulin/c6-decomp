#pragma once
#include "GameCore/Definition/Project_MODE.hpp"
#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Project_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_MODE::GetTypeHash() const {
    return m_ProjectTypeHash;
}
inline uint32 GameCore::Definition::Project_MODE::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}
namespace GameCore::Definition {
inline void Project_MODE::SetPrereqImprovement(const char * prereqImprovement) {
    if (prereqImprovement) {
        m_PrereqImprovement = prereqImprovement;
        m_PrereqImprovementHash = GameCore::Utilities::MakeHash(prereqImprovement);
    } else {
        m_PrereqImprovement.Clear();
        m_PrereqImprovementHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_MODE::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_MODE::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Clear();
        m_ResourceTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

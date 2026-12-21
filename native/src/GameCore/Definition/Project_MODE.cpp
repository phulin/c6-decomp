#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Project_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2243580
void GameCore::Definition::Project_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22f1f60
void GameCore::Definition::Project_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22f2490
uint32 GameCore::Definition::Project_MODE::GetTypeHash() const {
    return m_ProjectTypeHash;
}

// Linux XP2 RVA 0x285fe30
uint32 GameCore::Definition::Project_MODE::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206b60
void Project_MODE::SetPrereqImprovement(const char * prereqImprovement) {
    if (prereqImprovement) m_PrereqImprovement = prereqImprovement;
    else m_PrereqImprovement.Clear();
    m_PrereqImprovementHash = prereqImprovement ? GameCore::Utilities::MakeHash(prereqImprovement) : 0;
}

// Linux XP2 RVA 0x2206be0
void Project_MODE::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2206c20
void Project_MODE::SetResourceType(const char * resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.Clear();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x231d5d0
void Project_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d600
const char * Project_MODE::GetTypeName() const {
    return m_ProjectType.c_str();
}

// Linux XP2 RVA 0x2243500
Project_MODE::Project_MODE() = default;

// Linux XP2 RVA 0x227ed50
// Linux XP2 RVA 0x227ed90
Project_MODE::~Project_MODE() = default;

} // namespace GameCore::Definition

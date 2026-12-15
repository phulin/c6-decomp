#include "GameCore/Definition/Project_MODE.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206b60
void Project_MODE::SetPrereqImprovement(const char* prereqImprovement) {
    if (prereqImprovement) m_PrereqImprovement = prereqImprovement;
    else m_PrereqImprovement.reset();
    m_PrereqImprovementHash = prereqImprovement ? GameCore::Utilities::MakeHash(prereqImprovement) : 0;
}

// Linux XP2 RVA 0x2206be0
void Project_MODE::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2206c20
void Project_MODE::SetResourceType(const char* resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.reset();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x2243500
Project_MODE::Project_MODE() = default;

// Linux XP2 RVA 0x227ed50
// Linux XP2 RVA 0x227ed90
Project_MODE::~Project_MODE() = default;

// Linux XP2 RVA 0x231d5d0
void Project_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d600
const char* Project_MODE::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2243580
    void Project_MODE::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f1f60
    void Project_MODE::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x285fe30
    [[nodiscard]] std::uint32_t Project_MODE::GetResourceTypeHash() const { return m_ResourceTypeHash; }

    // Linux XP2 RVA 0x22f2490
    [[nodiscard]] std::uint32_t Project_MODE::GetTypeHash() const { return m_ProjectTypeHash; }

}

#include "GameCore/Definition/ProjectPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206700
void ProjectPrereq::SetPrereqProjectType(const char* prereqProjectType) {
    m_PrereqProjectType = prereqProjectType ? prereqProjectType : "";
}

// Linux XP2 RVA 0x2206720
void ProjectPrereq::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
}

// Linux XP2 RVA 0x2242d60
ProjectPrereq::ProjectPrereq() = default;

// Linux XP2 RVA 0x227ec50
// Linux XP2 RVA 0x227ec80
ProjectPrereq::~ProjectPrereq() = default;

// Linux XP2 RVA 0x231d6d0
void ProjectPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229aca0
    [[nodiscard]] std::int32_t ProjectPrereq::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2242dc0
    void ProjectPrereq::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f3db0
    void ProjectPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2242dd0
    void ProjectPrereq::SetMinimumPlayerInstances(std::int32_t minimumPlayerInstances) { m_MinimumPlayerInstances = minimumPlayerInstances; }

    // Linux XP2 RVA 0x229b810
    void ProjectPrereq::SetPrereqProjectReference(const Project* prereqProjectReference) { m_PrereqProjectReference = prereqProjectReference; }

    // Linux XP2 RVA 0x21d5fe0
    [[nodiscard]] const Project* ProjectPrereq::GetProjectReference() const { return m_ProjectReference; }

    // Linux XP2 RVA 0x229b840
    void ProjectPrereq::SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    // Linux XP2 RVA 0x1fe2920
    [[nodiscard]] const Project* ProjectPrereq::GetPrereqProjectReference() const { return m_PrereqProjectReference; }

    // Linux XP2 RVA 0x285fd60
    [[nodiscard]] std::int32_t ProjectPrereq::GetMinimumPlayerInstances() const { return m_MinimumPlayerInstances; }

}

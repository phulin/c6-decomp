#include "GameCore/Definition/project_prereq.hpp"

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

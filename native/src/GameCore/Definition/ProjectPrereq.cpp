#include "String/BasicT.inl"
#include "GameCore/Definition/ProjectPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project.hpp"

// Linux XP2 RVA 0x2242dc0
void GameCore::Definition::ProjectPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2242dd0
void GameCore::Definition::ProjectPrereq::SetMinimumPlayerInstances(int32 minimumPlayerInstances) {
    this->m_MinimumPlayerInstances = minimumPlayerInstances;
}

// Linux XP2 RVA 0x229aca0
int32 GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f3db0
void GameCore::Definition::ProjectPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285fd60
int32 GameCore::Definition::ProjectPrereq::GetMinimumPlayerInstances() const {
    return m_MinimumPlayerInstances;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe2920
const GameCore::Definition::Project * ProjectPrereq::GetPrereqProjectReference() const { return m_PrereqProjectReference; }

// Linux XP2 RVA 0x21d5fe0
const GameCore::Definition::Project * ProjectPrereq::GetProjectReference() const { return m_ProjectReference; }

// Linux XP2 RVA 0x2206700
void ProjectPrereq::SetPrereqProjectType(const char * prereqProjectType) {
    if (prereqProjectType) {
        m_PrereqProjectType = prereqProjectType;
    } else {
        m_PrereqProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2206720
void ProjectPrereq::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x229b810
void ProjectPrereq::SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference) { m_PrereqProjectReference = prereqProjectReference; }

// Linux XP2 RVA 0x229b840
void ProjectPrereq::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }

// Linux XP2 RVA 0x231d6d0
void ProjectPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2242d60
ProjectPrereq::ProjectPrereq() = default;

// Linux XP2 RVA 0x227ec50
// Linux XP2 RVA 0x227ec80
ProjectPrereq::~ProjectPrereq() = default;

} // namespace GameCore::Definition

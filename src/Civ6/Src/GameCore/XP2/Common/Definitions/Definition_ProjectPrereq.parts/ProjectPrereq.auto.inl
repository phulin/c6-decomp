#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProjectPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ProjectPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ProjectPrereq::SetMinimumPlayerInstances(int32 minimumPlayerInstances) {
    this->m_MinimumPlayerInstances = minimumPlayerInstances;
}
inline int32 GameCore::Definition::ProjectPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ProjectPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::ProjectPrereq::GetMinimumPlayerInstances() const {
    return m_MinimumPlayerInstances;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Project * ProjectPrereq::GetPrereqProjectReference() const { return m_PrereqProjectReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Project * ProjectPrereq::GetProjectReference() const { return m_ProjectReference; }
}
namespace GameCore::Definition {
inline void ProjectPrereq::SetPrereqProjectType(const char * prereqProjectType) {
    if (prereqProjectType) {
        m_PrereqProjectType = prereqProjectType;
    } else {
        m_PrereqProjectType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProjectPrereq::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ProjectPrereq::SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference) { m_PrereqProjectReference = prereqProjectReference; }
}
namespace GameCore::Definition {
inline void ProjectPrereq::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void ProjectPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

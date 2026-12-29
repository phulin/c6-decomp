#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class ProjectPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_MinimumPlayerInstances;
    ::String::Basic m_PrereqProjectType;
    ::String::Basic m_ProjectType;
    const GameCore::Definition::Project * m_PrereqProjectReference;
    const GameCore::Definition::Project * m_ProjectReference;
public:
    // XP2 declaration 0x2242d60
    ProjectPrereq() = default;
    // XP2 declaration 0x227ec50
    // XP2 declaration 0x227ec80
    ProjectPrereq(const GameCore::Definition::ProjectPrereq &);
    ProjectPrereq(GameCore::Definition::ProjectPrereq &&);
    GameCore::Definition::ProjectPrereq & operator=(const GameCore::Definition::ProjectPrereq &);
    GameCore::Definition::ProjectPrereq & operator=(GameCore::Definition::ProjectPrereq &&);
    // XP2 declaration 0x229aca0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2242dc0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f3db0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x285fd60
    int32 GetMinimumPlayerInstances() const;
    // XP2 declaration 0x2242dd0
    void SetMinimumPlayerInstances(int32 minimumPlayerInstances);
    const char * GetPrereqProjectType() const;
    // XP2 declaration 0x2206700
    void SetPrereqProjectType(const char * prereqProjectType);
    const char * GetProjectType() const;
    // XP2 declaration 0x2206720
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x1fe2920
    const GameCore::Definition::Project * GetPrereqProjectReference() const;
    // XP2 declaration 0x229b810
    void SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference);
    // XP2 declaration 0x21d5fe0
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b840
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d6d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ProjectPrereq; }

namespace GameCore::Definition {

class ProjectPrereqCollectionBuilder {
public:
    // XP2 declaration 0x2206740
    static GameCore::Definition::ProjectPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206800
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206810
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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
inline void ProjectPrereq::SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference) { m_PrereqProjectReference = prereqProjectReference; }
}
namespace GameCore::Definition {
inline void ProjectPrereq::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void ProjectPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2206820
void ResolveReferences_ProjectPrereqPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & projectPrereq, const GameCore::Definition::ProjectCollection & projectDefinitions);
// XP2 declaration 0x2206830
void ResolveReferences_ProjectPrereqProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ProjectPrereqCollection & projectPrereq, const GameCore::Definition::ProjectCollection & projectDefinitions);

} // namespace GameCore::Definition

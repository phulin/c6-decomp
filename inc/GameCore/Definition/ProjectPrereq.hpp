#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~ProjectPrereq();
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

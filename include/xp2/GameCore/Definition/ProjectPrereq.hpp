#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ProjectPrereq : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21d5fe0
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x2206700
    void SetPrereqProjectType(const char * prereqProjectType);
    // XP2 declaration 0x2206720
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2242d60
    ProjectPrereq();
    // XP2 declaration 0x2242dc0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2242dd0
    void SetMinimumPlayerInstances(int32_t minimumPlayerInstances);
    // XP2 declaration 0x227ec50
    // XP2 declaration 0x227ec80
    virtual ~ProjectPrereq();
    // XP2 declaration 0x229aca0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x229b810
    void SetPrereqProjectReference(const GameCore::Definition::Project * prereqProjectReference);
    // XP2 declaration 0x229b840
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x22f3db0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231d6d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_MinimumPlayerInstances;  // 0x18
    String::Basic m_PrereqProjectType;  // 0x20
    String::Basic m_ProjectType;  // 0x28
    const GameCore::Definition::Project * m_PrereqProjectReference;  // 0x30
    const GameCore::Definition::Project * m_ProjectReference;  // 0x38
};

} // namespace xp2::GameCore::Definition

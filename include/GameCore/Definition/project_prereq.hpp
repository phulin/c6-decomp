#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class ProjectPrereq : public IProperties {
public:
    const Project* m_PrereqProjectReference{};

    // Linux XP2 RVA 0x1fe2920
    [[nodiscard]] const Project* GetPrereqProjectReference() const { return m_PrereqProjectReference; }

    std::int32_t m_MinimumPlayerInstances{};

    // Linux XP2 RVA 0x285fd60
    [[nodiscard]] std::int32_t GetMinimumPlayerInstances() const { return m_MinimumPlayerInstances; }

public:
    // XP2 declaration 0x21d5fe0
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x2206700
    void SetPrereqProjectType(const char * prereqProjectType);
    // XP2 declaration 0x2206720
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2242d60
    static void Construct();
    // XP2 declaration 0x2242dc0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2242dd0
    void SetMinimumPlayerInstances(int32_t minimumPlayerInstances);
    // XP2 declaration 0x227ec50
    // XP2 declaration 0x227ec80
    void Destruct();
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
};
}

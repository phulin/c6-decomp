#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ProjectPrereq : public IProperties {
public:
    std::string m_PrereqProjectType{};
    std::string m_ProjectType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Project* m_ProjectReference{};

    // Linux XP2 RVA 0x229aca0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2242dc0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f3db0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2242dd0
    void SetMinimumPlayerInstances(std::int32_t minimumPlayerInstances) { m_MinimumPlayerInstances = minimumPlayerInstances; }
    // Linux XP2 RVA 0x229b810
    void SetPrereqProjectReference(const Project* prereqProjectReference) { m_PrereqProjectReference = prereqProjectReference; }
    // Linux XP2 RVA 0x21d5fe0
    [[nodiscard]] const Project* GetProjectReference() const { return m_ProjectReference; }
    // Linux XP2 RVA 0x229b840
    void SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    const Project* m_PrereqProjectReference{};

    // Linux XP2 RVA 0x1fe2920
    [[nodiscard]] const Project* GetPrereqProjectReference() const { return m_PrereqProjectReference; }

    std::int32_t m_MinimumPlayerInstances{};

    // Linux XP2 RVA 0x285fd60
    [[nodiscard]] std::int32_t GetMinimumPlayerInstances() const { return m_MinimumPlayerInstances; }

    void SetPrereqProjectType(const char * prereqProjectType);
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2242d60
    static void Construct();
    // XP2 declaration 0x227ec50
    // XP2 declaration 0x227ec80
    void Destruct();
    // XP2 declaration 0x231d6d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

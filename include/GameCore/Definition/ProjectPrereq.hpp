#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class ProjectPrereq : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_MinimumPlayerInstances{};
    std::string m_PrereqProjectType{};
    std::string m_ProjectType{};
    const Project* m_PrereqProjectReference{};
    const Project* m_ProjectReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetMinimumPlayerInstances(std::int32_t minimumPlayerInstances);
    void SetPrereqProjectReference(const Project* prereqProjectReference);
    [[nodiscard]] const Project* GetProjectReference() const;
    void SetProjectReference(const Project* projectReference);

    [[nodiscard]] const Project* GetPrereqProjectReference() const;

    [[nodiscard]] std::int32_t GetMinimumPlayerInstances() const;

    void SetPrereqProjectType(const char * prereqProjectType);
    void SetProjectType(const char * projectType);
    ProjectPrereq();
    ~ProjectPrereq() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

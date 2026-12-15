#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_MODE : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ProjectTypeHash{};
    std::uint32_t m_PrereqImprovementHash{};
    std::uint32_t m_ResourceTypeHash{};
    std::string m_ProjectType{};
    std::optional<std::string> m_PrereqImprovement{};
    std::optional<std::string> m_ResourceType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);

    [[nodiscard]] std::uint32_t GetResourceTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetPrereqImprovement(const char * prereqImprovement);
    void SetProjectType(const char * projectType);
    void SetResourceType(const char * resourceType);
    Project_MODE();
    ~Project_MODE() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

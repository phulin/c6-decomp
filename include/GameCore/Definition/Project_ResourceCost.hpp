#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_ResourceCost : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_StartProductionCost{};
    std::string m_ProjectType{};
    std::string m_ResourceType{};
    const Project* m_ProjectReference{};
    const Resource* m_ResourceReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetStartProductionCost(std::int32_t startProductionCost);
    void SetProjectReference(const Project* projectReference);
    void SetResourceReference(const Resource* resourceReference);

    [[nodiscard]] const Project* GetProjectReference() const;
    [[nodiscard]] const Resource* GetResourceReference() const;

    [[nodiscard]] std::int32_t GetStartProductionCost() const;

    void SetProjectType(const char * projectType);
    void SetResourceType(const char * resourceType);
    Project_ResourceCost();
    ~Project_ResourceCost() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

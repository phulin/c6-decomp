#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_BuildingCost : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_ConsumedBuildingTypeHash{};
    std::uint32_t m_ProjectTypeHash{};
    std::string m_ConsumedBuildingType{};
    std::string m_ProjectType{};
    const Building* m_ConsumedBuildingReference{};
    const Project* m_ProjectReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetConsumedBuildingReference(const Building* consumedBuildingReference);
    void SetProjectReference(const Project* projectReference);

    [[nodiscard]] const Building* GetConsumedBuildingReference() const;

    [[nodiscard]] std::uint32_t GetProjectTypeHash() const;

    void SetConsumedBuildingType(const char * consumedBuildingType);
    void SetProjectType(const char * projectType);
    Project_BuildingCost();
    ~Project_BuildingCost() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

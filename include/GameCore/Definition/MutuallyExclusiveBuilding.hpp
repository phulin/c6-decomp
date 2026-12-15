#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MutuallyExclusiveBuilding : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_Building{};
    std::string m_MutuallyExclusiveBuilding{};
    const Building* m_BuildingReference{};
    const Building* m_MutuallyExclusiveBuildingReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBuildingReference(const Building* buildingReference);
    void SetMutuallyExclusiveBuildingReference(const Building* mutuallyExclusiveBuildingReference);

    [[nodiscard]] const Building* GetMutuallyExclusiveBuildingReference() const;

    void SetBuilding(const char * building);
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    MutuallyExclusiveBuilding();
    ~MutuallyExclusiveBuilding() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

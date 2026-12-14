#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

    // Linux XP2 RVA 0x22854d0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223f550
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e8830
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2299e30
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }
    // Linux XP2 RVA 0x2299e60
    void SetMutuallyExclusiveBuildingReference(const Building* mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = mutuallyExclusiveBuildingReference; }

    // Linux XP2 RVA 0x1fe5320
    [[nodiscard]] const Building* GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

    void SetBuilding(const char * building);
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    MutuallyExclusiveBuilding();
    ~MutuallyExclusiveBuilding() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

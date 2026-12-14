#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class MutuallyExclusiveBuilding : public IProperties {
public:
    std::string m_Building{};
    std::string m_MutuallyExclusiveBuilding{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Building* m_BuildingReference{};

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

    const Building* m_MutuallyExclusiveBuildingReference{};

    // Linux XP2 RVA 0x1fe5320
    [[nodiscard]] const Building* GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

    void SetBuilding(const char * building);
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    // XP2 declaration 0x223f4f0
    static void Construct();
    // XP2 declaration 0x227e180
    // XP2 declaration 0x227e1b0
    void Destruct();
    // XP2 declaration 0x231d0d0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

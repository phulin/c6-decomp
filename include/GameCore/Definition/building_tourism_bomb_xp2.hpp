#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_TourismBomb_XP2 : public IProperties {
public:
    std::string m_BuildingType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Building* m_BuildingReference{};

    // Linux XP2 RVA 0x2287b10
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2227860
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b20f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2227870
    void SetTourismBombValue(std::int32_t tourismBombValue) { m_TourismBombValue = tourismBombValue; }
    // Linux XP2 RVA 0x2287b30
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    std::uint32_t m_BuildingTypeHash{};
    std::int32_t m_TourismBombValue{};

    // Linux XP2 RVA 0x2bf3c50
    [[nodiscard]] std::int32_t GetTourismBombValue() const { return m_TourismBombValue; }
    // Linux XP2 RVA 0x22b2620
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_BuildingTypeHash; }

    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2227820
    static void Construct();
    // XP2 declaration 0x2279680
    // XP2 declaration 0x22796b0
    void Destruct();
    // XP2 declaration 0x231b040
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}

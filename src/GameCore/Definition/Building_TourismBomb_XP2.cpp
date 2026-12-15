#include "GameCore/Definition/Building_TourismBomb_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ee260
void Building_TourismBomb_XP2::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x2227820
Building_TourismBomb_XP2::Building_TourismBomb_XP2() = default;

// Linux XP2 RVA 0x2279680
// Linux XP2 RVA 0x22796b0
Building_TourismBomb_XP2::~Building_TourismBomb_XP2() = default;

// Linux XP2 RVA 0x231b040
void Building_TourismBomb_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b070
const char* Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2287b10
    [[nodiscard]] std::int32_t Building_TourismBomb_XP2::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2227860
    void Building_TourismBomb_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b20f0
    void Building_TourismBomb_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2227870
    void Building_TourismBomb_XP2::SetTourismBombValue(std::int32_t tourismBombValue) { m_TourismBombValue = tourismBombValue; }

    // Linux XP2 RVA 0x2287b30
    void Building_TourismBomb_XP2::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x2bf3c50
    [[nodiscard]] std::int32_t Building_TourismBomb_XP2::GetTourismBombValue() const { return m_TourismBombValue; }

    // Linux XP2 RVA 0x22b2620
    [[nodiscard]] std::uint32_t Building_TourismBomb_XP2::GetTypeHash() const { return m_BuildingTypeHash; }

}

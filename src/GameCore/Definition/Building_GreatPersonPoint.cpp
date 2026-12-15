#include "GameCore/Definition/Building_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edcf0
void Building_GreatPersonPoint::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
}

// Linux XP2 RVA 0x21edd10
void Building_GreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x22270b0
Building_GreatPersonPoint::Building_GreatPersonPoint() = default;

// Linux XP2 RVA 0x2279540
// Linux XP2 RVA 0x2279570
Building_GreatPersonPoint::~Building_GreatPersonPoint() = default;

// Linux XP2 RVA 0x231b010
void Building_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2284dd0
    [[nodiscard]] std::int32_t Building_GreatPersonPoint::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2227110
    void Building_GreatPersonPoint::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b17d0
    void Building_GreatPersonPoint::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2227120
    void Building_GreatPersonPoint::SetPointsPerTurn(std::int32_t pointsPerTurn) { m_PointsPerTurn = pointsPerTurn; }

    // Linux XP2 RVA 0x2287610
    void Building_GreatPersonPoint::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x22876a0
    void Building_GreatPersonPoint::SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    // Linux XP2 RVA 0x2b146a0
    [[nodiscard]] const Building* Building_GreatPersonPoint::GetBuildingReference() const { return m_BuildingReference; }

    // Linux XP2 RVA 0x21d52a0
    [[nodiscard]] const GreatPersonClass* Building_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    // Linux XP2 RVA 0x21d52b0
    [[nodiscard]] std::int32_t Building_GreatPersonPoint::GetPointsPerTurn() const { return m_PointsPerTurn; }

}

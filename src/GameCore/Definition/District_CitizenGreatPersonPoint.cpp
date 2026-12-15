#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5690
void District_CitizenGreatPersonPoint::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f56b0
void District_CitizenGreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x2230410
District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint() = default;

// Linux XP2 RVA 0x227b190
// Linux XP2 RVA 0x227b1c0
District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint() = default;

// Linux XP2 RVA 0x231baa0
void District_CitizenGreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228dd40
    [[nodiscard]] std::int32_t District_CitizenGreatPersonPoint::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2230470
    void District_CitizenGreatPersonPoint::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c3950
    void District_CitizenGreatPersonPoint::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2230480
    void District_CitizenGreatPersonPoint::SetPointsPerTurn(std::int32_t pointsPerTurn) { m_PointsPerTurn = pointsPerTurn; }

    // Linux XP2 RVA 0x228faf0
    void District_CitizenGreatPersonPoint::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x228fb20
    void District_CitizenGreatPersonPoint::SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    // Linux XP2 RVA 0x2b14650
    [[nodiscard]] const District* District_CitizenGreatPersonPoint::GetDistrictReference() const { return m_DistrictReference; }

    // Linux XP2 RVA 0x2b14660
    [[nodiscard]] const GreatPersonClass* District_CitizenGreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    // Linux XP2 RVA 0x2b14670
    [[nodiscard]] std::int32_t District_CitizenGreatPersonPoint::GetPointsPerTurn() const { return m_PointsPerTurn; }

}

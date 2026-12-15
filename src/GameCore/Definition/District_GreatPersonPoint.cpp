#include "GameCore/Definition/District_GreatPersonPoint.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5930
void District_GreatPersonPoint::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f5950
void District_GreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x2230910
District_GreatPersonPoint::District_GreatPersonPoint() = default;

// Linux XP2 RVA 0x227b230
// Linux XP2 RVA 0x227b260
District_GreatPersonPoint::~District_GreatPersonPoint() = default;

// Linux XP2 RVA 0x231bac0
void District_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228e7c0
    [[nodiscard]] std::int32_t District_GreatPersonPoint::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2230970
    void District_GreatPersonPoint::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c3f50
    void District_GreatPersonPoint::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2230980
    void District_GreatPersonPoint::SetPointsPerTurn(std::int32_t pointsPerTurn) { m_PointsPerTurn = pointsPerTurn; }

    // Linux XP2 RVA 0x228fbf0
    void District_GreatPersonPoint::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x228fc20
    void District_GreatPersonPoint::SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    // Linux XP2 RVA 0x2b14600
    [[nodiscard]] const District* District_GreatPersonPoint::GetDistrictReference() const { return m_DistrictReference; }

    // Linux XP2 RVA 0x21d5950
    [[nodiscard]] const GreatPersonClass* District_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    // Linux XP2 RVA 0x21d5960
    [[nodiscard]] std::int32_t District_GreatPersonPoint::GetPointsPerTurn() const { return m_PointsPerTurn; }

}

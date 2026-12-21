#include "String/BasicT.inl"
#include "GameCore/Definition/District_CitizenGreatPersonPoint.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

// Linux XP2 RVA 0x2230470
void GameCore::Definition::District_CitizenGreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2230480
void GameCore::Definition::District_CitizenGreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}

// Linux XP2 RVA 0x228dd40
int32 GameCore::Definition::District_CitizenGreatPersonPoint::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c3950
void GameCore::Definition::District_CitizenGreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b14670
int32 GameCore::Definition::District_CitizenGreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5690
void District_CitizenGreatPersonPoint::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f56b0
void District_CitizenGreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x228faf0
void District_CitizenGreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x228fb20
void District_CitizenGreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

// Linux XP2 RVA 0x231baa0
void District_CitizenGreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2b14650
const GameCore::Definition::District * District_CitizenGreatPersonPoint::GetDistrictReference() const { return m_DistrictReference; }

// Linux XP2 RVA 0x2b14660
const GameCore::Definition::GreatPersonClass * District_CitizenGreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x2230410
District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint() = default;

// Linux XP2 RVA 0x227b190
// Linux XP2 RVA 0x227b1c0
District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint() = default;

} // namespace GameCore::Definition

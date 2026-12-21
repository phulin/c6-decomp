#include "String/BasicT.inl"
#include "GameCore/Definition/District_GreatPersonPoint.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

// Linux XP2 RVA 0x21d5960
int32 GameCore::Definition::District_GreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}

// Linux XP2 RVA 0x2230970
void GameCore::Definition::District_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2230980
void GameCore::Definition::District_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}

// Linux XP2 RVA 0x228e7c0
int32 GameCore::Definition::District_GreatPersonPoint::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c3f50
void GameCore::Definition::District_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5950
const GameCore::Definition::GreatPersonClass * District_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x21f5930
void District_GreatPersonPoint::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5950
void District_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x228fbf0
void District_GreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x228fc20
void District_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

// Linux XP2 RVA 0x231bac0
void District_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2b14600
const GameCore::Definition::District * District_GreatPersonPoint::GetDistrictReference() const { return m_DistrictReference; }

// Linux XP2 RVA 0x2230910
District_GreatPersonPoint::District_GreatPersonPoint() = default;

// Linux XP2 RVA 0x227b230
// Linux XP2 RVA 0x227b260
District_GreatPersonPoint::~District_GreatPersonPoint() = default;

} // namespace GameCore::Definition

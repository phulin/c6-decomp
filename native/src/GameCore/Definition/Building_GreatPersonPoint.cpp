#include "String/BasicT.inl"
#include "GameCore/Definition/Building_GreatPersonPoint.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"

// Linux XP2 RVA 0x21d52b0
int32 GameCore::Definition::Building_GreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}

// Linux XP2 RVA 0x2227110
void GameCore::Definition::Building_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2227120
void GameCore::Definition::Building_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}

// Linux XP2 RVA 0x2284dd0
int32 GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b17d0
void GameCore::Definition::Building_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d52a0
const GameCore::Definition::GreatPersonClass * Building_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x21edcf0
void Building_GreatPersonPoint::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
    } else {
        m_BuildingType.Empty();
    }
}

// Linux XP2 RVA 0x21edd10
void Building_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x2287610
void Building_GreatPersonPoint::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x22876a0
void Building_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

// Linux XP2 RVA 0x231b010
void Building_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2b146a0
const GameCore::Definition::Building * Building_GreatPersonPoint::GetBuildingReference() const { return m_BuildingReference; }

// Linux XP2 RVA 0x22270b0
Building_GreatPersonPoint::Building_GreatPersonPoint() = default;

// Linux XP2 RVA 0x2279540
// Linux XP2 RVA 0x2279570
Building_GreatPersonPoint::~Building_GreatPersonPoint() = default;

} // namespace GameCore::Definition

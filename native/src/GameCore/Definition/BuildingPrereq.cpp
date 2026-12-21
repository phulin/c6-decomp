#include "String/BasicT.inl"
#include "GameCore/Definition/BuildingPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"

// Linux XP2 RVA 0x2226a30
void GameCore::Definition::BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22874a0
int32 GameCore::Definition::BuildingPrereq::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b4550
void GameCore::Definition::BuildingPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed800
void BuildingPrereq::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}

// Linux XP2 RVA 0x21ed820
void BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    if (prereqBuilding) {
        m_PrereqBuilding = prereqBuilding;
    } else {
        m_PrereqBuilding.Empty();
    }
}

// Linux XP2 RVA 0x22874c0
void BuildingPrereq::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }

// Linux XP2 RVA 0x22874f0
void BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }

// Linux XP2 RVA 0x231b160
void BuildingPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x22269d0
BuildingPrereq::BuildingPrereq() = default;

// Linux XP2 RVA 0x2279400
// Linux XP2 RVA 0x2279430
BuildingPrereq::~BuildingPrereq() = default;

} // namespace GameCore::Definition

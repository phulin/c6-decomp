#include "String/BasicT.inl"
#include "GameCore/Definition/Unit_BuildingPrereq.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Unit.hpp"

// Linux XP2 RVA 0x2277010
void GameCore::Definition::Unit_BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277020
void GameCore::Definition::Unit_BuildingPrereq::SetNumSupported(int32 numSupported) {
    this->m_NumSupported = numSupported;
}

// Linux XP2 RVA 0x230fed0
void GameCore::Definition::Unit_BuildingPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2325770
int32 GameCore::Definition::Unit_BuildingPrereq::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2869270
int32 GameCore::Definition::Unit_BuildingPrereq::GetNumSupported() const {
    return m_NumSupported;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e370
void Unit_BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    if (prereqBuilding) {
        m_PrereqBuilding = prereqBuilding;
    } else {
        m_PrereqBuilding.Empty();
    }
}

// Linux XP2 RVA 0x221e390
void Unit_BuildingPrereq::SetUnit(const char * unit) {
    if (unit) {
        m_Unit = unit;
    } else {
        m_Unit.Empty();
    }
}

// Linux XP2 RVA 0x231ecf0
void Unit_BuildingPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2325790
void Unit_BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }

// Linux XP2 RVA 0x23257c0
void Unit_BuildingPrereq::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }

// Linux XP2 RVA 0x2869280
const GameCore::Definition::Building * Unit_BuildingPrereq::GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }

// Linux XP2 RVA 0x2276fb0
Unit_BuildingPrereq::Unit_BuildingPrereq() = default;

// Linux XP2 RVA 0x2281a90
// Linux XP2 RVA 0x2281ac0
Unit_BuildingPrereq::~Unit_BuildingPrereq() = default;

} // namespace GameCore::Definition

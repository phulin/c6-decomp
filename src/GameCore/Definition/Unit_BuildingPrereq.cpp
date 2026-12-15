#include "GameCore/Definition/Unit_BuildingPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e370
void Unit_BuildingPrereq::SetPrereqBuilding(const char* prereqBuilding) {
    m_PrereqBuilding = prereqBuilding ? prereqBuilding : "";
}

// Linux XP2 RVA 0x221e390
void Unit_BuildingPrereq::SetUnit(const char* unit) {
    m_Unit = unit ? unit : "";
}

// Linux XP2 RVA 0x2276fb0
Unit_BuildingPrereq::Unit_BuildingPrereq() = default;

// Linux XP2 RVA 0x2281a90
// Linux XP2 RVA 0x2281ac0
Unit_BuildingPrereq::~Unit_BuildingPrereq() = default;

// Linux XP2 RVA 0x231ecf0
void Unit_BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2325770
    [[nodiscard]] std::int32_t Unit_BuildingPrereq::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2277010
    void Unit_BuildingPrereq::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230fed0
    void Unit_BuildingPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2277020
    void Unit_BuildingPrereq::SetNumSupported(std::int32_t numSupported) { m_NumSupported = numSupported; }

    // Linux XP2 RVA 0x2325790
    void Unit_BuildingPrereq::SetPrereqBuildingReference(const Building* prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }

    // Linux XP2 RVA 0x23257c0
    void Unit_BuildingPrereq::SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    // Linux XP2 RVA 0x2869280
    [[nodiscard]] const Building* Unit_BuildingPrereq::GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }

    // Linux XP2 RVA 0x2869270
    [[nodiscard]] std::int32_t Unit_BuildingPrereq::GetNumSupported() const { return m_NumSupported; }

}

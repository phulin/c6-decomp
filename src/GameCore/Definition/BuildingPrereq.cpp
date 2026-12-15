#include "GameCore/Definition/BuildingPrereq.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed800
void BuildingPrereq::SetBuilding(const char* building) {
    m_Building = building ? building : "";
}

// Linux XP2 RVA 0x21ed820
void BuildingPrereq::SetPrereqBuilding(const char* prereqBuilding) {
    m_PrereqBuilding = prereqBuilding ? prereqBuilding : "";
}

// Linux XP2 RVA 0x22269d0
BuildingPrereq::BuildingPrereq() = default;

// Linux XP2 RVA 0x2279400
// Linux XP2 RVA 0x2279430
BuildingPrereq::~BuildingPrereq() = default;

// Linux XP2 RVA 0x231b160
void BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22874a0
    [[nodiscard]] std::int32_t BuildingPrereq::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2226a30
    void BuildingPrereq::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22b4550
    void BuildingPrereq::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22874c0
    void BuildingPrereq::SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }

    // Linux XP2 RVA 0x22874f0
    void BuildingPrereq::SetPrereqBuildingReference(const Building* prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }

    [[nodiscard]] const Building* BuildingPrereq::building_reference() const { return m_BuildingReference; }

    [[nodiscard]] const Building* BuildingPrereq::prereq_building_reference() const { return m_PrereqBuildingReference; }

}

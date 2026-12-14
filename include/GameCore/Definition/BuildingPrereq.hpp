#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class BuildingPrereq : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x22874a0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2226a30
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22b4550
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22874c0
    void SetBuildingReference(const Building* buildingReference) { m_BuildingReference = buildingReference; }
    // Linux XP2 RVA 0x22874f0
    void SetPrereqBuildingReference(const Building* prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }

    // XP2 declaration 0x21ed800
    void SetBuilding(const char * building);
    // XP2 declaration 0x21ed820
    void SetPrereqBuilding(const char * prereqBuilding);
    BuildingPrereq();
    virtual ~BuildingPrereq();
    // XP2 declaration 0x231b160
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_Building;  // 0x18
    std::string m_PrereqBuilding;  // 0x20
    const Building* m_BuildingReference;  // 0x28
    const Building* m_PrereqBuildingReference;  // 0x30
};

} // namespace GameCore::Definition

#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <string>

namespace GameCore::Definition {

class BuildingPrereq : public GameCore::Definition::IProperties {
public:
    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetBuildingReference(const Building* buildingReference);
    void SetPrereqBuildingReference(const Building* prereqBuildingReference);

    void SetBuilding(const char * building);
    void SetPrereqBuilding(const char * prereqBuilding);
    BuildingPrereq();
    virtual ~BuildingPrereq();
    void ResolveProperties(Database::IDatabaseQuery1 * db);

    [[nodiscard]] const Building* building_reference() const;
    [[nodiscard]] const Building* prereq_building_reference() const;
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

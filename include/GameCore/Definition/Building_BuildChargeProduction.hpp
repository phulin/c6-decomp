#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class Building_BuildChargeProduction : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PercentProductionPerCharge{};
    std::string m_BuildingType{};
    std::string m_UnitType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPercentProductionPerCharge(std::int32_t percentProductionPerCharge);

    [[nodiscard]] const char* GetBuildingType() const;
    [[nodiscard]] const char* GetUnitType() const;

    [[nodiscard]] std::int32_t GetPercentProductionPerCharge() const;

    void SetBuildingType(const char * buildingType);
    void SetUnitType(const char * unitType);
    Building_BuildChargeProduction();
    ~Building_BuildChargeProduction() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

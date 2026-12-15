#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

namespace GameCore::Definition {
class District_BuildChargeProduction : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::int32_t m_PercentProductionPerCharge{};
    std::string m_DistrictType{};
    std::string m_UnitType{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPercentProductionPerCharge(std::int32_t percentProductionPerCharge);

    [[nodiscard]] const char* GetDistrictType() const;
    [[nodiscard]] const char* GetUnitType() const;

    [[nodiscard]] std::int32_t GetPercentProductionPerCharge() const;

    void SetDistrictType(const char * districtType);
    void SetUnitType(const char * unitType);
    District_BuildChargeProduction();
    ~District_BuildChargeProduction() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

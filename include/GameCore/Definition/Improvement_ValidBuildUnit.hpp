#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidBuildUnit : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::string m_ImprovementType{};
    std::string m_UnitType{};
    bool m_ConsumesCharge{};
    bool m_ValidRepairOnly{};
    const Unit* m_UnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsConsumesCharge(bool consumesCharge);
    void SetIsValidRepairOnly(bool validRepairOnly);
    void SetUnitReference(const Unit* unitReference);

    [[nodiscard]] const Unit* GetUnitReference() const;
    [[nodiscard]] bool IsConsumesCharge() const;
    [[nodiscard]] bool IsValidRepairOnly() const;

    void SetImprovementType(const char * improvementType);
    void SetUnitType(const char * unitType);
    Improvement_ValidBuildUnit();
    ~Improvement_ValidBuildUnit() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Improvement_ValidBuildUnit : public IProperties {
public:
    std::string m_ImprovementType{};
    std::string m_UnitType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2297f70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223c9b0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22dfff0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x223c9c0
    void SetIsConsumesCharge(bool consumesCharge) { m_ConsumesCharge = consumesCharge; }
    // Linux XP2 RVA 0x223c9d0
    void SetIsValidRepairOnly(bool validRepairOnly) { m_ValidRepairOnly = validRepairOnly; }
    // Linux XP2 RVA 0x2298d80
    void SetUnitReference(const Unit* unitReference) { m_UnitReference = unitReference; }

    bool m_ConsumesCharge{};
    bool m_ValidRepairOnly{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x21d6910
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x21d5ed0
    [[nodiscard]] bool IsConsumesCharge() const { return m_ConsumesCharge; }
    // Linux XP2 RVA 0x2daa6f0
    [[nodiscard]] bool IsValidRepairOnly() const { return m_ValidRepairOnly; }

    void SetImprovementType(const char * improvementType);
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x223c950
    static void Construct();
    // XP2 declaration 0x227d870
    // XP2 declaration 0x227d8a0
    void Destruct();
    // XP2 declaration 0x231cb50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

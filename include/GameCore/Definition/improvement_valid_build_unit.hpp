#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidBuildUnit : public IProperties {
public:
    bool m_ConsumesCharge{};
    bool m_ValidRepairOnly{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x21d6910
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }
    // Linux XP2 RVA 0x21d5ed0
    [[nodiscard]] bool IsConsumesCharge() const { return m_ConsumesCharge; }
    // Linux XP2 RVA 0x2daa6f0
    [[nodiscard]] bool IsValidRepairOnly() const { return m_ValidRepairOnly; }

public:
    // XP2 declaration 0x2200780
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x22007a0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x223c950
    static void Construct();
    // XP2 declaration 0x223c9b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223c9c0
    void SetIsConsumesCharge(bool consumesCharge);
    // XP2 declaration 0x223c9d0
    void SetIsValidRepairOnly(bool validRepairOnly);
    // XP2 declaration 0x227d870
    // XP2 declaration 0x227d8a0
    void Destruct();
    // XP2 declaration 0x2297f70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2298d80
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x22dfff0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cb50
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}

#pragma once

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

};
}

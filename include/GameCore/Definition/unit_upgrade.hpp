#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitUpgrade : public IProperties {
public:
    const Unit* m_UpgradeUnitReference{};

    // Linux XP2 RVA 0x285fa30
    [[nodiscard]] const Unit* GetUpgradeUnitReference() const { return m_UpgradeUnitReference; }

};
}

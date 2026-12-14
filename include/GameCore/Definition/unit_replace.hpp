#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitReplace : public IProperties {
public:
    const Unit* m_BaseUnitReference{};
    const Unit* m_ReplacementUnitReference{};

    // Linux XP2 RVA 0x294d1f0
    [[nodiscard]] const Unit* GetBaseUnitReference() const { return m_BaseUnitReference; }
    // Linux XP2 RVA 0x26aeb80
    [[nodiscard]] const Unit* GetReplacementUnitReference() const { return m_ReplacementUnitReference; }

};
}

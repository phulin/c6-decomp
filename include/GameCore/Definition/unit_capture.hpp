#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class UnitCapture : public IProperties {
public:
    const Unit* m_BecomeUnitReference{};

    // Linux XP2 RVA 0x21d65e0
    [[nodiscard]] const Unit* GetBecomeUnitReference() const { return m_BecomeUnitReference; }

};
}

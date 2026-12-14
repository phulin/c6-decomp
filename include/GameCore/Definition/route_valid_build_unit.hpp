#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Route_ValidBuildUnit : public IProperties {
public:
    const Route* m_RouteReference{};
    const Unit* m_UnitReference{};

    // Linux XP2 RVA 0x2d992c0
    [[nodiscard]] const Route* GetRouteReference() const { return m_RouteReference; }
    // Linux XP2 RVA 0x2d992b0
    [[nodiscard]] const Unit* GetUnitReference() const { return m_UnitReference; }

};
}

#pragma once

#include "Libraries.hpp"

namespace GameEffects { class PlotYieldData; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"

namespace GameEffects {

class IPlotYieldsInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x2459c20
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual GameEffects::PlotYieldData & EditPlotYields() = 0;
    virtual const GameEffects::PlotYieldData & GetPlotYields() const = 0;
};

} // namespace GameEffects

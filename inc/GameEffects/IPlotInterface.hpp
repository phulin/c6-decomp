#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/ModifierObjectInterfaceTypeId.hpp"
#include "GameEffects/PlotIndex.hpp"
#include "GameEffects/PlotReference.hpp"

namespace GameEffects {

class IPlotInterface : public GameEffects::IModifierObjectInterface {
public:
    // XP2 declaration 0x24652c0
    static GameEffects::ModifierObjectInterfaceTypeId GetInterfaceTypeId();
    virtual const GameEffects::PlotReference GetPlot() const = 0;
    virtual const GameEffects::PlotIndex GetPlotIndex() const = 0;
    virtual const GameCore::PlotCoord GetPlotLocation() const = 0;
    virtual bool IsFixedLocation() const = 0;
};

} // namespace GameEffects

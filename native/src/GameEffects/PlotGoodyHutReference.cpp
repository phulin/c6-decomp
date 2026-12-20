#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameCore/Map/Plot/Instance.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23de1d0
PlotGoodyHutReference::PlotGoodyHutReference()
    : Plot(nullptr), eGoodyHut{-1} {}

// Linux XP2 RVA 0x23de1e0
PlotGoodyHutReference::PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody)
    : Plot(const_cast<PlotReference>(plot)), eGoodyHut(goody) {}

// Linux XP2 RVA 0x242f410
GameEffects::PlotGoodyHutReference PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    return {plot, goody};
}

} // namespace GameEffects

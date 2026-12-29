#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "au/GameEffects/PlotGoodyHutReference.cpp.h"

namespace GameEffects {

// Linux XP2 RVA 0x23de1d0
PlotGoodyHutReference::PlotGoodyHutReference()
    : Plot(nullptr), eGoodyHut(static_cast<decltype(eGoodyHut)>(-1)) {}

// Linux XP2 RVA 0x23de1e0
PlotGoodyHutReference::PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody)
    : Plot(const_cast<PlotReference>(plot)), eGoodyHut(goody) {}

// Linux XP2 RVA 0x23de1f0
bool PlotGoodyHutReference::operator==(const PlotGoodyHutReference& other) const {
    return other.Plot == Plot && other.eGoodyHut == eGoodyHut;
}

// Linux XP2 RVA 0x242e740
template<class T>
bool Index_LessThan(const T* a, const T* b) {
    if (!a || !b) return !a && b;
    return a->GetIndex() < b->GetIndex();
}

// Linux XP2 RVA 0x23de210
bool PlotGoodyHutReference::operator<(const PlotGoodyHutReference& other) const {
    return Index_LessThan(Plot, other.Plot) && eGoodyHut < other.eGoodyHut;
}

// Linux XP2 RVA 0x242f410
GameEffects::PlotGoodyHutReference PlotGoodyHutReference::Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody) {
    return {plot, goody};
}

} // namespace GameEffects

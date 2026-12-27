#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "au/GameCore/Map/River/PlotMembership.cpp.h"

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4690
bool Instance::IsPlotInRiver(int iPlotIndex) const {
    return Manager::Get().IsPlotInRiverID(GetID(), iPlotIndex);
}

} // namespace GameCore::Map::River

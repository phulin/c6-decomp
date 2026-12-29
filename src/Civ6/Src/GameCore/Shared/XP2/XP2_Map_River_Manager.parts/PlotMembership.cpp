#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "au/GameCore/Map/River/PlotMembership.cpp.h"

namespace GameCore::Map::River {

// Linux XP2 RVA 0x2de4690
bool Instance::IsPlotInRiver(int iPlotIndex) const {
    return Manager::Get().IsPlotInRiverID(GetID(), iPlotIndex);
}

} // namespace GameCore::Map::River

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a39530
void Builder::SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer) {
    SetImprovementPillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged, ePillagingPlayer);
}

} // namespace GameCore::Map::Improvement

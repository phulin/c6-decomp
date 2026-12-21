#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a39530
void Builder::SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer) {
    SetImprovementPillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged, ePillagingPlayer);
}

} // namespace GameCore::Map::Improvement

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3d000
int Builder::GetNumImprovements(ImprovementTypes improvement, PlayerTypes player, ResourceTypes resource) const {
    const auto* map = Context::Globals::GetMap();
    int count = 0;
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (player != PlayerTypes::NO_PLAYER && plot->GetOwner() != player) continue;
        if (resource != ResourceTypes::NO_RESOURCE &&
            Resource::Manager::GetVisibleResource(player, plot->GetResourceType()) != resource) continue;
        if (plot->GetImprovementType() == improvement) ++count;
    }
    return count;
}

} // namespace GameCore::Map::Improvement

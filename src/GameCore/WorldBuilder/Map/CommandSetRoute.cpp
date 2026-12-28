#include "GameCore/RouteTypes.hpp"
#include "GameCore/WorldBuilder/Map/BaseCommand.hpp"
#include "GameCore/WorldBuilder/Map/Functions.hpp"
#include "auto/GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/Plot/RouteType.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/WorldBuilder/Map/CommandSetRoute.hpp"
#include "au/GameCore/WorldBuilder/Map/CommandSetRoute.cpp.h"

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f3c0
const char * CommandSetRoute::GetName() const {
    return "Change Route";
}



} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f3d0
bool CommandSetRoute::CanRedo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f460
bool CommandSetRoute::CanUndo() const {
    return IsValidPlot();
}

// Linux XP2 RVA 0x2d5f3e0
bool CommandSetRoute::Redo() {
    auto* plot = GetPlot();
    if (plot) {
        const auto routeType = plot->GetRouteType();
        const auto routePillaged = plot->IsRoutePillaged();
        auto& routeBuilder = GameCore::Map::EditInstance().GetRouteBuilder();
        routeBuilder.SetRouteType(plot, m_eRouteType, static_cast<GameCore::PlayerTypes>(-1));
        routeBuilder.SetRoutePillaged(plot, m_bPillaged);
        m_eRouteType = routeType;
        m_bPillaged = routePillaged;
        return true;
    }
    return false;
}

} // namespace GameCore::WorldBuilder::Map

namespace GameCore::WorldBuilder::Map {

// Linux XP2 RVA 0x2d5f380
CommandSetRoute::CommandSetRoute(GameCore::RouteTypes eRoute, bool bPillaged, GameCore::Map::Plot::Instance * pkPlot) : GameCore::WorldBuilder::Map::BaseCommand(static_cast<GameCore::WorldBuilder::Map::BaseCommand::Type>(4), pkPlot) {
    m_eRouteType = eRoute;
    m_bPillaged = bPillaged;
}

} // namespace GameCore::WorldBuilder::Map

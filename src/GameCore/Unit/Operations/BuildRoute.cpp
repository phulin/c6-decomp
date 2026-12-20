#include "GameCore/City/Founding.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Operations/BuildRoute.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Unit::Operations {
namespace ops = Simulation::SkipTurn;
using Simulation::Builder::Hash;
using Simulation::Builder::Id;

// Linux XP2 RVA 0x2d98c90
bool BuildRoute::Register(Simulation::UnitOperations::Registry& registry, Routes& routes) {
    return registry.Register(Create(routes));
}

// Linux XP2 RVA 0x2d98cc0
std::unique_ptr<BuildRoute> BuildRoute::Create(Routes& routes) {
    return std::make_unique<BuildRoute>(routes);
}

// Linux XP2 RVA 0x2d98d00
Id BuildRoute::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d99280
Hash BuildRoute::GetOperationHash() { return 0x06e68aef; }

// Linux XP2 RVA 0x2d98e40
BuildRoute::BuildRoute(Routes& routes) : GameCore::Unit::Operations::BaseHandler(GetOperationHash()), routes(routes) {}

// Linux XP2 RVA 0x2d991f0
std::shared_ptr<ops::Parameters> BuildRoute::MakeParameters() const {
    return std::make_shared<ClassParameters>(routes);
}

// Linux XP2 RVA 0x2d991c0
Id BuildRoute::GetRequestRouteType(const std::shared_ptr<ops::Parameters>& parameters) const {
    return parameters ? dynamic_cast<const ClassParameters&>(*parameters).route : -1;
}

// Linux XP2 RVA 0x2d991e0
void BuildRoute::SetAsRequestRouteType(const std::shared_ptr<ops::Parameters>& parameters, Id type) const {
    if (parameters) dynamic_cast<ClassParameters&>(*parameters).route = type;
}

// Linux XP2 RVA 0x2d98e70
bool BuildRoute::CanStart(const GameCore::Unit::Operations::Manager& manager, const ops::Operation&,
                          std::optional<Simulation::PlotCoord> location, bool exclusion) const {
    const auto& world = routes.map.build;
    const auto& unit = routes.map.Actor(manager);
    if (!unit.operations.location.IsValid()) return false;
    const auto& map = world.yields.map;
    const Id type = routes.GetBestRouteToBuild(map.GetPlot(unit.operations.location), unit.owner, -1);
    if (!exclusion) {
        if (type == -1 || !location) return false;
        const auto* p = map.GetPlot(*location);
        if (!p || routes.map.routes.at(p->index).GetRouteType() == type || !routes.CanHaveRoute(p, type))
            return false;
    }
    for (auto [builder, route] : routes.builders) {
        if (Hash(builder) >= world.game.grants.types.size() || Hash(route) >= routes.definitions.size()) continue;
        if (unit.type == builder && (exclusion || route == type)) return true;
    }
    return false;
}

Id BuildRoute::PlaceRoute(GameCore::Unit::Operations::Manager& manager, GameCore::Unit::Instance& unit, bool xp2) const {
    auto& world = routes.map.build;
    world.ReportObserver(manager, unit);
    auto& map = world.yields.map;
    const Id type = routes.GetBestRouteToBuild(map.GetPlot(unit.operations.location), unit.owner, xp2 ? unit.type : -1);
    if (type == -1) return -1;
    routes.SetRouteType(map.GetPlot(unit.operations.location), type, xp2 ? unit.owner : -1);
    manager.Send({ops::EventType::started, hash, type});
    const auto* local = world.GetLocalPlayerVisibility();
    if (local && world.game.grants.game.visibility->effects.team_visibility) {
        const Simulation::TurnUnit view{manager.unit, unit.health, unit.operations, {}, nullptr,
                                unit.operations.location, unit.type};
        if (local->IsVisible(&view)) manager.Send({ops::EventType(0x981a9186), 0x5b4aebc1});
    }
    return type;
}

void BuildRoute::SpendCharges(GameCore::Unit::Operations::Manager& manager, GameCore::Unit::Instance& unit, Id charges) const {
    Simulation::Builder::ChangeBuildCharges(unit, Id(0u - Hash(charges)), manager.effects);
    if (Simulation::Builder::GetBuildCharges(unit) > 0 || Simulation::Fortify::IsCombat(manager.unit)) {
        routes.map.Finish(unit);
    } else {
        manager.Send({ops::EventType(0xc1300ee7), 0, 0});
        routes.map.build.game.DelayedDestroy(&unit);
    }
}

// Linux XP2 RVA 0x2d98fc0
void BuildRoute::Start(GameCore::Unit::Operations::Manager& manager, const Node&, ops::StartData& data) const {
    auto& unit = routes.map.Actor(manager);
    if (PlaceRoute(manager, unit, false) != -1) {
        SpendCharges(manager, unit, 1);
        data.action = true;
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2d99380
BuildRoute::~BuildRoute() = default;

} // namespace GameCore::Unit::Operations

namespace Simulation::Builder {

// Linux XP2 RVA 0x2d98de0
std::string RouteParameters::toString() const {
    const Id index = routes.GetIndex(route);
    const auto& rows = routes.definitions;
    const char* name = Hash(index) < rows.size() ? rows[index]->GetTypeName() : "";
    return "route type: " + std::to_string(route) + " (" + name +
           "), uiModifiers: " + std::to_string(Hash(modifiers));
}

// Linux XP2 RVA 0x2d99360
RouteParameters::~RouteParameters() = default;

} // namespace Simulation::Builder

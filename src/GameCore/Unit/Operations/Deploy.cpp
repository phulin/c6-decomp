#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"

#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <cstring>
#include <stdexcept>

namespace Simulation::DeployOperations {

// Linux XP2 RVA 0x294ad50
const UnitMovements& Feature::GetUnitMovements() const {
    return movements;
}

// Linux XP2 RVA 0x294ad60
Hash UnitMovements::GetCount() const {
    return static_cast<Hash>(rows.size());
}

// Linux XP2 RVA 0x294ad70
const Movement* UnitMovements::At(Hash index) const {
    return index < rows.size() ? &rows[index] : nullptr;
}

// Linux XP2 RVA 0x294ad90
bool IsAllowPassthrough(const Movement& rule) {
    return rule.passthrough;
}

// Linux XP2 RVA 0x294ada0
bool IsAllowDestination(const Movement& rule) {
    return rule.destination;
}

const char* GetPromotionClass(const Initialization::UnitType& def) {
    return def.promotion_class.empty() ? nullptr : def.promotion_class.c_str();
}

// Linux XP2 RVA 0x2ae4290
const CaptureDistrict* FindSlot(std::span<const CaptureDistrict> districts, Hash id) {
    if (id == UINT32_MAX) return nullptr;
    using Slots = RecycledIDContainer<CaptureDistrict>;
    const auto slot = Slots::Slot(id);
    for (const auto& district : districts) {
        if (Slots::Slot(district.key.GetID()) == slot) return &district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2ae12e0
const CaptureDistrict* FindDistrict(const ImprovementCapture& owner, Hash id) {
    return FindSlot(owner.districts, id);
}

// Linux XP2 RVA 0x2c15810
const GameCore::Unit::Instance* World::GetUnit(GameCore::Player::ComponentID key) const {
    if (int(key.GetOwner()) == -1 || key.GetID() == UINT32_MAX) return nullptr;
    auto& players = transport.terrain.builder.game.grants.players;
    const auto it = players.find(int(key.GetOwner()));
    return it == players.end() ? nullptr : it->second.FindByID(key.GetID());
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c420
Simulation::DeployOperations::Hash Deploy::GetOperationHash() {
    return 0x14153aa4;
}

// Linux XP2 RVA 0x2d9b9a0
Simulation::DeployOperations::Id Deploy::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b9d0
Deploy::Deploy(const Simulation::DeployOperations::World& world)
    : Simulation::UnitOperations::PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9b960
std::unique_ptr<Deploy> Deploy::Create(const Simulation::DeployOperations::World& world) {
    return std::make_unique<Deploy>(world);
}

// Linux XP2 RVA 0x2d9b930
bool Deploy::Register(Simulation::UnitOperations::Registry& registry, const Simulation::DeployOperations::World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d9c140
std::shared_ptr<Simulation::SkipTurn::Parameters> Deploy::MakeParameters() const {
    return std::make_shared<GameCore::SharedParameters::SingleLocation>();
}

// Linux XP2 RVA 0x2d9c460
GameCore::SharedParameters::SingleLocation* Deploy::EditParameters(Simulation::SkipTurn::Parameters* params) const {
    return static_cast<GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d9c470
const GameCore::SharedParameters::SingleLocation* Deploy::GetParameters(const Simulation::SkipTurn::Parameters* params) const {
    return static_cast<const GameCore::SharedParameters::SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d9c1d0
bool Deploy::MakeRequest(const Simulation::UnitOperations::Registry& registry, Simulation::PlotCoord dest, Simulation::SkipTurn::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<const Deploy&>(*handler).EditParameters(out.parameters.get())->target = dest;
    return true;
}

// Linux XP2 RVA 0x2d9be00
bool Deploy::CanDeployInPlot(const Manager& actor, const GameCore::Map::IInstance::Plot* plot) const {
    if (!plot) return false;
    const auto& transport = world.transport;
    const auto& terrain = transport.terrain.builder.yields;
    const auto& tile = terrain.plots.at(plot->index);
    const Simulation::DeployOperations::Id range = actor.unit.GetMaxMoves();
    if (Simulation::TeleportOperations::IsImpassable(tile)) return false;
    const Simulation::DeployOperations::Id owner = actor.context.owner;
    if (tile.owner != owner && tile.owner != -1 &&
        !world.relations.player(owner).HasAllied(tile.owner, world.relations)) return false;

    const Simulation::DeployOperations::Id feature = Simulation::TeleportOperations::GetFeatureType(tile);
    if (feature != -1) {
        const auto it = world.features.find(feature);
        if (it != world.features.end() && it->second.GetUnitMovements().GetCount()) {
            const auto& first = *it->second.GetUnitMovements().At(0);
            if (!Simulation::DeployOperations::IsAllowPassthrough(first) || !Simulation::DeployOperations::IsAllowDestination(first)) return false;
        }
    }

    auto& grants = transport.terrain.builder.game.grants;
    auto& player = grants.players.at(owner);
    const auto& unit = player.units.at(actor.context.unit_id);
    const auto& bases = transport.bases(owner).owner;
    const auto parent = bases.pairing.GetParent(Simulation::UnitLifetime::GetComponentID(unit));
    Simulation::PlotCoord base = Simulation::Initialization::invalid;
    if (parent.GetType() == 3) {
        const auto* district = Simulation::DeployOperations::FindDistrict(bases, parent.GetID());
        if (district) base = terrain.map.GetPlotXY(district->plot);
    } else if (parent.GetType() == 1) {
        const auto* carrier = player.FindByID(parent.GetID());
        if (carrier) base = carrier->operations.location;
    } else if (parent.GetType() == 0x46) {
        if (const auto* improvement = terrain.map.GetPlot(Simulation::DeployOperations::Id(parent.GetID()))) base = improvement->location;
    }
    if (!base.IsValid() || terrain.map.GetPlotDistance(terrain.map.GetPlotIndex(base),
                                                       plot->index) > range) return false;

    for (const auto& key : grants.occupants.GetUnits(plot->location, actor.unit.layer)) {
        const auto* other = world.GetUnit(key);
        if (!other || other->owner != owner) return false;
        if (other != &unit &&
            Simulation::Harvest::GetFormationClass(grants, *other) == Simulation::Harvest::GetFormationClass(grants, unit))
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d9c380
void Deploy::Inspect(const Manager& actor, Simulation::PlotCoord origin, Simulation::DeployOperations::Id range, const GameCore::Map::IInstance::Plot& plot,
                     Simulation::Rebase::Locations& out) const {
    const auto& map = *actor.context.map;
    if (actor.context.visible_to_owner(plot) &&
        map.GetPlotDistance(map.GetPlotIndex(origin), plot.index) <= range &&
        CanDeployInPlot(actor, &plot)) out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d9baf0
bool Deploy::CanStart(const Manager& actor, const Simulation::SkipTurn::Operation& order,
                      std::optional<Simulation::PlotCoord>, bool visible_only, Simulation::UnitOperations::Results* results) const {
    if (actor.unit.domain != 1) return false;
    const auto& types = world.transport.terrain.builder.game.grants.types;
    const char* promotion = Simulation::DeployOperations::GetPromotionClass(types.at(actor.unit.type));
    if (!promotion || std::strcmp(promotion, "PROMOTION_CLASS_AIR_BOMBER") == 0) return false;
    if (visible_only) return true;

    const auto& map = *actor.context.map;
    const auto origin = actor.operations.location;
    const Simulation::DeployOperations::Id range = actor.unit.GetMaxMoves();
    const auto* params = GetParameters(order.parameters.get());
    const auto dest = params ? params->AsLocation() : Simulation::Initialization::invalid;
    if (dest.IsValid()) {
        const auto* plot = map.GetPlot(dest);
        return plot && actor.context.visible_to_owner(*plot) &&
               map.GetPlotDistance(map.GetPlotIndex(origin), plot->index) <= range &&
               CanDeployInPlot(actor, plot);
    }

    if (!results) return false;
    if (range < 0) throw std::invalid_argument("negative deployment radius");
    Simulation::Rebase::Locations plots;
    plots.reserve(64);
    map.IterateNeighbors(origin.x, origin.y, range, [&](const auto* plot) {
        Inspect(actor, origin, range, *plot, plots);
    });
    if (plots.empty()) return false;
    results->arrays[Simulation::TeleportOperations::targets] = std::move(plots);
    return true;
}

// Linux XP2 RVA 0x2d9ba00
void Deploy::Start(Manager* actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    if (actor) {
        const auto* params = GetParameters(node.parameters.get());
        if (!params) throw std::invalid_argument("Deploy requires location parameters");
        const auto dest = params->AsLocation();
        actor->Send({Simulation::SkipTurn::EventType::started, GetHash(), 0});
        actor->SetActivityType(Simulation::SkipTurn::intercept);
        Simulation::SkipTurn::MoveExecution(*actor).MoveTo(dest, node.parameters->GetModifiers() | 0x800u);
        actor->moves->player.FinishUnitMoves(actor->context.unit_id, actor->moves->reports);
    }
    data.remove = true;
}

} // namespace GameCore::Unit::Operations

namespace Simulation::DeployOperations {

// Linux XP2 RVA 0x2bdfe30
bool Patrol::IsBetterInterceptorThan(const Unit* candidate, const Unit* best, const Unit* attacker) const {
    if (!best) return true;
    if (!candidate || !attacker) return false;
    const auto strength = [&](const Unit& unit) {
        const auto base = Hash(unit.combat) << 8;
        return Id(base + defense_modifier_q8(unit, *attacker));
    };
    const Id score = strength(*candidate);
    return score > strength(*best);
}

// Linux XP2 RVA 0x28cd470
const Patrol::Unit* Patrol::GetBestInterceptor(PlotCoord dest, const Unit* excluded, Id defender_owner,
                                               Id attacker_owner, const Unit* attacker, Hash flags) const {
    const Id layer = attacker ? attacker->layer : 0;
    const auto center = placement.occupants(dest, layer);
    const bool check_visibility = attacker_owner != -1 && (flags & 0x40) &&
                                  placement.players.at(attacker_owner).visibility;
    const Unit* best = nullptr;
    const auto scan = [&](Simulation::Movement::Occupants list) {
        for (const auto* candidate : list) {
            if (!candidate || placement.delayed_death(*candidate) || candidate->owner == attacker_owner ||
                candidate->domain != 1 || candidate->activity != ops::intercept ||
                (defender_owner != -1 && candidate->owner != defender_owner) ||
                ((flags & 1) && attacker_owner != -1 &&
                 !placement.IsAtWarWith(candidate->owner, attacker_owner)) ||
                (!(flags & 8) && !Fortify::IsCombat(*candidate)) || candidate == attacker ||
                (check_visibility && !placement.IsUnitVisible(attacker_owner, candidate, 0)) ||
                ((flags & 4) && (!candidate->CanMove() || candidate->IsCargo()))) continue;
            // The excluded unit still participates in strength comparison.
            if (IsBetterInterceptorThan(candidate, best, attacker) && candidate != excluded)
                best = candidate;
        }
    };
    scan(center);
    if (best) return best;
    for (Id direction = 0; direction < 6; ++direction) {
        scan(placement.occupants(placement.map().GetAdjacentPlotLocation(dest, direction), layer));
    }
    return best;
}

} // namespace Simulation::DeployOperations

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9c440
Deploy::~Deploy() = default;

void Deploy::Start(Manager& actor, const Node& node, Simulation::SkipTurn::StartData& data) const {
    Start(&actor, node, data);
}

} // namespace GameCore::Unit::Operations

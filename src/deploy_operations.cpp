#include "c6/deploy_operations.hpp"

#include "c6/fortify.hpp"
#include "c6/harvest.hpp"
#include "c6/unit_lifetime.hpp"

#include <cstring>
#include <stdexcept>

namespace c6::deploy_operations {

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

// Linux XP2 RVA 0x1fe5290
const char* GetPromotionClass(const initialization::UnitType& def) {
    return def.promotion_class.empty() ? nullptr : def.promotion_class.c_str();
}

// Linux XP2 RVA 0x2ae4290
const CaptureDistrict* FindSlot(std::span<const CaptureDistrict> districts, Hash id) {
    if (id == UINT32_MAX) return nullptr;
    for (const auto& district : districts) {
        if ((district.key.id & 0xffff) == (id & 0xffff)) return &district;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2ae12e0
const CaptureDistrict* FindDistrict(const ImprovementCapture& owner, Hash id) {
    return FindSlot(owner.districts, id);
}

// Linux XP2 RVA 0x2c15810
const initialization::StartingUnit* World::GetUnit(initialization::Occupant key) const {
    if (key.owner == -1 || key.id == UINT32_MAX) return nullptr;
    auto& players = transport.terrain.builder.game.grants.players;
    const auto it = players.find(key.owner);
    return it == players.end() ? nullptr : it->second.FindByID(key.id);
}

// Linux XP2 RVA 0x2d9c420
Hash Deploy::GetOperationHash() {
    return 0x14153aa4;
}

// Linux XP2 RVA 0x2d9b9a0
Id Deploy::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b9d0
Deploy::Deploy(const World& world)
    : PreviewHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9b960
std::unique_ptr<Deploy> Deploy::Create(const World& world) {
    return std::make_unique<Deploy>(world);
}

// Linux XP2 RVA 0x2d9b930
bool Deploy::Register(Registry& registry, const World& world) {
    return registry.Register(Create(world));
}

// Linux XP2 RVA 0x2d9c140
std::shared_ptr<ops::Parameters> Deploy::MakeParameters() const {
    return std::make_shared<SingleLocation>();
}

// Linux XP2 RVA 0x2d9c460
SingleLocation* Deploy::EditParameters(ops::Parameters* params) const {
    return static_cast<SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d9c470
const SingleLocation* Deploy::GetParameters(const ops::Parameters* params) const {
    return static_cast<const SingleLocation*>(params);
}

// Linux XP2 RVA 0x2d9c1d0
bool Deploy::MakeRequest(const Registry& registry, PlotCoord dest, ops::Request& out) {
    const auto* handler = registry.GetHandlerFromHash(GetOperationHash());
    if (!handler) return false;
    out.runtime_id = handler->GetType();
    out.parameters = handler->MakeParameters();
    dynamic_cast<const Deploy&>(*handler).EditParameters(out.parameters.get())->target = dest;
    return true;
}

// Linux XP2 RVA 0x2d9be00
bool Deploy::CanDeployInPlot(const ops::Manager& actor, const Map::Plot* plot) const {
    if (!plot) return false;
    const auto& transport = world.transport;
    const auto& terrain = transport.terrain.builder.yields;
    const auto& tile = terrain.plots.at(plot->index);
    const Id range = actor.unit.GetMaxMoves();
    if (teleport_operations::IsImpassable(tile)) return false;
    const Id owner = actor.context.owner;
    if (tile.owner != owner && tile.owner != -1 &&
        !world.relations.player(owner).HasAllied(tile.owner, world.relations)) return false;

    const Id feature = teleport_operations::GetFeatureType(tile);
    if (feature != -1) {
        const auto it = world.features.find(feature);
        if (it != world.features.end() && it->second.GetUnitMovements().GetCount()) {
            const auto& first = *it->second.GetUnitMovements().At(0);
            if (!IsAllowPassthrough(first) || !IsAllowDestination(first)) return false;
        }
    }

    auto& grants = transport.terrain.builder.game.grants;
    auto& player = grants.players.at(owner);
    const auto& unit = player.units.at(actor.context.unit_id);
    const auto& bases = transport.bases(owner).owner;
    const auto parent = bases.pairing.GetParent(unit_lifetime::GetComponentID(unit));
    PlotCoord base = initialization::invalid;
    if (parent.GetType() == 3) {
        const auto* district = FindDistrict(bases, parent.id);
        if (district) base = terrain.map.GetPlotXY(district->plot);
    } else if (parent.GetType() == 1) {
        const auto* carrier = player.FindByID(parent.id);
        if (carrier) base = carrier->operations.location;
    } else if (parent.GetType() == 0x46) {
        if (const auto* improvement = terrain.map.GetPlot(Id(parent.id))) base = improvement->location;
    }
    if (!base.IsValid() || terrain.map.GetPlotDistance(terrain.map.GetPlotIndex(base),
                                                       plot->index) > range) return false;

    for (const auto key : grants.occupants.GetUnits(plot->location, actor.unit.layer)) {
        const auto* other = world.GetUnit(key);
        if (!other || other->owner != owner) return false;
        if (other != &unit &&
            harvest::GetFormationClass(grants, *other) == harvest::GetFormationClass(grants, unit))
            return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d9c380
void Deploy::Inspect(const ops::Manager& actor, PlotCoord origin, Id range, const Map::Plot& plot,
                     Rebase::Locations& out) const {
    const auto& map = *actor.context.map;
    if (actor.context.visible_to_owner(plot) &&
        map.GetPlotDistance(map.GetPlotIndex(origin), plot.index) <= range &&
        CanDeployInPlot(actor, &plot)) out.push_back(plot.index);
}

// Linux XP2 RVA 0x2d9baf0
bool Deploy::CanStart(const ops::Manager& actor, const ops::Operation& order,
                      std::optional<PlotCoord>, bool visible_only, unit_operations::Results* results) const {
    if (actor.unit.domain != 1) return false;
    const auto& types = world.transport.terrain.builder.game.grants.types;
    const char* promotion = GetPromotionClass(types.at(actor.unit.type));
    if (!promotion || std::strcmp(promotion, "PROMOTION_CLASS_AIR_BOMBER") == 0) return false;
    if (visible_only) return true;

    const auto& map = *actor.context.map;
    const auto origin = actor.operations.location;
    const Id range = actor.unit.GetMaxMoves();
    const auto* params = GetParameters(order.parameters.get());
    const auto dest = params ? params->AsLocation() : initialization::invalid;
    if (dest.IsValid()) {
        const auto* plot = map.GetPlot(dest);
        return plot && actor.context.visible_to_owner(*plot) &&
               map.GetPlotDistance(map.GetPlotIndex(origin), plot->index) <= range &&
               CanDeployInPlot(actor, plot);
    }

    if (!results) return false;
    if (range < 0) throw std::invalid_argument("negative deployment radius");
    Rebase::Locations plots;
    plots.reserve(64);
    map.IterateNeighbors(origin.x, origin.y, range, [&](const auto* plot) {
        Inspect(actor, origin, range, *plot, plots);
    });
    if (plots.empty()) return false;
    results->arrays[teleport_operations::targets] = std::move(plots);
    return true;
}

// Linux XP2 RVA 0x2d9ba00
void Deploy::Start(ops::Manager* actor, const ops::Node& node, ops::StartData& data) const {
    if (actor) {
        const auto* params = GetParameters(node.parameters.get());
        if (!params) throw std::invalid_argument("Deploy requires location parameters");
        const auto dest = params->AsLocation();
        actor->Send({ops::EventType::started, GetHash(), 0});
        actor->SetActivityType(ops::intercept);
        ops::MoveExecution(*actor).MoveTo(dest, node.parameters->GetModifiers() | 0x800u);
        actor->moves->player.FinishUnitMoves(actor->context.unit_id, actor->moves->reports);
    }
    data.remove = true;
}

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
    const auto scan = [&](movement::Occupants list) {
        for (const auto* candidate : list) {
            if (!candidate || placement.delayed_death(*candidate) || candidate->owner == attacker_owner ||
                candidate->domain != 1 || candidate->activity != ops::intercept ||
                (defender_owner != -1 && candidate->owner != defender_owner) ||
                ((flags & 1) && attacker_owner != -1 &&
                 !placement.IsAtWarWith(candidate->owner, attacker_owner)) ||
                (!(flags & 8) && !fortify::IsCombat(*candidate)) || candidate == attacker ||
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
        scan(placement.occupants(placement.map.GetAdjacentPlotLocation(dest, direction), layer));
    }
    return best;
}

} // namespace c6::deploy_operations

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>
// XP2 pending 0x227bcc0
c6::deploy_operations::UnitMovements::DefinitionReferenceCollection() {
    throw "TODO: reconstruct 0x227bcc0";
}
// XP2 pending 0x227be00
c6::deploy_operations::UnitMovements::~DefinitionReferenceCollection() {
    throw "TODO: reconstruct 0x227be00";
}
// XP2 pending 0x22934f0
GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> & c6::deploy_operations::UnitMovements::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement> && rhs) {
    throw "TODO: reconstruct 0x22934f0";
}
// XP2 pending 0x2293260
void c6::deploy_operations::UnitMovements::push_back(const GameCore::Definition::Feature_UnitMovement * ref) {
    throw "TODO: reconstruct 0x2293260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_UnitMovement
// XP2 pending 0x2234dc0
GameCore::Definition::Feature_UnitMovement::Feature_UnitMovement() {
    throw "TODO: reconstruct 0x2234dc0";
}
// XP2 pending 0x227bfa0
GameCore::Definition::Feature_UnitMovement::~Feature_UnitMovement() {
    throw "TODO: reconstruct 0x227bfa0";
}
// XP2 pending 0x227bfd0
GameCore::Definition::Feature_UnitMovement::~Feature_UnitMovement() {
    throw "TODO: reconstruct 0x227bfd0";
}
// XP2 pending 0x22932a0
int32 GameCore::Definition::Feature_UnitMovement::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x22932a0";
}
// XP2 pending 0x2234e00
void GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2234e00";
}
// XP2 pending 0x22cc240
void GameCore::Definition::Feature_UnitMovement::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22cc240";
}
// XP2 pending 0x22cc770
uint32 GameCore::Definition::Feature_UnitMovement::GetTypeHash() const {
    throw "TODO: reconstruct 0x22cc770";
}
// XP2 pending 0x231c000
const char * GameCore::Definition::Feature_UnitMovement::GetTypeName() const {
    throw "TODO: reconstruct 0x231c000";
}
// XP2 pending 0x2234e10
void GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) {
    throw "TODO: reconstruct 0x2234e10";
}
// XP2 pending 0x2234e20
void GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) {
    throw "TODO: reconstruct 0x2234e20";
}
// XP2 pending 0x21f9570
void GameCore::Definition::Feature_UnitMovement::SetFeatureType(const char * featureType) {
    throw "TODO: reconstruct 0x21f9570";
}
// XP2 pending 0x231bfd0
void GameCore::Definition::Feature_UnitMovement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231bfd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Deploy
// XP2 pending 0x2d9c440
c6::deploy_operations::Deploy::~Deploy() {
    throw "TODO: reconstruct 0x2d9c440";
}
#endif // XP2 scaffold

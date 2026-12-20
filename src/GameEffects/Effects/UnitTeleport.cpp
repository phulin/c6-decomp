#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Effects/UnitTeleport.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Manager.hpp"

#include "GameCore/Formation/Instance.hpp"
#include "GameEffects/Effects/Player.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2371c70
UnitTeleport::UnitTeleport() : min_range(0), max_range(9999), keep_domain(true) {}

// Linux XP2 RVA 0x2371ca0
const char* UnitTeleport::GetTypeName() { return "EFFECT_UNIT_TELEPORT"; }

// Linux XP2 RVA 0x2371cb0
void UnitTeleport::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2371cc0
bool UnitTeleport::Initialize(const EffectParameters& parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    min_range = Simulation::PlayerEffects::AsInt(args.GetNumericValue("MinRange", 0));
    max_range = Simulation::PlayerEffects::AsInt(args.GetNumericValue("MaxRange", 9999 * 256));
    min_range = std::max(min_range, 0);
    max_range = std::max(max_range, min_range);
    return true;
}

// Linux XP2 RVA 0x23fcec0
void UnitTeleport::Destinations::operator()(const GameCore::Map::IInstance::Plot* plot) {
    if (!plot || indices.size() > 36 || !handler.IsValidTeleportDestination(&actor, plot)) return;
    indices.push_back(static_cast<std::uint16_t>(plot->index));
}

// Linux XP2 RVA 0x2371dc0
bool UnitTeleport::Apply(UnitReference unit) {
    auto services = unit->unit_services.lock();
    if (!services || !services->operations || !services->teleport || !services->pairs) return false;
    auto& handler = *services->teleport;
    auto& pairs = *services->pairs;
    auto* actor = services->operations(*unit);
    if (!handler.CanUnitEverTeleport(actor)) return false;
    if (pairs.GetParent(Simulation::UnitLifetime::GetComponentID(*unit)).IsValid()) return true;
    if (actor->formation) {
        const auto& group = actor->formation->formation;
        if (Simulation::FormationCommands::GetUnitCount(group) >= 2 &&
            Simulation::FormationCommands::GetUnitID(group, 0) != unit->id) return true;
    }

    const auto origin = actor->operations.location;
    if (!origin.IsValid()) return false;
    const auto& map = handler.world.terrain.builder.yields.map;
    const auto width = map.GetGridWidth(), height = map.GetGridHeight();
    const auto* center = map.GetPlot((origin.x + width / 2) % width, (origin.y + height / 2) % height);
    if (!center) return false;
    Destinations candidates{handler, *actor};
    const auto last = std::min(max_range, std::max(width / 2, height / 2));
    for (auto radius = std::min(min_range, last); radius <= last; ++radius) {
        map.IterateRing(center, radius, std::ref(candidates));
        if (candidates.indices.size() > 36) break;
    }
    if (!candidates.indices.empty()) {
        const auto choice = services->grants.game.GetRandNum(static_cast<std::uint16_t>(candidates.indices.size()));
        const auto target = map.GetPlotXY(candidates.indices[choice]);
        if (target.IsValid()) {
            Simulation::SkipTurn::Request request;
            if (actor->context.registry) GameCore::Unit::Operations::TeleportTo::MakeRequest(*actor->context.registry, target, request);
            actor->Add(request, Simulation::SkipTurn::InsertMode::append);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23720f0
bool UnitTeleport::Remove(UnitReference) {
    return true;
}

} // namespace GameEffects::Effects

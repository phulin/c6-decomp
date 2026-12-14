#include "c6/effects/game_effects_effects_unit_teleport.hpp"

#include "c6/formation_commands.hpp"
#include "c6/player_effects.hpp"

#include <algorithm>

namespace c6::teleport_operations {

// Linux XP2 RVA 0x2371c70
UnitTeleport::UnitTeleport(modifiers::AttachmentBindings& data, const TeleportTo& handler,
                           const ObjectPairing& pairs, Resolve resolve)
    : UnitEffect(data), handler(handler), pairs(pairs), operations(std::move(resolve)),
      min_range(0), max_range(9999), keep_domain(true) {}

// Linux XP2 RVA 0x2371ca0
std::string_view UnitTeleport::GetTypeName() { return "EFFECT_UNIT_TELEPORT"; }

// Linux XP2 RVA 0x2371cb0
void UnitTeleport::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2371cc0
bool UnitTeleport::Initialize(const modifiers::Definition& def) {
    modifiers::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    min_range = player_effects::AsInt(args.GetNumericValue("MinRange", 0));
    max_range = player_effects::AsInt(args.GetNumericValue("MaxRange", 9999 * 256));
    min_range = std::max(min_range, 0);
    max_range = std::max(max_range, min_range);
    return true;
}

// Linux XP2 RVA 0x23fcec0
void UnitTeleport::Destinations::operator()(const Map::Plot* plot) {
    if (!plot || indices.size() > 36 || !handler.IsValidTeleportDestination(&actor, plot)) return;
    indices.push_back(static_cast<std::uint16_t>(plot->index));
}

// Linux XP2 RVA 0x2371dc0
bool UnitTeleport::Apply(const Unit& unit) {
    auto* actor = operations(unit);
    if (!handler.CanUnitEverTeleport(actor)) return false;
    if (pairs.GetParent(unit_lifetime::GetComponentID(unit)).IsValid()) return true;
    if (actor->formation) {
        const auto& group = actor->formation->formation;
        if (formation_commands::GetUnitCount(group) >= 2 &&
            formation_commands::GetUnitID(group, 0) != unit.id) return true;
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
        const auto choice = data_.grants.game.GetRandNum(static_cast<std::uint16_t>(candidates.indices.size()));
        const auto target = map.GetPlotXY(candidates.indices[choice]);
        if (target.IsValid()) {
            ops::Request request;
            if (actor->context.registry) TeleportTo::MakeRequest(*actor->context.registry, target, request);
            actor->Add(request, ops::InsertMode::append);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23720f0
bool UnitTeleport::Remove(const Unit&) {
    return true;
}

} // namespace c6::teleport_operations

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitTeleport
// XP2 pending 0x2434e40
GameEffects::Effects::UnitTeleport::~UnitTeleport() {
    /* XP2 assembly
    0x2434e40: push   rbx
    0x2434e41: mov    rbx,rdi
    0x2434e44: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434e49: mov    rdi,rbx
    0x2434e4c: pop    rbx
    0x2434e4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434e40";
}
#endif // XP2 scaffold

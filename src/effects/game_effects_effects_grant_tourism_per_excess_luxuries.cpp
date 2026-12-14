#include "c6/effects/game_effects_effects_grant_tourism_per_excess_luxuries.hpp"

#include "c6/builder.hpp"
#include "c6/player_effects.hpp"
#include "c6/stockpile.hpp"

#include <stdexcept>

namespace c6::modifiers {

// Linux XP2 RVA 0x236d720
bool GrantTourismPerExcessLuxuries::Initialize(const Definition& definition) {
    ArgumentProcessor args(definition, context);
    args.functions = data.functions;
    amount = player_effects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236d7a0
bool GrantTourismPerExcessLuxuries::Apply(found_city::Record& city) {
    auto& grants = data.world.game.grants;
    const auto owner = city.GetOwner();
    auto* player = grants.game.GetPlayer(owner);
    const auto* resources = player ? player->GetResources() : nullptr;
    if (!resources) throw std::logic_error("missing city owner resources");
    const auto excess = resources->CalculateExcessLuxuries();
    const auto total = grants.AdjustForGameSpeed(static_cast<Id>(std::uint32_t(amount) * excess));
    const auto& world = data.tourism(owner);
    for (const auto& other : world.alive_majors) {
        if (other.id == city.GetOwner()) continue;
        player->EditCulture()->ChangeTourismOn(other.id, static_cast<Id>(std::uint32_t(total) << 8));
        player->EditCulture()->RecomputeTourismOn(grants.civics, world, other);
    }
    return true;
}

// Linux XP2 RVA 0x236d8c0
bool GrantTourismPerExcessLuxuries::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x236d8d0
bool GrantTourismPerExcessLuxuries::SupportsRemove() const { return false; }

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantTourismPerExcessLuxuries
// XP2 pending 0x2434900
GameEffects::Effects::GrantTourismPerExcessLuxuries::~GrantTourismPerExcessLuxuries() {
    throw "TODO: reconstruct 0x2434900";
}
// XP2 pending 0x24efa30
GameEffects::Effects::GrantTourismPerExcessLuxuries::GrantTourismPerExcessLuxuries() {
    throw "TODO: reconstruct 0x24efa30";
}
// XP2 pending 0x236d700
const char * GameEffects::Effects::GrantTourismPerExcessLuxuries::GetTypeName() {
    throw "TODO: reconstruct 0x236d700";
}
// XP2 pending 0x236d710
void GameEffects::Effects::GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236d710";
}
#endif // XP2 scaffold

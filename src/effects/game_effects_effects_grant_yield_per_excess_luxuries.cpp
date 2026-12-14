#include "c6/effects/game_effects_effects_grant_yield_per_excess_luxuries.hpp"

#include "c6/builder.hpp"
#include "c6/player_effects.hpp"
#include "c6/stockpile.hpp"

#include <stdexcept>

namespace c6::modifiers {

// Linux XP2 RVA 0x236ef30
bool GrantYieldPerExcessLuxuries::Initialize(const Definition& definition) {
    ArgumentProcessor args(definition, context);
    args.functions = data.functions;
    yield = args.GetYieldIndex("YieldType", data.yield_types, -1);
    amount = player_effects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236eff0
bool GrantYieldPerExcessLuxuries::Apply(found_city::Record& city) {
    auto& grants = data.world.game.grants;
    const auto owner = city.GetOwner();
    const auto* player = grants.game.GetPlayer(owner);
    const auto* resources = player ? player->GetResources() : nullptr;
    if (!resources) throw std::logic_error("missing city owner resources");
    const auto excess = resources->CalculateExcessLuxuries();
    const auto total = grants.AdjustForGameSpeed(static_cast<Id>(std::uint32_t(amount) * excess));
    grants.GrantYield(owner, yield, static_cast<Id>(std::uint32_t(total) << 8), data.world.yields.defs.types);
    return true;
}

// Linux XP2 RVA 0x236f060
bool GrantYieldPerExcessLuxuries::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x236f070
bool GrantYieldPerExcessLuxuries::SupportsRemove() const { return false; }

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerExcessLuxuries
// XP2 pending 0x2434a70
GameEffects::Effects::GrantYieldPerExcessLuxuries::~GrantYieldPerExcessLuxuries() {
    throw "TODO: reconstruct 0x2434a70";
}
// XP2 pending 0x24f3060
GameEffects::Effects::GrantYieldPerExcessLuxuries::GrantYieldPerExcessLuxuries() {
    throw "TODO: reconstruct 0x24f3060";
}
// XP2 pending 0x236ef10
const char * GameEffects::Effects::GrantYieldPerExcessLuxuries::GetTypeName() {
    throw "TODO: reconstruct 0x236ef10";
}
// XP2 pending 0x236ef20
void GameEffects::Effects::GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236ef20";
}
#endif // XP2 scaffold

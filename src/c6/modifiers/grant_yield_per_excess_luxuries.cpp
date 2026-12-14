#include "c6/modifiers/grant_yield_per_excess_luxuries.hpp"

#include "c6/builder/builder.hpp"
#include "c6/player_effects/player_effects.hpp"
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

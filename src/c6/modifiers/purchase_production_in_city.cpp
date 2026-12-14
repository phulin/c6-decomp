#include "c6/modifiers/purchase_production_in_city.hpp"

#include "c6/builder/builder.hpp"
#include "c6/player_effects/player_effects.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::modifiers {

// Linux XP2 RVA 0x2370f30
bool PurchaseProductionInCity::Initialize(const Definition& definition) {
    ArgumentProcessor args(definition, context);
    return true;
}

// Linux XP2 RVA 0x2370f50
bool PurchaseProductionInCity::Apply(found_city::Record& city) {
    auto& game = data.world.game.grants.game;
    const auto required = city.GetBuildQueue().GetCurrentBuildProgressRequired(data.costs(city));
    const auto progress = player_effects::AsInt(city.GetBuildQueue().GetCurrentBuildProgress());
    auto* player = game.GetPlayer(city.GetOwner());
    if (!player || !player->IsValid(game.config)) return false;
    const auto remaining = static_cast<Id>(std::uint32_t(required) - progress);
    const auto* treasury = player->GetTreasury();
    if (!treasury) throw std::logic_error("missing city owner treasury");
    const auto gold = player_effects::AsInt(treasury->GetGoldBalance());
    const auto purchase = std::min(remaining, gold / 2);
    const auto rules = data.rules(city);
    const auto* completion = data.completion ? data.completion(city) : nullptr;
    city.EditBuildQueue().AddProgress(rules, static_cast<Id>(std::uint32_t(purchase) << 8), 0, true, completion);
    player->EditTreasury()->ChangeGoldBalance(static_cast<Id>(0u - (std::uint32_t(purchase) << 9)));
    return true;
}

// Linux XP2 RVA 0x2371070
bool PurchaseProductionInCity::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x2371080
bool PurchaseProductionInCity::SupportsRemove() const { return false; }

} // namespace c6::modifiers

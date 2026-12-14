#include "c6/effects/game_effects_effects_grant_yield_per_feature_type_in_city.hpp"

#include "c6/builder.hpp"
#include "c6/player_effects.hpp"

namespace c6::modifiers {

// Linux XP2 RVA 0x236f0a0
bool GrantYieldPerFeatureTypeInCity::Initialize(const Definition& definition) {
    ArgumentProcessor args(definition, context);
    args.functions = data.functions;
    feature = args.GetFeatureIndex("FeatureType", data.feature_types, -1);
    yield = args.GetYieldIndex("YieldType", data.yield_types, -1);
    amount = player_effects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236f190
bool GrantYieldPerFeatureTypeInCity::Apply(found_city::Record& city) {
    auto& game = data.world.game;
    const auto owner = city.GetOwner();
    const auto& rules = data.world.yields;
    const GrowthPlots plots{city, rules, game.plots};
    using Hexspace = found_city::CityHexspace;
    const auto size = static_cast<Id>(Hexspace::GetNumPlots());
    Id count = 0;
    for (Id index = 0; index < size; ++index) {
        const auto* plot = Hexspace::GetPlotFromCityIndex(rules.map, city, index);
        if (!plot) continue;
        const auto* working = plots.GetWorkingCity(plot->GetLocation());
        if (working && working->key.id == city.GetID() && rules.plots.at(plot->index).feature == feature)
            ++count;
    }
    const auto total = static_cast<Id>((std::uint32_t(amount) * count) << 8);
    game.grants.GrantYield(owner, yield, total, rules.defs.types);
    return true;
}

// Linux XP2 RVA 0x236f2c0
bool GrantYieldPerFeatureTypeInCity::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x236f2d0
bool GrantYieldPerFeatureTypeInCity::SupportsRemove() const { return false; }

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldPerFeatureTypeInCity
// XP2 pending 0x2434a90
GameEffects::Effects::GrantYieldPerFeatureTypeInCity::~GrantYieldPerFeatureTypeInCity() {
    throw "TODO: reconstruct 0x2434a90";
}
// XP2 pending 0x24f35c0
GameEffects::Effects::GrantYieldPerFeatureTypeInCity::GrantYieldPerFeatureTypeInCity() {
    throw "TODO: reconstruct 0x24f35c0";
}
// XP2 pending 0x236f080
const char * GameEffects::Effects::GrantYieldPerFeatureTypeInCity::GetTypeName() {
    throw "TODO: reconstruct 0x236f080";
}
// XP2 pending 0x236f090
void GameEffects::Effects::GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236f090";
}
#endif // XP2 scaffold

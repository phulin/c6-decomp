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
    /* XP2 assembly
    0x2434a90: push   rbx
    0x2434a91: mov    rbx,rdi
    0x2434a94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a99: mov    rdi,rbx
    0x2434a9c: pop    rbx
    0x2434a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434a90";
}
// XP2 pending 0x24f35c0
GameEffects::Effects::GrantYieldPerFeatureTypeInCity::GrantYieldPerFeatureTypeInCity() {
    /* XP2 assembly
    0x24f35c0: push   rbx
    0x24f35c1: mov    rbx,rdi
    0x24f35c4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f35c9: mov    rax,QWORD PTR [rip+0x161fc20]        # 3b131f0 <vtable for GameEffects::Effects::GrantYieldPerFeatureTypeInCity+0xc96e8>
    0x24f35d0: add    rax,0x10
    0x24f35d4: mov    QWORD PTR [rbx],rax
    0x24f35d7: pop    rbx
    0x24f35d8: ret
    */
    throw "TODO: reconstruct 0x24f35c0";
}
// XP2 pending 0x236f080
const char * GameEffects::Effects::GrantYieldPerFeatureTypeInCity::GetTypeName() {
    /* XP2 assembly
    0x236f080: lea    rax,[rip+0xb2c3a6]        # 2e9b42d <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cfd>
    0x236f087: ret
    */
    throw "TODO: reconstruct 0x236f080";
}
// XP2 pending 0x236f090
void GameEffects::Effects::GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236f090: ret
    */
    throw "TODO: reconstruct 0x236f090";
}
#endif // XP2 scaffold

#include "GameEffects/Effects/GrantYieldPerFeatureTypeInCity.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/Effects/Player.hpp"

namespace GameEffects::Effects {

GrantYieldPerFeatureTypeInCity::GrantYieldPerFeatureTypeInCity(Simulation::Modifiers::CityRewardBindings& data)
    : data(data) {}

// Linux XP2 RVA 0x236f0a0
bool GrantYieldPerFeatureTypeInCity::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    args.functions = data.functions;
    feature = args.GetFeatureIndex("FeatureType", data.feature_types, -1);
    yield = args.GetYieldIndex("YieldType", data.yield_types, -1);
    amount = Simulation::PlayerEffects::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236f190
bool GrantYieldPerFeatureTypeInCity::Apply(GameCore::City::Instance& city) {
    auto& game = data.world.game;
    const auto owner = city.GetOwner();
    const auto& rules = data.world.yields;
    const Simulation::GrowthPlots plots{city, rules, game.plots};
    using Hexspace = Simulation::FoundCity::CityHexspace;
    const auto size = static_cast<Simulation::Modifiers::Id>(Hexspace::GetNumPlots());
    Simulation::Modifiers::Id count = 0;
    for (Simulation::Modifiers::Id index = 0; index < size; ++index) {
        const auto* plot = Hexspace::GetPlotFromCityIndex(rules.map, city, index);
        if (!plot) continue;
        const auto* working = plots.GetWorkingCity(plot->GetLocation());
        if (working && working->key.id == city.GetID() && rules.plots.at(plot->index).feature == feature)
            ++count;
    }
    const auto total = static_cast<Simulation::Modifiers::Id>((std::uint32_t(amount) * count) << 8);
    game.grants.GrantYield(owner, yield, total, rules.defs.types);
    return true;
}

// Linux XP2 RVA 0x236f2c0
bool GrantYieldPerFeatureTypeInCity::Remove(GameCore::City::Instance&) { return false; }

// Linux XP2 RVA 0x236f2d0
bool GrantYieldPerFeatureTypeInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236f080
const char* GrantYieldPerFeatureTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_FEATURE_IN_CITY"; }

// Linux XP2 RVA 0x236f090
void GrantYieldPerFeatureTypeInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f35c0
void GrantYieldPerFeatureTypeInCity::Construct() {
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
    ::xp2::unimplemented(0x24f35c0);
}

} // namespace GameEffects::Effects

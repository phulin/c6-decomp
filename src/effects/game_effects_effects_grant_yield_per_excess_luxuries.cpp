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
    /* XP2 assembly
    0x2434a70: push   rbx
    0x2434a71: mov    rbx,rdi
    0x2434a74: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a79: mov    rdi,rbx
    0x2434a7c: pop    rbx
    0x2434a7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434a70";
}
// XP2 pending 0x24f3060
GameEffects::Effects::GrantYieldPerExcessLuxuries::GrantYieldPerExcessLuxuries() {
    /* XP2 assembly
    0x24f3060: push   rbx
    0x24f3061: mov    rbx,rdi
    0x24f3064: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f3069: mov    rax,QWORD PTR [rip+0x161e820]        # 3b11890 <vtable for GameEffects::Effects::GrantYieldPerExcessLuxuries+0xc7e28>
    0x24f3070: add    rax,0x10
    0x24f3074: mov    QWORD PTR [rbx],rax
    0x24f3077: pop    rbx
    0x24f3078: ret
    */
    throw "TODO: reconstruct 0x24f3060";
}
// XP2 pending 0x236ef10
const char * GameEffects::Effects::GrantYieldPerExcessLuxuries::GetTypeName() {
    /* XP2 assembly
    0x236ef10: lea    rax,[rip+0xb2c4ef]        # 2e9b406 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cd6>
    0x236ef17: ret
    */
    throw "TODO: reconstruct 0x236ef10";
}
// XP2 pending 0x236ef20
void GameEffects::Effects::GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ef20: ret
    */
    throw "TODO: reconstruct 0x236ef20";
}
#endif // XP2 scaffold

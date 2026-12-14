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
    /* XP2 assembly
    0x2434900: push   rbx
    0x2434901: mov    rbx,rdi
    0x2434904: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434909: mov    rdi,rbx
    0x243490c: pop    rbx
    0x243490d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434900";
}
// XP2 pending 0x24efa30
GameEffects::Effects::GrantTourismPerExcessLuxuries::GrantTourismPerExcessLuxuries() {
    /* XP2 assembly
    0x24efa30: push   rbx
    0x24efa31: mov    rbx,rdi
    0x24efa34: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24efa39: mov    rax,QWORD PTR [rip+0x1627e00]        # 3b17840 <vtable for GameEffects::Effects::GrantTourismPerExcessLuxuries+0xce408>
    0x24efa40: add    rax,0x10
    0x24efa44: mov    QWORD PTR [rbx],rax
    0x24efa47: pop    rbx
    0x24efa48: ret
    */
    throw "TODO: reconstruct 0x24efa30";
}
// XP2 pending 0x236d700
const char * GameEffects::Effects::GrantTourismPerExcessLuxuries::GetTypeName() {
    /* XP2 assembly
    0x236d700: lea    rax,[rip+0xb2db5e]        # 2e9b265 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5b35>
    0x236d707: ret
    */
    throw "TODO: reconstruct 0x236d700";
}
// XP2 pending 0x236d710
void GameEffects::Effects::GrantTourismPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236d710: ret
    */
    throw "TODO: reconstruct 0x236d710";
}
#endif // XP2 scaffold

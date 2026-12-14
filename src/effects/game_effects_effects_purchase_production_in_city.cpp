#include "c6/effects/game_effects_effects_purchase_production_in_city.hpp"

#include "c6/builder.hpp"
#include "c6/player_effects.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::PurchaseProductionInCity
// XP2 pending 0x2434d30
GameEffects::Effects::PurchaseProductionInCity::~PurchaseProductionInCity() {
    /* XP2 assembly
    0x2434d30: push   rbx
    0x2434d31: mov    rbx,rdi
    0x2434d34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434d39: mov    rdi,rbx
    0x2434d3c: pop    rbx
    0x2434d3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434d30";
}
// XP2 pending 0x24f9c10
GameEffects::Effects::PurchaseProductionInCity::PurchaseProductionInCity() {
    /* XP2 assembly
    0x24f9c10: push   rbx
    0x24f9c11: mov    rbx,rdi
    0x24f9c14: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24f9c19: mov    rax,QWORD PTR [rip+0x16275b0]        # 3b211d0 <vtable for GameEffects::Effects::PurchaseProductionInCity+0xd6a68>
    0x24f9c20: add    rax,0x10
    0x24f9c24: mov    QWORD PTR [rbx],rax
    0x24f9c27: pop    rbx
    0x24f9c28: ret
    */
    throw "TODO: reconstruct 0x24f9c10";
}
// XP2 pending 0x2370f10
const char * GameEffects::Effects::PurchaseProductionInCity::GetTypeName() {
    /* XP2 assembly
    0x2370f10: lea    rax,[rip+0xb2a904]        # 2e9b81b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60eb>
    0x2370f17: ret
    */
    throw "TODO: reconstruct 0x2370f10";
}
// XP2 pending 0x2370f20
void GameEffects::Effects::PurchaseProductionInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2370f20: ret
    */
    throw "TODO: reconstruct 0x2370f20";
}
#endif // XP2 scaffold

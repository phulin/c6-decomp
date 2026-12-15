#include "GameEffects/Effects/PurchaseProductionInCity.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameEffects/Effects/Player.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameEffects::Effects {

PurchaseProductionInCity::PurchaseProductionInCity(Simulation::Modifiers::CityRewardBindings& data) : data(data) {}

// Linux XP2 RVA 0x2370f30
bool PurchaseProductionInCity::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    return true;
}

// Linux XP2 RVA 0x2370f50
bool PurchaseProductionInCity::Apply(GameCore::City::Instance& city) {
    auto& game = data.world.game.grants.game;
    const auto required = city.GetBuildQueue().GetCurrentBuildProgressRequired();
    const auto progress = Simulation::PlayerEffects::AsInt(city.GetBuildQueue().GetCurrentBuildProgress());
    auto* player = game.GetPlayer(city.GetOwner());
    if (!player || !player->IsValid(game.config)) return false;
    const auto remaining = static_cast<Simulation::Modifiers::Id>(std::uint32_t(required) - progress);
    const auto* treasury = player->GetTreasury();
    if (!treasury) throw std::logic_error("missing city owner treasury");
    const auto gold = Simulation::PlayerEffects::AsInt(treasury->GetGoldBalance());
    const auto purchase = std::min(remaining, gold / 2);
    const auto rules = data.rules(city);
    const auto* completion = data.completion ? data.completion(city) : nullptr;
    city.EditBuildQueue().AddProgress(rules, static_cast<Simulation::Modifiers::Id>(std::uint32_t(purchase) << 8), 0, true, completion);
    player->EditTreasury()->ChangeGoldBalance(static_cast<Simulation::Modifiers::Id>(0u - (std::uint32_t(purchase) << 9)));
    return true;
}

// Linux XP2 RVA 0x2371070
bool PurchaseProductionInCity::Remove(GameCore::City::Instance&) { return false; }

// Linux XP2 RVA 0x2371080
bool PurchaseProductionInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2370f10
const char* PurchaseProductionInCity::GetTypeName() { return "EFFECT_PURCHASE_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x2370f20
void PurchaseProductionInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f9c10
void PurchaseProductionInCity::Construct() {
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
    ::xp2::unimplemented(0x24f9c10);
}

} // namespace GameEffects::Effects

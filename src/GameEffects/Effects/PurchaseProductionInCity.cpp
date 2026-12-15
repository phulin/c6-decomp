#include "GameEffects/Effects/PurchaseProductionInCity.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370f30
bool PurchaseProductionInCity::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x2370f50
bool PurchaseProductionInCity::Apply(CityReference city) {
    const auto required = city->GetBuildQueue().GetCurrentBuildProgressRequired();
    const auto progress = GameCore::FixedPoint::AsInt(city->GetBuildQueue().GetCurrentBuildProgress());
    auto& player = GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(city->GetOwner()));
    if (!player.IsValid(player.game->config)) return false;
    const int remaining = int(unsigned(required) - unsigned(progress));
    const int gold = GameCore::FixedPoint::AsInt(player.GetTreasury()->GetGoldBalance());
    const int purchase = std::min(remaining, gold / 2);
    auto& queue = city->EditBuildQueue();
    queue.AddProgress(queue.CurrentProductionRules(), int(unsigned(purchase) << 8), 0, true);
    player.EditTreasury()->ChangeGoldBalance(int(0u - (unsigned(purchase) << 9)));
    return true;
}

// Linux XP2 RVA 0x2371070
bool PurchaseProductionInCity::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x2371080
bool PurchaseProductionInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2370f10
const char* PurchaseProductionInCity::GetTypeName() { return "EFFECT_PURCHASE_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x2370f20
void PurchaseProductionInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects

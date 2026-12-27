#include "FixedPointT.inl"
#include "GameEffects/Effects/PurchaseProductionInCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PurchaseProductionInCity.cpp.h"

// Linux XP2 RVA 0x2371080
bool GameEffects::Effects::PurchaseProductionInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370f10
const char * PurchaseProductionInCity::GetTypeName() { return "EFFECT_PURCHASE_PRODUCTION_IN_CITY"; }

// Linux XP2 RVA 0x2370f20
void PurchaseProductionInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2370f30
bool PurchaseProductionInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x2370f50
bool PurchaseProductionInCity::Apply(GameEffects::CityReference object) {
    const int required = object->GetBuildQueue().GetCurrentBuildProgressRequired();
    const int progress = object->GetBuildQueue().GetCurrentBuildProgress().AsInt();
    auto & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    if (!player.IsValid()) return false;

    int amount = required - progress;
    const GameCore::FixedPoint goldBalance = player.GetTreasury().GetGoldBalance();
    if (amount > goldBalance.AsInt() / 2) amount = goldBalance.AsInt() / 2;

    object->EditBuildQueue().AddProgress(GameCore::FixedPoint(amount), GameCore::FixedPoint(0), true);
    player.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-2 * amount));
    return true;
}

// Linux XP2 RVA 0x2371070
bool PurchaseProductionInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PurchaseProductionInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>> autoregPurchaseProductionInCity;
}

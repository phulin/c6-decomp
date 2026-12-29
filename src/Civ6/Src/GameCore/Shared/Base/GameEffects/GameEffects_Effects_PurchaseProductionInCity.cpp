#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PurchaseProductionInCity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PurchaseProductionInCity>> autoregPurchaseProductionInCity;
}

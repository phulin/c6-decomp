#include "GameEffects/Effects/AdjustCityCanPurchaseDistricts.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustCityCanPurchaseDistricts.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2ba0
const char * AdjustCityCanPurchaseDistricts::GetTypeName() { return "EFFECT_ADJUST_CITY_CAN_PURCHASE_DISTRICTS"; }

// Linux XP2 RVA 0x23a2bb0
void AdjustCityCanPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a2bc0
bool AdjustCityCanPurchaseDistricts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    b_CanPurchase = args.GetBooleanValue("CanPurchase", false);
    return true;
}

// Linux XP2 RVA 0x23a2c20
bool AdjustCityCanPurchaseDistricts::Apply(GameEffects::CityReference object) {
    object->EditGold().SetCanPurchaseDistricts(b_CanPurchase);
    return true;
}

// Linux XP2 RVA 0x23a2c40
bool AdjustCityCanPurchaseDistricts::Remove(GameEffects::CityReference object) {
    object->EditGold().SetCanPurchaseDistricts(!b_CanPurchase);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityCanPurchaseDistricts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityCanPurchaseDistricts>> autoregAdjustCityCanPurchaseDistricts;
}

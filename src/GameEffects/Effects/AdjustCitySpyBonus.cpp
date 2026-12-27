#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustCitySpyBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCitySpyBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347b30
const char * AdjustCitySpyBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_SPY_BONUS"; }

// Linux XP2 RVA 0x2347b40
void AdjustCitySpyBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2347b50
bool AdjustCitySpyBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2347bd0
bool AdjustCitySpyBonus::Apply(GameEffects::CityReference object) {
    object->ChangeEspionageDefenseBonus(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2347bf0
bool AdjustCitySpyBonus::Remove(GameEffects::CityReference object) {
    object->ChangeEspionageDefenseBonus(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCitySpyBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCitySpyBonus>> autoregAdjustCitySpyBonus;
}

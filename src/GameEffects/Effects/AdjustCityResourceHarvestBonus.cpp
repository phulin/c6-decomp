#include "FixedPointT.inl"
#include "GameCore/City/Resources.hpp"
#include "GameEffects/Effects/AdjustCityResourceHarvestBonus.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityResourceHarvestBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a39a0
const char * AdjustCityResourceHarvestBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_RESOURCE_HARVEST_BONUS"; }

// Linux XP2 RVA 0x23a39b0
void AdjustCityResourceHarvestBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a39c0
bool AdjustCityResourceHarvestBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a3a40
bool AdjustCityResourceHarvestBonus::Apply(GameEffects::CityReference object) {
    object->EditResources().ChangeHarvestBonusModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3a60
bool AdjustCityResourceHarvestBonus::Remove(GameEffects::CityReference object) {
    object->EditResources().ChangeHarvestBonusModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityResourceHarvestBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityResourceHarvestBonus>> autoregAdjustCityResourceHarvestBonus;
}

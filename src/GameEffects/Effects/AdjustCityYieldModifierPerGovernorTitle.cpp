#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityYieldModifierPerGovernorTitle.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustCityYieldModifierPerGovernorTitle.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3ec0
const char * AdjustCityYieldModifierPerGovernorTitle::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER_PER_GOVERNOR_TITLE"; }

// Linux XP2 RVA 0x23a3ed0
void AdjustCityYieldModifierPerGovernorTitle::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3ee0
bool AdjustCityYieldModifierPerGovernorTitle::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a3fb0
bool AdjustCityYieldModifierPerGovernorTitle::Apply(GameEffects::CityReference object) {
    object->ChangeYieldModifierPerGovernorTitle(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3ff0
bool AdjustCityYieldModifierPerGovernorTitle::Remove(GameEffects::CityReference object) {
    object->ChangeYieldModifierPerGovernorTitle(m_Yield, -m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityYieldModifierPerGovernorTitle.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle>> autoregAdjustCityYieldModifierPerGovernorTitle;
}

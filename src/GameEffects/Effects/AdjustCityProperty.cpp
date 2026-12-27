#include "FixedPointT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23476b0
const char * AdjustCityProperty::GetTypeName() { return "EFFECT_ADJUST_CITY_PROPERTY"; }

// Linux XP2 RVA 0x23476c0
void AdjustCityProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23476d0
bool AdjustCityProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x23477c0
bool AdjustCityProperty::Apply(GameEffects::CityReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value += m_Amount;
    properties.SetVariant(m_Key, value);
    GameCore::Game::GetInstance().GetSignals().OnCityPropertyChanged.Dispatch(object, m_Key, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2347830
bool AdjustCityProperty::Remove(GameEffects::CityReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value -= m_Amount;
    properties.SetVariant(m_Key, value);
    GameCore::Game::GetInstance().GetSignals().OnCityPropertyChanged.Dispatch(object, m_Key, -m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityProperty>> autoregAdjustCityProperty;
}

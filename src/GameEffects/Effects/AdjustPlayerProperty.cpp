#include "FixedPointT.inl"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerProperty.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234fa80
const char * AdjustPlayerProperty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PROPERTY"; }

// Linux XP2 RVA 0x234fa90
void AdjustPlayerProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234faa0
bool AdjustPlayerProperty::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Key = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
    return true;
}

// Linux XP2 RVA 0x234fb90
bool AdjustPlayerProperty::Apply(GameEffects::PlayerReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value += m_Amount;
    properties.SetVariant(m_Key, value);
    GameCore::Game::GetInstance().GetSignals().OnPlayerPropertyChanged.Dispatch(
        object, m_Key, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234fc00
bool AdjustPlayerProperty::Remove(GameEffects::PlayerReference object) {
    auto& properties = object->EditDynamicProperties();
    int value = properties.GetVariant(m_Key);
    value -= m_Amount;
    properties.SetVariant(m_Key, value);
    GameCore::Game::GetInstance().GetSignals().OnPlayerPropertyChanged.Dispatch(
        object, m_Key, -m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerProperty.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProperty>> autoregAdjustPlayerProperty;
}

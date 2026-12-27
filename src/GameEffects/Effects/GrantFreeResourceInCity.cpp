#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantFreeResourceInCity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantFreeResourceInCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ade0
const char * GrantFreeResourceInCity::GetTypeName() { return "EFFECT_GRANT_FREE_RESOURCE_IN_CITY"; }

// Linux XP2 RVA 0x236adf0
void GrantFreeResourceInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ae00
bool GrantFreeResourceInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ResourceType = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236aec0
bool GrantFreeResourceInCity::Apply(GameEffects::CityReference object) {
    GameCore::Context::Globals::EditPlayer(object->GetOwner())
        .EditResources()
        .ChangeFreeResources(m_ResourceType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x236aef0
bool GrantFreeResourceInCity::Remove(GameEffects::CityReference object) {
    GameCore::Context::Globals::EditPlayer(object->GetOwner())
        .EditResources()
        .ChangeFreeResources(m_ResourceType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeResourceInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeResourceInCity>> autoregGrantFreeResourceInCity;
}

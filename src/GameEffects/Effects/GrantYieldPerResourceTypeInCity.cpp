#include "FixedPointT.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantYieldPerResourceTypeInCity.cpp.h"

// Linux XP2 RVA 0x236f680
bool GameEffects::Effects::GrantYieldPerResourceTypeInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236f4e0
bool GrantYieldPerResourceTypeInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Resource = GameCore::ResourceTypes(
        args.GetDefinitionIndex("ResourceType", GameCore::Definitions::GetResourceDefinitions(), UINT32_MAX));
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Improved = args.GetBooleanValue("Improved", false);
    return true;
}

// Linux XP2 RVA 0x236f600
bool GrantYieldPerResourceTypeInCity::Apply(GameEffects::CityReference object) {
    const int amount = m_Amount * object->GetResources().CountLocalResourceTypes(m_Resource, m_Improved);
    GameCore::Context::Globals::EditPlayer(object->GetOwner()).GrantYield(m_Yield, FixedPointT<8u>(amount));
    return true;
}

// Linux XP2 RVA 0x236f4c0
const char * GrantYieldPerResourceTypeInCity::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_RESOURCE_IN_CITY"; }

// Linux XP2 RVA 0x236f4d0
void GrantYieldPerResourceTypeInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236f670
bool GrantYieldPerResourceTypeInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantYieldPerResourceTypeInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerResourceTypeInCity>> autoregGrantYieldPerResourceTypeInCity;
}

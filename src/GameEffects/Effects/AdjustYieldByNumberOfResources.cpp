#include "FixedPointT.inl"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustYieldByNumberOfResources.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustYieldByNumberOfResources.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235cdb0
const char * AdjustYieldByNumberOfResources::GetTypeName() { return "EFFECT_ADJUST_YIELD_BY_NUMBER_OF_RESOURCES"; }

// Linux XP2 RVA 0x235cdc0
void AdjustYieldByNumberOfResources::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235cdd0
bool AdjustYieldByNumberOfResources::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x235ce90
bool AdjustYieldByNumberOfResources::Apply(GameEffects::CityReference object) {
    object->EditResources().ChangeYieldByNumberOfResources(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x235ceb0
bool AdjustYieldByNumberOfResources::Remove(GameEffects::CityReference object) {
    object->EditResources().ChangeYieldByNumberOfResources(m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustYieldByNumberOfResources.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustYieldByNumberOfResources>> autoregAdjustYieldByNumberOfResources;
}

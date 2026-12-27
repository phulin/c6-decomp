#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustFollowerYieldModifier.hpp"
#include "GameCore/City/Instance.hpp"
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
#include "au/GameEffects/Effects/AdjustFollowerYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c3e0
const char * AdjustFollowerYieldModifier::GetTypeName() { return "EFFECT_ADJUST_FOLLOWER_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234c3f0
void AdjustFollowerYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c400
bool AdjustFollowerYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234c4c0
bool AdjustFollowerYieldModifier::Apply(GameEffects::CityReference object) {
    object->ChangeFollowerYieldModifier(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c4e0
bool AdjustFollowerYieldModifier::Remove(GameEffects::CityReference object) {
    object->ChangeFollowerYieldModifier(m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustFollowerYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFollowerYieldModifier>> autoregAdjustFollowerYieldModifier;
}

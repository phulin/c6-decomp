#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustDistrictYieldModifier.hpp"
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
#include "au/GameEffects/Effects/AdjustDistrictYieldModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b0e0
const char * AdjustDistrictYieldModifier::GetTypeName() { return "EFFECT_ADJUST_DISTRICT_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x234b0f0
void AdjustDistrictYieldModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b100
bool AdjustDistrictYieldModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234b1c0
bool AdjustDistrictYieldModifier::Apply(GameEffects::DistrictReference object) {
    object->ChangeAdjacencyYieldModifier(m_Yield, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234b1e0
bool AdjustDistrictYieldModifier::Remove(GameEffects::DistrictReference object) {
    object->ChangeAdjacencyYieldModifier(m_Yield, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDistrictYieldModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDistrictYieldModifier>> autoregAdjustDistrictYieldModifier;
}

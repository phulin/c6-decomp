#include "FixedPointT.inl"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustFeatureAppealModifier.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustFeatureAppealModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c050
const char * AdjustFeatureAppealModifier::GetTypeName() { return "EFFECT_ADJUST_FEATURE_APPEAL_MODIFIER"; }

// Linux XP2 RVA 0x234c060
void AdjustFeatureAppealModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c070
bool AdjustFeatureAppealModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234c130
bool AdjustFeatureAppealModifier::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeFeatureAppealModifier(m_Feature, m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c150
bool AdjustFeatureAppealModifier::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeFeatureAppealModifier(m_Feature, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustFeatureAppealModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>> autoregAdjustFeatureAppealModifier;
}

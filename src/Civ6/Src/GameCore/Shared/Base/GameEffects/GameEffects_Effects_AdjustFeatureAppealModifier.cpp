#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustFeatureAppealModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureAppealModifier>> autoregAdjustFeatureAppealModifier;
}

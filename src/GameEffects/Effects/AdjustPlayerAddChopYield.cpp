#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerAddChopYield.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerAddChopYield.cpp.h"

// Linux XP2 RVA 0x23d2590
bool GameEffects::Effects::AdjustPlayerAddChopYield::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2440
const char * AdjustPlayerAddChopYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADD_CHOP_YIELD"; }

// Linux XP2 RVA 0x23d2450
void AdjustPlayerAddChopYield::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d2460
bool AdjustPlayerAddChopYield::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_eFeature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d2550
bool AdjustPlayerAddChopYield::Apply(GameEffects::PlayerReference object) {
    object->AddChopFeatureBehavior(m_eFeature, false, m_eYield, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2570
bool AdjustPlayerAddChopYield::Remove(GameEffects::PlayerReference object) {
    object->RemoveChopFeatureBehavior(m_eFeature, false, m_eYield);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAddChopYield.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAddChopYield>> autoregAdjustPlayerAddChopYield;
}

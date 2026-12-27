#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/Effects/AdjustRockBandLevelImprovement.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustRockBandLevelImprovement.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6780
const char * AdjustRockBandLevelImprovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ROCK_BAND_LEVEL_IMPROVEMENT"; }

// Linux XP2 RVA 0x23d6790
void AdjustRockBandLevelImprovement::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d67a0
bool AdjustRockBandLevelImprovement::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eImprovementType = GameCore::ImprovementTypes(args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), -1));
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d6860
bool AdjustRockBandLevelImprovement::Apply(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedRockbandLevelImprovement(m_eImprovementType, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6880
bool AdjustRockBandLevelImprovement::Remove(GameEffects::UnitReference object) {
    object->EditRockBand().ChangeModifiedRockbandLevelImprovement(m_eImprovementType, static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustRockBandLevelImprovement.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRockBandLevelImprovement>> autoregAdjustRockBandLevelImprovement;
}

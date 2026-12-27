#include "FixedPointT.inl"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/Effects/AdjustFeatureNoImprovementAppealGovernor.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustFeatureNoImprovementAppealGovernor.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d03c0
const char * AdjustFeatureNoImprovementAppealGovernor::GetTypeName() { return "EFFECT_ADJUST_FEATURE_NO_IMPROVEMENT_APPEAL_GOVERNOR"; }

// Linux XP2 RVA 0x23d03d0
void AdjustFeatureNoImprovementAppealGovernor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d03e0
bool AdjustFeatureNoImprovementAppealGovernor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d0460
bool AdjustFeatureNoImprovementAppealGovernor::Apply(GameEffects::GovernorReference object) {
    object->ChangeFeatureNoImprovementAppealModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d0480
bool AdjustFeatureNoImprovementAppealGovernor::Remove(GameEffects::GovernorReference object) {
    object->ChangeFeatureNoImprovementAppealModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustFeatureNoImprovementAppealGovernor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor>> autoregAdjustFeatureNoImprovementAppealGovernor;
}

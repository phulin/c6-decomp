#include "FixedPointT.inl"
#include "GameCore/Governor/Instance.hpp"
#include "GameEffects/Effects/AdjustGovernorGrievenceScore.hpp"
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
#include "au/GameEffects/Effects/AdjustGovernorGrievenceScore.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0e50
const char * AdjustGovernorGrievenceScore::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_GRIEVENCE_SCORE"; }

// Linux XP2 RVA 0x23d0e60
void AdjustGovernorGrievenceScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d0e70
bool AdjustGovernorGrievenceScore::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Score = args.GetNumericValue("Score", 0).AsInt();
    m_Turns = args.GetNumericValue("Turns", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d0f40
bool AdjustGovernorGrievenceScore::Apply(GameEffects::GovernorReference object) {
    object->AddModifiedGrievancePoints(m_Score, m_Turns);
    return true;
}

// Linux XP2 RVA 0x23d0f60
bool AdjustGovernorGrievenceScore::Remove(GameEffects::GovernorReference object) {
    object->RemoveModifiedGrievancePoints(m_Score, m_Turns);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGovernorGrievenceScore.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGovernorGrievenceScore>> autoregAdjustGovernorGrievenceScore;
}

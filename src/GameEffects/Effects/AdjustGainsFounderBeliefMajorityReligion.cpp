#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameEffects/Effects/AdjustGainsFounderBeliefMajorityReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGainsFounderBeliefMajorityReligion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234caa0
const char * AdjustGainsFounderBeliefMajorityReligion::GetTypeName() { return "EFFECT_ADJUST_GAINS_FOUNDER_BELIEF_MAJORITY_RELIGION"; }

// Linux XP2 RVA 0x234cab0
void AdjustGainsFounderBeliefMajorityReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234cac0
bool AdjustGainsFounderBeliefMajorityReligion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x234cb20
bool AdjustGainsFounderBeliefMajorityReligion::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().SetFounderBeliefOfMajorityReligion(m_Enable);
    return true;
}

// Linux XP2 RVA 0x234cb40
bool AdjustGainsFounderBeliefMajorityReligion::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().SetFounderBeliefOfMajorityReligion(!m_Enable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGainsFounderBeliefMajorityReligion.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGainsFounderBeliefMajorityReligion>> autoregAdjustGainsFounderBeliefMajorityReligion;
}

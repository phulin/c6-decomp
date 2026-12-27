#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustDisableInfluence.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDisableInfluence.cpp.h"

// Linux XP2 RVA 0x23a4800
bool GameEffects::Effects::AdjustDisableInfluence::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4730
const char * AdjustDisableInfluence::GetTypeName() { return "EFFECT_ADJUST_DISABLE_INFLUENCE"; }

// Linux XP2 RVA 0x23a4740
void AdjustDisableInfluence::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4750
bool AdjustDisableInfluence::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bDisable = args.GetBooleanValue("Disable", false);
    return true;
}

// Linux XP2 RVA 0x23a47b0
bool AdjustDisableInfluence::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().SetNotEarningPoints(m_bDisable);
    return true;
}

// Linux XP2 RVA 0x23a47d0
bool AdjustDisableInfluence::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().SetNotEarningPoints(!m_bDisable);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDisableInfluence.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDisableInfluence>> autoregAdjustDisableInfluence;
}

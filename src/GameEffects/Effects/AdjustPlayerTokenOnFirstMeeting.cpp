#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerTokenOnFirstMeeting.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerTokenOnFirstMeeting.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350ab0
const char * AdjustPlayerTokenOnFirstMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TOKEN_ON_FIRST_MEETING"; }

// Linux XP2 RVA 0x2350ac0
void AdjustPlayerTokenOnFirstMeeting::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2350ad0
bool AdjustPlayerTokenOnFirstMeeting::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerTokenOnFirstMeeting.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTokenOnFirstMeeting>> autoregAdjustPlayerTokenOnFirstMeeting;
}

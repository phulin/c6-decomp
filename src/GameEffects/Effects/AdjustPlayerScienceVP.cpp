#include "FixedPointT.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerScienceVP.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4b30
const char * AdjustPlayerScienceVP::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS"; }

// Linux XP2 RVA 0x23d4b40
void AdjustPlayerScienceVP::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d4b50
bool AdjustPlayerScienceVP::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_xAmount = args.GetNumericValue("Amount", 0);
    return true;
}

// Linux XP2 RVA 0x23d4be0
bool AdjustPlayerScienceVP::Apply(GameEffects::PlayerReference object) {
    object->EditStats().ChangeScienceVictoryPoints(m_xAmount);
    return true;
}

// Linux XP2 RVA 0x23d4c20
bool AdjustPlayerScienceVP::Remove(GameEffects::PlayerReference object) {
    object->EditStats().ChangeScienceVictoryPoints(-m_xAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerScienceVP.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>> autoregAdjustPlayerScienceVP;
}

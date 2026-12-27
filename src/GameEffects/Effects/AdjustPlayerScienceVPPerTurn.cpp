#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerScienceVPPerTurn.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerScienceVPPerTurn.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4c60
const char * AdjustPlayerScienceVPPerTurn::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x23d4c70
void AdjustPlayerScienceVPPerTurn::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d4c80
bool AdjustPlayerScienceVPPerTurn::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_xAmount = args.GetNumericValue("Amount", 0);
    return true;
}

// Linux XP2 RVA 0x23d4d10
bool AdjustPlayerScienceVPPerTurn::Apply(GameEffects::PlayerReference object) {
    object->EditStats().ChangeScienceVictoryPointsPerTurn(m_xAmount);
    return true;
}

// Linux XP2 RVA 0x23d4d50
bool AdjustPlayerScienceVPPerTurn::Remove(GameEffects::PlayerReference object) {
    object->EditStats().ChangeScienceVictoryPointsPerTurn(-m_xAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerScienceVPPerTurn.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>> autoregAdjustPlayerScienceVPPerTurn;
}

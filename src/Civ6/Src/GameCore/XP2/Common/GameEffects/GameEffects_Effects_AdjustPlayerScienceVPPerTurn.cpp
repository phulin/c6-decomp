#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerScienceVPPerTurn.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVPPerTurn>> autoregAdjustPlayerScienceVPPerTurn;
}

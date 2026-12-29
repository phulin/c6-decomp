#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerScienceVP.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerScienceVP>> autoregAdjustPlayerScienceVP;
}

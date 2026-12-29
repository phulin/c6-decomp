#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerDiplomaticVP.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerDiplomaticVP.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d32d0
const char * AdjustPlayerDiplomaticVP::GetTypeName() { return "EFFECT_ADJUST_PLAYER_DIPLOMATIC_VICTORY_POINTS"; }

// Linux XP2 RVA 0x23d32e0
void AdjustPlayerDiplomaticVP::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3390
bool AdjustPlayerDiplomaticVP::Initialize(const GameEffects::EffectParameters & parameters) {
    TooltippedTrackedValue::Initialize(parameters);
    ArgumentProcessor args(parameters);
    m_bVictoryResolution = args.GetBooleanValue("VictoryResolution", false);
    return true;
}

// Linux XP2 RVA 0x23d32f0
bool AdjustPlayerDiplomaticVP::Apply(GameEffects::PlayerReference object) {
    auto & tracked = static_cast<TooltippedTrackedValue &>(*this);
    auto & value = object->EditStats().ChangeDiplomaticVictoryPoints();
    tracked.UpdateTrackedValue(value, tracked.GetChangeAmount());

    auto & stats = object->EditStats();
    const auto change = tracked.GetChangeAmount().AsInt();
    stats.SendDiploVPSignal(change, m_bVictoryResolution);
    return true;
}

// Linux XP2 RVA 0x23d3380
bool AdjustPlayerDiplomaticVP::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>> autoregAdjustPlayerDiplomaticVP;
}

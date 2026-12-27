#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerDiplomaticVP.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerDiplomaticVP.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerDiplomaticVP>> autoregAdjustPlayerDiplomaticVP;
}

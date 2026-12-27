#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerAllianceFavorMultiplier.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerAllianceFavorMultiplier.cpp.h"

// Linux XP2 RVA 0x23d26a0
bool GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d25a0
const char * AdjustPlayerAllianceFavorMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALLIANCE_FAVOR_MULTIPLIER"; }

// Linux XP2 RVA 0x23d25b0
void AdjustPlayerAllianceFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d25c0
bool AdjustPlayerAllianceFavorMultiplier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAllianceFavorMultiplier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAllianceFavorMultiplier>> autoregAdjustPlayerAllianceFavorMultiplier;
}

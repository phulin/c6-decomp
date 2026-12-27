#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerSuzerainFavorMultiplier.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerSuzerainFavorMultiplier.cpp.h"

// Linux XP2 RVA 0x23d53e0
bool GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d52e0
const char * AdjustPlayerSuzerainFavorMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER"; }

// Linux XP2 RVA 0x23d52f0
void AdjustPlayerSuzerainFavorMultiplier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d5300
bool AdjustPlayerSuzerainFavorMultiplier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerSuzerainFavorMultiplier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerSuzerainFavorMultiplier>> autoregAdjustPlayerSuzerainFavorMultiplier;
}

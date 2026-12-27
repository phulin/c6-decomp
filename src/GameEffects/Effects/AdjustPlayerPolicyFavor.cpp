#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerPolicyFavor.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerPolicyFavor.cpp.h"

// Linux XP2 RVA 0x23d4130
bool GameEffects::Effects::AdjustPlayerPolicyFavor::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3fd0
const char * AdjustPlayerPolicyFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POLICY_FAVOR"; }

// Linux XP2 RVA 0x23d3fe0
void AdjustPlayerPolicyFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3ff0
bool AdjustPlayerPolicyFavor::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_ePolicy = GameCore::PolicyTypes(args.GetDefinitionIndex(
        "PolicyType", GameCore::Definitions::GetPolicyDefinitions(), UINT32_MAX));
    m_iFavor = args.GetNumericValue("Favor", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerPolicyFavor.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerPolicyFavor>> autoregAdjustPlayerPolicyFavor;
}

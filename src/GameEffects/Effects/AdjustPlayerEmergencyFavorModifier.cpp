#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerEmergencyFavorModifier.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerEmergencyFavorModifier.cpp.h"

// Linux XP2 RVA 0x23d35d0
bool GameEffects::Effects::AdjustPlayerEmergencyFavorModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3410
const char * AdjustPlayerEmergencyFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_EMERGENCY_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3420
void AdjustPlayerEmergencyFavorModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3430
bool AdjustPlayerEmergencyFavorModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_AffectsMember = args.GetBooleanValue("Member", false);
    m_AffectsTarget = args.GetBooleanValue("Target", false);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d3510
bool AdjustPlayerEmergencyFavorModifier::Apply(GameEffects::PlayerReference object) {
    if (m_AffectsMember) {
        GameCore::Player::Congress::Edit(object->GetID()).ChangeEmergencyMemberFavorModifier(m_iAmount);
    }
    if (m_AffectsTarget) {
        GameCore::Player::Congress::Edit(object->GetID()).ChangeEmergencyTargetFavorModifier(m_iAmount);
    }
    return true;
}

// Linux XP2 RVA 0x23d3570
bool AdjustPlayerEmergencyFavorModifier::Remove(GameEffects::PlayerReference object) {
    if (m_AffectsMember) {
        GameCore::Player::Congress::Edit(object->GetID()).ChangeEmergencyMemberFavorModifier(m_iAmount);
    }
    if (m_AffectsTarget) {
        GameCore::Player::Congress::Edit(object->GetID()).ChangeEmergencyTargetFavorModifier(m_iAmount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerEmergencyFavorModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>> autoregAdjustPlayerEmergencyFavorModifier;
}

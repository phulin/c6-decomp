#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerEmergencyFavorModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentSlot.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerEmergencyFavorModifier>> autoregAdjustPlayerEmergencyFavorModifier;
}

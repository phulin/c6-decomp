#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerHealingFromDispersal.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerHealingFromDispersal.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3c60
const char * AdjustPlayerHealingFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3c80
bool AdjustPlayerHealingFromDispersal::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d3d20
bool AdjustPlayerHealingFromDispersal::Remove(GameEffects::PlayerReference object) {
    object->ChangeHealingFromDispersal(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23d3d00
bool AdjustPlayerHealingFromDispersal::Apply(GameEffects::PlayerReference object) {
    object->ChangeHealingFromDispersal(m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerHealingFromDispersal.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerHealingFromDispersal>> autoregAdjustPlayerHealingFromDispersal;
}

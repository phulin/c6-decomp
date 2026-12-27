#include "FixedPointT.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitHealingModifiers.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitHealingModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358160
const char * AdjustUnitHealingModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_MODIFIERS"; }

// Linux XP2 RVA 0x2358170
void AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358180
bool AdjustUnitHealingModifiers::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    const auto type = args.GetStringValue("Type", "");
    if (type == "ALL") m_Territory = GameCore::TerritoryTypes::ALL_TERRITORIES;
    else if (type == "FRIENDLY") m_Territory = GameCore::TerritoryTypes::FRIENDLY_TERRITORY;
    else if (type == "NEUTRAL") m_Territory = GameCore::TerritoryTypes::NEUTRAL_TERRITORY;
    else if (type == "ENEMY") m_Territory = GameCore::TerritoryTypes::ENEMY_TERRITORY;
    else return false;
    return true;
}

// Linux XP2 RVA 0x23583b0
bool AdjustUnitHealingModifiers::Apply(GameEffects::UnitReference object) {
    if (object) object->ChangeTerritoryHealing(m_Territory, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23583d0
bool AdjustUnitHealingModifiers::Remove(GameEffects::UnitReference object) {
    if (object) object->ChangeTerritoryHealing(m_Territory, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitHealingModifiers.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingModifiers>> autoregAdjustUnitHealingModifiers;
}

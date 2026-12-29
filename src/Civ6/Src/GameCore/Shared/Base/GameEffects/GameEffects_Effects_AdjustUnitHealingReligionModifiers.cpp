#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitHealingReligionModifiers.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitHealingReligionModifiers.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23583f0
const char * AdjustUnitHealingReligionModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_RELIGION_MODIFIERS"; }

// Linux XP2 RVA 0x2358400
void AdjustUnitHealingReligionModifiers::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2358410
bool AdjustUnitHealingReligionModifiers::Initialize(const GameEffects::EffectParameters & parameters) {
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

// Linux XP2 RVA 0x2358640
bool AdjustUnitHealingReligionModifiers::Apply(GameEffects::UnitReference object) {
    if (object) object->ChangeTerritoryHealingReligion(m_Territory, m_Amount);
    return true;
}

// Linux XP2 RVA 0x2358660
bool AdjustUnitHealingReligionModifiers::Remove(GameEffects::UnitReference object) {
    if (object) object->ChangeTerritoryHealingReligion(m_Territory, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHealingReligionModifiers>> autoregAdjustUnitHealingReligionModifiers;
}

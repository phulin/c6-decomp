#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitDirectLoyaltyDamage.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitDirectLoyaltyDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9350
const char * AdjustUnitDirectLoyaltyDamage::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIRECT_LOYALTY_DAMAGE"; }

// Linux XP2 RVA 0x23a9360
void AdjustUnitDirectLoyaltyDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9370
bool AdjustUnitDirectLoyaltyDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a93f0
bool AdjustUnitDirectLoyaltyDamage::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeDirectLoyaltyDamage(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23a9410
bool AdjustUnitDirectLoyaltyDamage::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().ChangeDirectLoyaltyDamage(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitDirectLoyaltyDamage>> autoregAdjustUnitDirectLoyaltyDamage;
}

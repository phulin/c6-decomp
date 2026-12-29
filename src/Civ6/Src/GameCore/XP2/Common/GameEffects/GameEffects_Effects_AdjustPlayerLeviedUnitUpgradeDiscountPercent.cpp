#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustPlayerLeviedUnitUpgradeDiscountPercent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerLeviedUnitUpgradeDiscountPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3d40
const char * AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LEVIED_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x23d3d50
void AdjustPlayerLeviedUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3d60
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d3de0
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Apply(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeLeviedUnitUpgradeDiscountPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d3e00
bool AdjustPlayerLeviedUnitUpgradeDiscountPercent::Remove(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeLeviedUnitUpgradeDiscountPercent(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>> autoregAdjustPlayerLeviedUnitUpgradeDiscountPercent;
}

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerUnitUpgradeDiscountPercent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerUnitUpgradeDiscountPercent.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2351e80
const char * AdjustPlayerUnitUpgradeDiscountPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_DISCOUNT_PERCENT"; }

// Linux XP2 RVA 0x2351e90
void AdjustPlayerUnitUpgradeDiscountPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2351ea0
bool AdjustPlayerUnitUpgradeDiscountPercent::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2351f20
bool AdjustPlayerUnitUpgradeDiscountPercent::Apply(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeUnitUpgradeDiscountPercent(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2351f40
bool AdjustPlayerUnitUpgradeDiscountPercent::Remove(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeUnitUpgradeDiscountPercent(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerUnitUpgradeDiscountPercent>> autoregAdjustPlayerUnitUpgradeDiscountPercent;
}

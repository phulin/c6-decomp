#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerLeviedUnitUpgradeDiscountPercent.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerLeviedUnitUpgradeDiscountPercent.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerLeviedUnitUpgradeDiscountPercent>> autoregAdjustPlayerLeviedUnitUpgradeDiscountPercent;
}

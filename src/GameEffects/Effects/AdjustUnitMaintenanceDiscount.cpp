#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustUnitMaintenanceDiscount.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitMaintenanceDiscount.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359520
const char * AdjustUnitMaintenanceDiscount::GetTypeName() { return "EFFECT_ADJUST_UNIT_MAINTENANCE_DISCOUNT"; }

// Linux XP2 RVA 0x2359530
void AdjustUnitMaintenanceDiscount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2359540
bool AdjustUnitMaintenanceDiscount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23595c0
bool AdjustUnitMaintenanceDiscount::Apply(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeMaintDiscountPerUnit(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23595e0
bool AdjustUnitMaintenanceDiscount::Remove(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeMaintDiscountPerUnit(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitMaintenanceDiscount.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMaintenanceDiscount>> autoregAdjustUnitMaintenanceDiscount;
}

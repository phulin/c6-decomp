#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustWMDMaintenanceModifier.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustWMDMaintenanceModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9e70
const char * AdjustWMDMaintenanceModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WMD_MAINTENANCE_MODIFIER"; }

// Linux XP2 RVA 0x23a9e80
void AdjustWMDMaintenanceModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a9e90
bool AdjustWMDMaintenanceModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a9f10
bool AdjustWMDMaintenanceModifier::Apply(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeMaintDiscountPerWMDModifier(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a9f30
bool AdjustWMDMaintenanceModifier::Remove(GameEffects::PlayerReference object) {
    object->EditTreasury().ChangeMaintDiscountPerWMDModifier(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustWMDMaintenanceModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>> autoregAdjustWMDMaintenanceModifier;
}

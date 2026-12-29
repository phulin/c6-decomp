#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustWMDMaintenanceModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWMDMaintenanceModifier>> autoregAdjustWMDMaintenanceModifier;
}

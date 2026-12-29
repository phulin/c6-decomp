#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitHiddenVisibility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitHiddenVisibility.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358680
const char * AdjustUnitHiddenVisibility::GetTypeName() { return "EFFECT_ADJUST_UNIT_HIDDEN_VISIBILITY"; }

// Linux XP2 RVA 0x2358690
void AdjustUnitHiddenVisibility::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23586a0
bool AdjustUnitHiddenVisibility::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bHidden = args.GetBooleanValue("Hidden", false);
    return true;
}

// Linux XP2 RVA 0x2358700
bool AdjustUnitHiddenVisibility::Apply(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().SetHiddenVisibility(object, m_bHidden);
    return true;
}

// Linux XP2 RVA 0x2358730
bool AdjustUnitHiddenVisibility::Remove(GameEffects::UnitReference object) {
    GameCore::Unit::Manager::Edit().SetHiddenVisibility(object, !m_bHidden);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitHiddenVisibility>> autoregAdjustUnitHiddenVisibility;
}

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitMoveAndAttack.h"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitMoveAndAttack.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23598d0
const char * AdjustUnitMoveAndAttack::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVE_AND_ATTACK"; }

// Linux XP2 RVA 0x23598e0
void AdjustUnitMoveAndAttack::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23598f0
bool AdjustUnitMoveAndAttack::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_CanAttack = args.GetBooleanValue("CanAttack", false);
    return true;
}

// Linux XP2 RVA 0x2359950
bool AdjustUnitMoveAndAttack::Apply(GameEffects::UnitReference object) {
    object->SetCanAttackAfterMoving(m_CanAttack);
    return true;
}

// Linux XP2 RVA 0x2359970
bool AdjustUnitMoveAndAttack::Remove(GameEffects::UnitReference object) {
    object->SetCanAttackAfterMoving(!m_CanAttack);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitMoveAndAttack>> autoregAdjustUnitMoveAndAttack;
}

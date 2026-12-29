#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitSeeHidden.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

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
#include "au/GameEffects/Effects/AdjustUnitSeeHidden.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b220
const char * AdjustUnitSeeHidden::GetTypeName() { return "EFFECT_ADJUST_UNIT_SEE_HIDDEN"; }

// Linux XP2 RVA 0x235b230
void AdjustUnitSeeHidden::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235b240
bool AdjustUnitSeeHidden::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bSeeHidden = args.GetBooleanValue("SeeHidden", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitSeeHidden>> autoregAdjustUnitSeeHidden;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b2a0
bool AdjustUnitSeeHidden::Apply(GameEffects::UnitReference object) {
    object->SetSeeHiddenType(GameCore::HiddenVisibilityTypes::HIDDEN_VISIBILITY_1);
    return true;
}

// Linux XP2 RVA 0x235b2c0
bool AdjustUnitSeeHidden::Remove(GameEffects::UnitReference object) {
    object->SetSeeHiddenType(GameCore::HiddenVisibilityTypes::NO_HIDDEN_VISIBILITY);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEnableWallAttackWholeGameSameReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttackWholeGameSameReligion.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356ef0
const char * AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_SAME_RELIGION"; }

// Linux XP2 RVA 0x2356f00
void AdjustUnitEnableWallAttackWholeGameSameReligion::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2356f10
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    return true;
}

// Linux XP2 RVA 0x2356f30
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeEnableWallAttackWholeGameSameReligion(1);
    return true;
}

// Linux XP2 RVA 0x2356f50
bool AdjustUnitEnableWallAttackWholeGameSameReligion::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeEnableWallAttackWholeGameSameReligion(-1);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligion>> autoregAdjustUnitEnableWallAttackWholeGameSameReligion;
}

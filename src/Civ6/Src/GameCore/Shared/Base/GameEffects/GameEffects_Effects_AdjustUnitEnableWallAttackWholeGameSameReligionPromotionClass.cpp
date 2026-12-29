#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass.h"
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
#include "au/GameEffects/Effects/AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356f70
const char * AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_SAME_RELIGION_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x2356f80
void AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356f90
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_PromotionClass = static_cast<GameCore::UnitPromotionClassTypes>(
        args.GetDefinitionIndex("PromotionClass", GameCore::Definitions::GetUnitPromotionClassDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2357000
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Apply(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeEnableWallAttackWholeGameSameReligionPromotionClass(1, m_PromotionClass);
    return true;
}

// Linux XP2 RVA 0x2357020
bool AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass::Remove(GameEffects::PlayerReference object) {
    object->EditReligion().ChangeEnableWallAttackWholeGameSameReligionPromotionClass(-1, m_PromotionClass);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>> autoregAdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass;
}

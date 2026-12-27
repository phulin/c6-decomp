#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass>> autoregAdjustUnitEnableWallAttackWholeGameSameReligionPromotionClass;
}

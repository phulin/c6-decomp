#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustUnitCombatCapture.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitCombatCapture.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355cc0
const char * AdjustUnitCombatCapture::GetTypeName() { return "EFFECT_ADJUST_UNIT_COMBAT_CAPTURE"; }

// Linux XP2 RVA 0x2355cd0
void AdjustUnitCombatCapture::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2355ce0
bool AdjustUnitCombatCapture::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_bCanCaptureCombatUnits = args.GetBooleanValue("CanCapture", false);
    m_eCapturedUnitType = GameCore::UnitTypes(args.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2355d80
bool AdjustUnitCombatCapture::Apply(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetCaptureCombatUnits(m_bCanCaptureCombatUnits);
    m_eCapturedUnitType = GameCore::Context::Globals::GetPlayer(object->GetOwner()).GetUnits().GetBuildUnit(m_eCapturedUnitType);
    if (m_eCapturedUnitType != GameCore::UnitTypes(-1))
        object->EditCombatModifiers().SetCapturedCombatUnitType(m_eCapturedUnitType);
    return true;
}

// Linux XP2 RVA 0x2355df0
bool AdjustUnitCombatCapture::Remove(GameEffects::UnitReference object) {
    object->EditCombatModifiers().SetCaptureCombatUnits(!m_bCanCaptureCombatUnits);
    object->EditCombatModifiers().SetCapturedCombatUnitType(GameCore::UnitTypes(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitCombatCapture.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>> autoregAdjustUnitCombatCapture;
}

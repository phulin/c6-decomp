#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitCombatCapture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitCombatCapture>> autoregAdjustUnitCombatCapture;
}

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitConvertsBarbarians.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustUnitConvertsBarbarians.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23568b0
const char * AdjustUnitConvertsBarbarians::GetTypeName() { return "EFFECT_ADJUST_UNIT_CONVERTS_BARBARIANS"; }

// Linux XP2 RVA 0x23568c0
void AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23568d0
bool AdjustUnitConvertsBarbarians::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Converts = args.GetBooleanValue("Converts", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitConvertsBarbarians>> autoregAdjustUnitConvertsBarbarians;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2356940
bool AdjustUnitConvertsBarbarians::Apply(GameEffects::UnitReference object) {
    object->EditReligion().SetConvertsBarbarians(m_Converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(GameEffects::UnitReference object) {
    object->EditReligion().SetConvertsBarbarians(m_Converts == 0);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityReligionIgnorePressure.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustCityReligionIgnorePressure.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3630
const char * AdjustCityReligionIgnorePressure::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGION_IGNORE_PRESSURE"; }

// Linux XP2 RVA 0x23a3640
void AdjustCityReligionIgnorePressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a3650
bool AdjustCityReligionIgnorePressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEnable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x23a36b0
bool AdjustCityReligionIgnorePressure::Apply(GameEffects::CityReference object) {
    object->EditReligion().SetReligionIgnorePressure(m_bEnable);
    return true;
}

// Linux XP2 RVA 0x23a36d0
bool AdjustCityReligionIgnorePressure::Remove(GameEffects::CityReference object) {
    object->EditReligion().SetReligionIgnorePressure(!m_bEnable);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityReligionIgnorePressure>> autoregAdjustCityReligionIgnorePressure;
}

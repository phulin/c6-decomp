#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustTourismBombConvertCity.h"
#include "au/GameEffects/Effects/UnitModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustTourismBombConvertCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6fa0
const char * AdjustTourismBombConvertCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_TOURISM_BOMB_CONVERT_CITY"; }

// Linux XP2 RVA 0x23d6fb0
void AdjustTourismBombConvertCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6fc0
bool AdjustTourismBombConvertCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bConvert = args.GetBooleanValue("Convert", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTourismBombConvertCity>> autoregAdjustTourismBombConvertCity;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7020
bool AdjustTourismBombConvertCity::Apply(GameEffects::UnitReference object) {
    if (m_bConvert) object->EditRockBand().AddTourismBombCityConvertCity();
    else object->EditRockBand().RemoveTourismBombCityConvertCity();
    return true;
}

// Linux XP2 RVA 0x23d7050
bool AdjustTourismBombConvertCity::Remove(GameEffects::UnitReference object) {
    if (m_bConvert) object->EditRockBand().RemoveTourismBombCityConvertCity();
    else object->EditRockBand().AddTourismBombCityConvertCity();
    return true;
}

} // namespace GameEffects::Effects

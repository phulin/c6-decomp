#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityAmenitiesFromCityStates.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityAmenitiesFromCityStates.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346020
const char * AdjustCityAmenitiesFromCityStates::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_CITY_STATES"; }

// Linux XP2 RVA 0x2346030
void AdjustCityAmenitiesFromCityStates::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2346040
bool AdjustCityAmenitiesFromCityStates::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23460c0
bool AdjustCityAmenitiesFromCityStates::Apply(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromCityStates(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23460e0
bool AdjustCityAmenitiesFromCityStates::Remove(GameEffects::CityReference object) {
    object->EditGrowth().ChangeAmenitiesFromCityStates(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityAmenitiesFromCityStates>> autoregAdjustCityAmenitiesFromCityStates;
}

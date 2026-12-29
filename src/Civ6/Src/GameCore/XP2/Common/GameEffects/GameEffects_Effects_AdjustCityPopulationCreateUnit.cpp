#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCityPopulationCreateUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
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
#include "au/GameEffects/Effects/AdjustCityPopulationCreateUnit.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cf0e0
const char * AdjustCityPopulationCreateUnit::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION_UNIT_CREATED"; }

// Linux XP2 RVA 0x23cf0f0
void AdjustCityPopulationCreateUnit::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23cf100
bool AdjustCityPopulationCreateUnit::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23cf1c0
bool AdjustCityPopulationCreateUnit::Apply(GameEffects::CityReference object) {
    object->ChangePopulationUnitCreated(m_Amount, m_UnitType);
    return true;
}

// Linux XP2 RVA 0x23cf1e0
bool AdjustCityPopulationCreateUnit::Remove(GameEffects::CityReference object) {
    object->ChangePopulationUnitCreated(static_cast<int>(0u - m_Amount), m_UnitType);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityPopulationCreateUnit>> autoregAdjustCityPopulationCreateUnit;
}

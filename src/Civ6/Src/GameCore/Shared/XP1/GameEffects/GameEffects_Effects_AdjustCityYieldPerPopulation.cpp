#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityYieldPerPopulation.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Effects/CityModifiers.cpp.h"

#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityYieldPerPopulation.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4030
const char * AdjustCityYieldPerPopulation::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_POPULATION"; }

// Linux XP2 RVA 0x23a4040
void AdjustCityYieldPerPopulation::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a4050
bool AdjustCityYieldPerPopulation::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsFloat();
    m_Yield = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType",
        GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerPopulation>> autoregAdjustCityYieldPerPopulation;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a4110
bool AdjustCityYieldPerPopulation::Apply(GameEffects::CityReference object) {
    object->ChangeExtraYieldPerPopulation(m_Yield, GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a4150
bool AdjustCityYieldPerPopulation::Remove(GameEffects::CityReference object) {
    object->ChangeExtraYieldPerPopulation(m_Yield, GameCore::FixedPoint(-m_Amount));
    return true;
}

} // namespace GameEffects::Effects

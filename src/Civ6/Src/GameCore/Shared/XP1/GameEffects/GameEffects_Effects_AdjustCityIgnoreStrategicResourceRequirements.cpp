#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustCityIgnoreStrategicResourceRequirements.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3490
const char * AdjustCityIgnoreStrategicResourceRequirements::GetTypeName() { return "EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS"; }

// Linux XP2 RVA 0x23a34a0
void AdjustCityIgnoreStrategicResourceRequirements::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a34b0
bool AdjustCityIgnoreStrategicResourceRequirements::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x23a3510
bool AdjustCityIgnoreStrategicResourceRequirements::Apply(GameEffects::CityReference object) {
    object->EditBuildQueue().SetIgnoreStrategicResourceRequirements(m_Ignore);
    return true;
}

// Linux XP2 RVA 0x23a3530
bool AdjustCityIgnoreStrategicResourceRequirements::Remove(GameEffects::CityReference object) {
    object->EditBuildQueue().SetIgnoreStrategicResourceRequirements(!m_Ignore);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>> autoregAdjustCityIgnoreStrategicResourceRequirements;
}

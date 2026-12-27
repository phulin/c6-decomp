#include "GameCore/City/BuildQueue.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameCore/City/Instance.inl"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>> autoregAdjustCityIgnoreStrategicResourceRequirements;
}

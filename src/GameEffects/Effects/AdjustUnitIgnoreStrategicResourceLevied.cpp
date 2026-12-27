#include "GameEffects/Effects/AdjustUnitIgnoreStrategicResourceLevied.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitIgnoreStrategicResourceLevied.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8010
const char * AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_STRATEGIC_RESOURCE_LEVIED"; }

// Linux XP2 RVA 0x23d8020
void AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d8030
bool AdjustUnitIgnoreStrategicResourceLevied::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Ignore = args.GetBooleanValue("Ignore", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitIgnoreStrategicResourceLevied.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>> autoregAdjustUnitIgnoreStrategicResourceLevied;
}

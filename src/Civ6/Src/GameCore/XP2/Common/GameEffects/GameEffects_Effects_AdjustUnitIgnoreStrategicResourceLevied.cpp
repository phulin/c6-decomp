#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustUnitIgnoreStrategicResourceLevied.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied>> autoregAdjustUnitIgnoreStrategicResourceLevied;
}

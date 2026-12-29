#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerCounterSpyYieldAwardPerLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerCounterSpyYieldAwardPerLevel.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e360
const char * AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_COUNTER_SPY_YIELD_AWARD_PER_LEVEL"; }

// Linux XP2 RVA 0x234e370
void AdjustPlayerCounterSpyYieldAwardPerLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234e380
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_PerXLevel = args.GetNumericValue("PerXLevels", 0).AsInt();
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234e480
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Apply(GameEffects::PlayerReference object) {
    object->EditEspionage().AddCounterSpyYieldAwardPerLevel(m_Yield, m_Amount, m_PerXLevel);
    return true;
}

// Linux XP2 RVA 0x234e4b0
bool AdjustPlayerCounterSpyYieldAwardPerLevel::Remove(GameEffects::PlayerReference object) {
    object->EditEspionage().RemoveCounterSpyYieldAwardPerLevel(m_Yield, m_Amount, m_PerXLevel);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerCounterSpyYieldAwardPerLevel>> autoregAdjustPlayerCounterSpyYieldAwardPerLevel;
}

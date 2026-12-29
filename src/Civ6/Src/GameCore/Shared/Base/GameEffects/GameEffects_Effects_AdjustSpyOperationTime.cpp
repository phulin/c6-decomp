#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustSpyOperationTime.h"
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
#include "au/GameEffects/Effects/AdjustSpyOperationTime.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23544c0
const char * AdjustSpyOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_TIME"; }

// Linux XP2 RVA 0x23544d0
void AdjustSpyOperationTime::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23544e0
bool AdjustSpyOperationTime::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eOperationType = GameCore::UnitOperationTypes(
        args.GetDefinitionIndex("OperationType", GameCore::Definitions::GetUnitOperationDefinitions(), UINT32_MAX));
    m_iReductionPercent = args.GetNumericValue("ReductionPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23545a0
bool AdjustSpyOperationTime::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().AddEspionageTimeReduction(m_eOperationType, m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x23545c0
bool AdjustSpyOperationTime::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().RemoveEspionageTimeReduction(m_eOperationType, m_iReductionPercent);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationTime>> autoregAdjustSpyOperationTime;
}

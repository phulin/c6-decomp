#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustSpyOffensiveOperationTime.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.parts/UnitOperation.auto.inl"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a8720
const char * AdjustSpyOffensiveOperationTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OFFENSIVE_OPERATION_TIME"; }

// Linux XP2 RVA 0x23a8730
void AdjustSpyOffensiveOperationTime::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a8740
bool AdjustSpyOffensiveOperationTime::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iReductionPercent = args.GetNumericValue("ReductionPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a87c0
bool AdjustSpyOffensiveOperationTime::Apply(GameEffects::UnitReference object) {
    const auto & definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        auto * definition = *it;
        const auto operation = static_cast<GameCore::UnitOperationTypes>(definition->GetCollectionIndex());
        if (definition->IsOffensive()) {
            object->EditEspionage().AddEspionageTimeReduction(operation, m_iReductionPercent);
        }
    }
    return true;
}

// Linux XP2 RVA 0x23a8850
bool AdjustSpyOffensiveOperationTime::Remove(GameEffects::UnitReference object) {
    const auto & definitions = GameCore::Definitions::GetUnitOperationDefinitions();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        auto * definition = *it;
        const auto operation = static_cast<GameCore::UnitOperationTypes>(definition->GetCollectionIndex());
        if (definition->IsOffensive()) {
            object->EditEspionage().RemoveEspionageTimeReduction(operation, m_iReductionPercent);
        }
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>> autoregAdjustSpyOffensiveOperationTime;
}

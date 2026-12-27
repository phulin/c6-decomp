#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustSpyOffensiveOperationTime.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/GetUnitOperationDefinitions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustSpyOffensiveOperationTime.cpp.h"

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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustSpyOffensiveOperationTime.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOffensiveOperationTime>> autoregAdjustSpyOffensiveOperationTime;
}

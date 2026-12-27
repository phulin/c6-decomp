#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustSpyEstablishTime.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustSpyEstablishTime.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2354250
const char * AdjustSpyEstablishTime::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_ESTABLISH_TIME"; }

// Linux XP2 RVA 0x2354260
void AdjustSpyEstablishTime::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2354270
bool AdjustSpyEstablishTime::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iReductionPercent = args.GetNumericValue("ReductionPercent", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2354310
bool AdjustSpyEstablishTime::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeEstablishInCityTimeReduction(m_iReductionPercent);
    return true;
}

// Linux XP2 RVA 0x2354330
bool AdjustSpyEstablishTime::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeEstablishInCityTimeReduction(static_cast<int>(0u - m_iReductionPercent));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustSpyEstablishTime.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyEstablishTime>> autoregAdjustSpyEstablishTime;
}

#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustSpyOperationChance.hpp"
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
#include "au/GameEffects/Effects/AdjustSpyOperationChance.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2354350
const char * AdjustSpyOperationChance::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_OPERATION_CHANCE"; }

// Linux XP2 RVA 0x2354360
void AdjustSpyOperationChance::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2354370
bool AdjustSpyOperationChance::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_eOperationType = GameCore::UnitOperationTypes(
        args.GetDefinitionIndex("OperationType", GameCore::Definitions::GetUnitOperationDefinitions(), UINT32_MAX));
    m_bOffensive = args.GetBooleanValue("Offensive", true);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2354460
bool AdjustSpyOperationChance::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().AddEspionageBonus(m_eOperationType, m_bOffensive, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2354490
bool AdjustSpyOperationChance::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().RemoveEspionageBonus(m_eOperationType, m_bOffensive, m_iAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustSpyOperationChance.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyOperationChance>> autoregAdjustSpyOperationChance;
}

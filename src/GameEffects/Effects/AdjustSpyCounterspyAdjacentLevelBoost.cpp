#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustSpyCounterspyAdjacentLevelBoost.hpp"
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
#include "au/GameEffects/Effects/AdjustSpyCounterspyAdjacentLevelBoost.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6c20
const char * AdjustSpyCounterspyAdjacentLevelBoost::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ADJACENT_LEVEL_BOOST"; }

// Linux XP2 RVA 0x23d6c30
void AdjustSpyCounterspyAdjacentLevelBoost::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6c40
bool AdjustSpyCounterspyAdjacentLevelBoost::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d6ce0
bool AdjustSpyCounterspyAdjacentLevelBoost::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeCounterSpyAdjacentLevelBoost(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d6d00
bool AdjustSpyCounterspyAdjacentLevelBoost::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().ChangeCounterSpyAdjacentLevelBoost(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustSpyCounterspyAdjacentLevelBoost.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyAdjacentLevelBoost>> autoregAdjustSpyCounterspyAdjacentLevelBoost;
}

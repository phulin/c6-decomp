#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.inl"
#include "GameEffects/Effects/AdjustSpyCounterspyEntireCity.hpp"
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
#include "GameCore/Definitions/Functions.hpp"
#include "au/GameEffects/Effects/AdjustSpyCounterspyEntireCity.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d6d20
const char * AdjustSpyCounterspyEntireCity::GetTypeName() { return "EFFECT_ADJUST_UNIT_SPY_COUNTERSPY_ENTIRE_CITY"; }

// Linux XP2 RVA 0x23d6d30
void AdjustSpyCounterspyEntireCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d6d40
bool AdjustSpyCounterspyEntireCity::Initialize(const GameEffects::EffectParameters & parameters) {
    (void)GameCore::Definitions::GetUnitOperationDefinitions();
    ArgumentProcessor args(parameters);
    m_bEntireCity = args.GetBooleanValue("EntireCity", true);
    return true;
}

// Linux XP2 RVA 0x23d6dc0
bool AdjustSpyCounterspyEntireCity::Apply(GameEffects::UnitReference object) {
    object->EditEspionage().SetCounterSpyEntireCity(m_bEntireCity);
    return true;
}

// Linux XP2 RVA 0x23d6de0
bool AdjustSpyCounterspyEntireCity::Remove(GameEffects::UnitReference object) {
    object->EditEspionage().SetCounterSpyEntireCity(!m_bEntireCity);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustSpyCounterspyEntireCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustSpyCounterspyEntireCity>> autoregAdjustSpyCounterspyEntireCity;
}

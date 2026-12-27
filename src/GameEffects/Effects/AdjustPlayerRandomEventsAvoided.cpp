#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustPlayerRandomEventsAvoided.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerRandomEventsAvoided.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4220
const char * AdjustPlayerRandomEventsAvoided::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_EVENT_AVOID"; }

// Linux XP2 RVA 0x23d4230
void AdjustPlayerRandomEventsAvoided::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4240
bool AdjustPlayerRandomEventsAvoided::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d42b0
bool AdjustPlayerRandomEventsAvoided::Apply(GameEffects::PlayerReference object) {
    object->SetAvoidedRandomEvents(m_Event);
    return true;
}

// Linux XP2 RVA 0x23d42d0
bool AdjustPlayerRandomEventsAvoided::Remove(GameEffects::PlayerReference object) {
    object->RemoveAvoidedRandomEvents(m_Event);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerRandomEventsAvoided.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerRandomEventsAvoided>> autoregAdjustPlayerRandomEventsAvoided;
}

#include "FixedPointT.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerStealTechBoosts.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerStealTechBoosts.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23501a0
const char * AdjustPlayerStealTechBoosts::GetTypeName() { return "EFFECT_ADJUST_PLAYER_STEAL_TECH_BOOSTS"; }

// Linux XP2 RVA 0x23501b0
void AdjustPlayerStealTechBoosts::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23501c0
bool AdjustPlayerStealTechBoosts::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2350240
bool AdjustPlayerStealTechBoosts::Apply(GameEffects::PlayerReference object) {
    object->EditEspionage().ChangeExtraStealTechBoosts(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2350260
bool AdjustPlayerStealTechBoosts::Remove(GameEffects::PlayerReference object) {
    object->EditEspionage().ChangeExtraStealTechBoosts(static_cast<int>(0u - m_iAmount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerStealTechBoosts.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerStealTechBoosts>> autoregAdjustPlayerStealTechBoosts;
}

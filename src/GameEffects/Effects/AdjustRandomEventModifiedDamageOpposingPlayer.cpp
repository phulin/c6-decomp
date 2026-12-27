#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustRandomEventModifiedDamageOpposingPlayer.hpp"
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
#include "au/GameEffects/Effects/AdjustRandomEventModifiedDamageOpposingPlayer.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d62b0
const char * AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeName() { return "EFFECT_ADJUST_RANDOM_EVENT_MODIFIED_DAMAGE_OPPOSING_PLAYER"; }

// Linux XP2 RVA 0x23d62c0
void AdjustRandomEventModifiedDamageOpposingPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d62d0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_Event = GameCore::RandomEventTypes(
        args.GetDefinitionIndex("RandomEventType", GameCore::Definitions::GetRandomEventDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d6390
bool AdjustRandomEventModifiedDamageOpposingPlayer::Apply(GameEffects::PlayerReference object) {
    object->ChangeRandomEventModifiedDamageOpposingPlayer(m_Amount, m_Event);
    return true;
}

// Linux XP2 RVA 0x23d63b0
bool AdjustRandomEventModifiedDamageOpposingPlayer::Remove(GameEffects::PlayerReference object) {
    object->ChangeRandomEventModifiedDamageOpposingPlayer(static_cast<int>(0u - m_Amount), m_Event);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustRandomEventModifiedDamageOpposingPlayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustRandomEventModifiedDamageOpposingPlayer>> autoregAdjustRandomEventModifiedDamageOpposingPlayer;
}

#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerOpenBordersFromInfluence.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerOpenBordersFromInfluence.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f5e0
const char * AdjustPlayerOpenBordersFromInfluence::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OPEN_BORDERS_FROM_INFLUENCE"; }

// Linux XP2 RVA 0x234f5f0
void AdjustPlayerOpenBordersFromInfluence::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f600
bool AdjustPlayerOpenBordersFromInfluence::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto* playerInterface = parameters.Owner->TryQueryInterface<IPlayerInterface>();
    if (!playerInterface) return false;
    m_OwnerID = playerInterface->GetPlayerId();
    return true;
}

// Linux XP2 RVA 0x234f630
bool AdjustPlayerOpenBordersFromInfluence::Apply(GameEffects::PlayerReference object) {
    object->EditInfluence().IncrementOpenBordersCount(m_OwnerID);
    return true;
}

// Linux XP2 RVA 0x234f650
bool AdjustPlayerOpenBordersFromInfluence::Remove(GameEffects::PlayerReference object) {
    object->EditInfluence().DecrementOpenBordersCount(m_OwnerID);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerOpenBordersFromInfluence.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOpenBordersFromInfluence>> autoregAdjustPlayerOpenBordersFromInfluence;
}

#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/PlayerAdjustFavorFromDelegations.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/PlayerAdjustFavorFromDelegations.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd4e0
const char * PlayerAdjustFavorFromDelegations::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_DELEGATIONS"; }

// Linux XP2 RVA 0x23dd4f0
void PlayerAdjustFavorFromDelegations::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd500
bool PlayerAdjustFavorFromDelegations::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dd580
bool PlayerAdjustFavorFromDelegations::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerDelegation(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd5a0
bool PlayerAdjustFavorFromDelegations::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerDelegation(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustFavorFromDelegations.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromDelegations>> autoregPlayerAdjustFavorFromDelegations;
}

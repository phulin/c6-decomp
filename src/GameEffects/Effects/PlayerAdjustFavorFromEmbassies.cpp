#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/PlayerAdjustFavorFromEmbassies.hpp"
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
#include "au/GameEffects/Effects/PlayerAdjustFavorFromEmbassies.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dd5c0
const char * PlayerAdjustFavorFromEmbassies::GetTypeName() { return "EFFECT_PLAYER_ADJUST_FAVOR_FROM_EMBASSIES"; }

// Linux XP2 RVA 0x23dd5d0
void PlayerAdjustFavorFromEmbassies::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dd5e0
bool PlayerAdjustFavorFromEmbassies::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23dd660
bool PlayerAdjustFavorFromEmbassies::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerEmbassy(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23dd680
bool PlayerAdjustFavorFromEmbassies::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeFavorPerEmbassy(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerAdjustFavorFromEmbassies.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerAdjustFavorFromEmbassies>> autoregPlayerAdjustFavorFromEmbassies;
}

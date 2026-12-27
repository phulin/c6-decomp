#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantPlayerRandomCivic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameEffects/Effects/GrantPlayerRandomCivic.cpp.h"

// Linux XP2 RVA 0x236bdb0
bool GameEffects::Effects::GrantPlayerRandomCivic::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236bd70
bool GrantPlayerRandomCivic::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto* subject = object->QueryInterface<GameEffects::IPlayerInterface>();
    auto* player = subject ? subject->EditPlayer() : nullptr;
    if (!player) return false;
    player->EditCulture().GrantRandomCivics(m_Amount);
    return true;
}

// Linux XP2 RVA 0x236bcd0
const char * GrantPlayerRandomCivic::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_CIVIC"; }

// Linux XP2 RVA 0x236bce0
void GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236bcf0
bool GrantPlayerRandomCivic::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantPlayerRandomCivic.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomCivic>> autoregGrantPlayerRandomCivic;
}

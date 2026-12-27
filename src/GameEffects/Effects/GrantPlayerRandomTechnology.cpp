#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantPlayerRandomTechnology.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantPlayerRandomTechnology.cpp.h"

// Linux XP2 RVA 0x236bea0
bool GameEffects::Effects::GrantPlayerRandomTechnology::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236bdc0
const char * GrantPlayerRandomTechnology::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_TECHNOLOGY"; }

// Linux XP2 RVA 0x236bdd0
void GrantPlayerRandomTechnology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236bde0
bool GrantPlayerRandomTechnology::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236be60
bool GrantPlayerRandomTechnology::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * playerInterface = object->QueryInterface<IPlayerInterface>();
    if (!playerInterface) return false;
    auto * player = playerInterface->EditPlayer();
    if (!player) return false;
    player->EditTechs().GrantRandomTechs(m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantPlayerRandomTechnology.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantPlayerRandomTechnology>> autoregGrantPlayerRandomTechnology;
}

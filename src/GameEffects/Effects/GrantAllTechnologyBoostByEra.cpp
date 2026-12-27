#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantAllTechnologyBoostByEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantAllTechnologyBoostByEra.cpp.h"

// Linux XP2 RVA 0x2369bc0
bool GameEffects::Effects::GrantAllTechnologyBoostByEra::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369ac0
const char * GrantAllTechnologyBoostByEra::GetTypeName() { return "EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x2369ad0
void GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2369ae0
bool GrantAllTechnologyBoostByEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_StartEra = GameCore::EraTypes(
        args.GetDefinitionIndex("StartEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    m_EndEra = GameCore::EraTypes(
        args.GetDefinitionIndex("EndEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2369bb0
bool GrantAllTechnologyBoostByEra::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantAllTechnologyBoostByEra.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantAllTechnologyBoostByEra>> autoregGrantAllTechnologyBoostByEra;
}

#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantBoostWithGreatPerson.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantBoostWithGreatPerson.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adf90
const char * GrantBoostWithGreatPerson::GetTypeName() { return "EFFECT_GRANT_BOOST_WITH_GREAT_PERSON"; }

// Linux XP2 RVA 0x23adfa0
void GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adfb0
bool GrantBoostWithGreatPerson::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bTechBoost = args.GetBooleanValue("TechBoost", true);
    m_bOtherPlayers = args.GetBooleanValue("OtherPlayers", true);
    m_eGreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClass", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23ae080
bool GrantBoostWithGreatPerson::Apply(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().AddGreatPersonEarnedBoost(m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return true;
}

// Linux XP2 RVA 0x23ae0b0
bool GrantBoostWithGreatPerson::Remove(GameEffects::PlayerReference object) {
    object->EditGreatPeoplePoints().RemoveGreatPersonEarnedBoost(m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantBoostWithGreatPerson.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantBoostWithGreatPerson>> autoregGrantBoostWithGreatPerson;
}

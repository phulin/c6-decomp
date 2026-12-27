#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/GrantRandomCivicBoostsOnNewEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantRandomCivicBoostsOnNewEra.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236cb10
const char * GrantRandomCivicBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236cb20
void GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236cb30
bool GrantRandomCivicBoostsOnNewEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ApplyImmediately = args.GetBooleanValue("ApplyImmediately", false);
    return true;
}

// Linux XP2 RVA 0x236cbe0
bool GrantRandomCivicBoostsOnNewEra::Apply(GameEffects::PlayerReference object) {
    object->EditCulture().SetNumFreeCivicBoostOnNewEra(m_Amount, m_ApplyImmediately);
    return true;
}

// Linux XP2 RVA 0x236cc00
bool GrantRandomCivicBoostsOnNewEra::Remove(GameEffects::PlayerReference object) {
    object->EditCulture().SetNumFreeCivicBoostOnNewEra(-m_Amount, false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantRandomCivicBoostsOnNewEra.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomCivicBoostsOnNewEra>> autoregGrantRandomCivicBoostsOnNewEra;
}

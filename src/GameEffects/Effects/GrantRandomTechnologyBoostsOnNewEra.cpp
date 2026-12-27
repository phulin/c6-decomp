#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameEffects/Effects/GrantRandomTechnologyBoostsOnNewEra.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantRandomTechnologyBoostsOnNewEra.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ce10
const char * GrantRandomTechnologyBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236ce20
void GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ce30
bool GrantRandomTechnologyBoostsOnNewEra::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_ApplyImmediately = args.GetBooleanValue("ApplyImmediately", false);
    return true;
}

// Linux XP2 RVA 0x236cee0
bool GrantRandomTechnologyBoostsOnNewEra::Apply(GameEffects::PlayerReference object) {
    object->EditTechs().SetNumFreeTechBoostOnNewEra(m_Amount, m_ApplyImmediately);
    return true;
}

// Linux XP2 RVA 0x236cf00
bool GrantRandomTechnologyBoostsOnNewEra::Remove(GameEffects::PlayerReference object) {
    object->EditTechs().SetNumFreeTechBoostOnNewEra(-m_Amount, false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantRandomTechnologyBoostsOnNewEra.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra>> autoregGrantRandomTechnologyBoostsOnNewEra;
}

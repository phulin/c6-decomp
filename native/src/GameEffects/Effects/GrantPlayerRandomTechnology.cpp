#include "FixedPointT.inl"
#include "GameEffects/Effects/GrantPlayerRandomTechnology.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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

} // namespace GameEffects::Effects

#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantFreeGreatPersonClassInCity.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantFreeGreatPersonClassInCity.cpp.h"

// Linux XP2 RVA 0x236ac90
bool GameEffects::Effects::GrantFreeGreatPersonClassInCity::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ab40
const char * GrantFreeGreatPersonClassInCity::GetTypeName() { return "EFFECT_GRANT_GREAT_PERSON_CLASS_IN_CITY"; }

// Linux XP2 RVA 0x236ab50
void GrantFreeGreatPersonClassInCity::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ab60
bool GrantFreeGreatPersonClassInCity::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_GreatPersonClassType = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236ac20
bool GrantFreeGreatPersonClassInCity::Apply(GameEffects::CityReference object) {
    GameCore::Context::Globals::GetGame();
    auto & greatPeople = GameCore::Game::GreatPeople::Edit();
    for (int i = 0; i < m_Amount; ++i)
        greatPeople.AwardFreePersonByClass(object->GetOwner(), m_GreatPersonClassType);
    return true;
}

// Linux XP2 RVA 0x236ac80
bool GrantFreeGreatPersonClassInCity::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantFreeGreatPersonClassInCity.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantFreeGreatPersonClassInCity>> autoregGrantFreeGreatPersonClassInCity;
}

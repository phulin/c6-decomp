#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/CityGrantHero.cpp.h"

// Linux XP2 RVA 0x235ed90
bool GameEffects::Effects::CityGrantHero::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ebd0
const char * CityGrantHero::GetTypeName() { return "EFFECT_CITY_GRANT_HERO"; }

// Linux XP2 RVA 0x235ebe0
void CityGrantHero::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("HeroClassType")
        .Description("The Hero Class to grant.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_HEROCLASS")
        .IsRequired();
    info.Argument("LocationBuildingType")
        .Description("The Building in the city that the Hero will spawn at and be linked with.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_BUILDING")
        .IsRequired();
}

// Linux XP2 RVA 0x235ed80
bool CityGrantHero::Remove(GameEffects::CityReference object) { return false; }

// Linux XP2 RVA 0x235ed30
bool CityGrantHero::Apply(GameEffects::CityReference city) {
    GameCore::Game::HeroesManager::Edit().CreateHero(
        city->GetOwner(), m_HeroClassType, city->GetLocation(), m_LocationBuildingType);
    return false;
}

// Linux XP2 RVA 0x235ec80
bool CityGrantHero::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_HeroClassType = GameCore::HeroClassTypes(
        args.GetDefinitionIndex("HeroClassType", GameCore::Definitions::GetHeroClassDefinitions(), -1));
    m_LocationBuildingType = GameCore::BuildingTypes(
        args.GetDefinitionIndex("LocationBuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/CityGrantHero.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>> autoregCityGrantHero;
}

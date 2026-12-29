#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityGrantHero.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::CityGrantHero>> autoregCityGrantHero;
}

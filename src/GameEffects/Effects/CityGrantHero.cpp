#include "GameCore/Definition/Building_XP2.hpp"
#include "GameEffects/Effects/CityGrantHero.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235ebd0
const char* CityGrantHero::GetTypeName() { return "EFFECT_CITY_GRANT_HERO"; }

// Linux XP2 RVA 0x235ebe0
void CityGrantHero::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("HeroClassType")
        .Description("The Hero Class to grant.")
        .ArgumentType("database")
        .DatabaseKind("KIND_HEROCLASS")
        .IsRequired();
    info.Argument("LocationBuildingType")
        .Description("The Building in the city that the Hero will spawn at and be linked with.")
        .ArgumentType("database")
        .DatabaseKind("KIND_BUILDING")
        .IsRequired();
}

// Linux XP2 RVA 0x235ed90
bool CityGrantHero::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x24d1fb0
CityGrantHero::CityGrantHero(Simulation::Modifiers::WorldBindings& bindings)
    : data_(bindings) {}

// Linux XP2 RVA 0x2433ba0
CityGrantHero::~CityGrantHero() = default;

// Linux XP2 RVA 0x235ec80
bool CityGrantHero::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    m_HeroClassType = static_cast<GameCore::HeroClassTypes>(
        args.GetDefinitionIndex("HeroClassType", data_.hero_classes, UINT32_MAX));
    m_LocationBuildingType = static_cast<GameCore::BuildingTypes>(-1);
    std::string type;
    if (args.TryGetValue("LocationBuildingType", type)) {
        for (const auto& row : data_.buildings) {
            if (type != row.GetTypeName()) continue;
            m_LocationBuildingType = static_cast<GameCore::BuildingTypes>(row.collection_index);
            break;
        }
    }
    return true;
}

// Linux XP2 RVA 0x235ed30
bool CityGrantHero::Apply(GameCore::City::Instance& city) {
    auto* manager = data_.terrain.world.build.game.grants.hero_manager;
    if (manager) manager->CreateHero(city.GetOwner(), static_cast<int>(m_HeroClassType),
                                     city.GetLocation(), static_cast<int>(m_LocationBuildingType));
    return false;
}

// Linux XP2 RVA 0x235ed80
bool CityGrantHero::Remove(GameCore::City::Instance&) { return false; }

} // namespace GameEffects::Effects

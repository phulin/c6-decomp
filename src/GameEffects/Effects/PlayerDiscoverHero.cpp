#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370580
const char* PlayerDiscoverHero::GetTypeName() { return "EFFECT_PLAYER_DISCOVER_HERO"; }

// Linux XP2 RVA 0x2370590
void PlayerDiscoverHero::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("HeroClassType")
        .Description("The Hero Class to grant.")
        .ArgumentType("database")
        .DatabaseKind("KIND_HEROCLASS")
        .IsRequired();
}

// Linux XP2 RVA 0x23707e0
bool PlayerDiscoverHero::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x24f8150
PlayerDiscoverHero::PlayerDiscoverHero(Simulation::Modifiers::WorldBindings& bindings)
    : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2434c80
PlayerDiscoverHero::~PlayerDiscoverHero() = default;

// Linux XP2 RVA 0x23705e0
bool PlayerDiscoverHero::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor args(definition, context);
    m_eHeroClassType = static_cast<GameCore::HeroClassTypes>(
        args.GetDefinitionIndex("HeroClassType", data_.hero_classes, UINT32_MAX));
    m_bRandomHero = args.GetBooleanValue("RandomHero", true);
    return true;
}

// Linux XP2 RVA 0x2370680
bool PlayerDiscoverHero::Apply(const Player& object) {
    auto* manager = data_.terrain.world.build.game.grants.hero_manager;
    if (!manager || !data_.EditSubject(object)) return false;
    auto& player = manager->players.at(object.GetID());
    int hero = static_cast<int>(m_eHeroClassType);
    if (hero == -1 || m_bRandomHero) hero = player.GetNextHeroClassDiscovery();
    if (hero != -1) player.SetHeroDiscovered(hero, true, {1});
    return true;
}

// Linux XP2 RVA 0x23707d0
bool PlayerDiscoverHero::Remove(const Player&) { return false; }

} // namespace GameEffects::Effects

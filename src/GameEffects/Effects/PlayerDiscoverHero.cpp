#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/HeroDiscoverySourceData.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "String/BasicT.inl"
#include "au/GameEffects/Effects/PlayerDiscoverHero.cpp.h"

// Linux XP2 RVA 0x23707e0
bool GameEffects::Effects::PlayerDiscoverHero::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2370580
const char * PlayerDiscoverHero::GetTypeName() { return "EFFECT_PLAYER_DISCOVER_HERO"; }

// Linux XP2 RVA 0x2370590
void PlayerDiscoverHero::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("HeroClassType")
        .Description("The Hero Class to grant.")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_HEROCLASS")
        .IsRequired();
}

// Linux XP2 RVA 0x23707d0
bool PlayerDiscoverHero::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x23705e0
bool PlayerDiscoverHero::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eHeroClassType = GameCore::HeroClassTypes(
        args.GetDefinitionIndex("HeroClassType", GameCore::Definitions::GetHeroClassDefinitions(), -1));
    m_bRandomHero = args.GetBooleanValue("RandomHero", true);
    return true;
}

// Linux XP2 RVA 0x2370680
bool PlayerDiscoverHero::Apply(GameEffects::PlayerReference object) {
    GameCore::HeroClassTypes heroClass = m_eHeroClassType;
    GameCore::Player::HeroDiscoverySourceData source;
    source.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_PROJECT;

    if (m_eHeroClassType != GameCore::HeroClassTypes(-1) && !m_bRandomHero) {
        object->EditHeroes().SetHeroDiscovered(m_eHeroClassType, true, source);
    } else {
        heroClass = object->EditHeroes().GetNextHeroClassDiscovery();
        if (heroClass != GameCore::HeroClassTypes(-1)) {
            object->EditHeroes().SetHeroDiscovered(heroClass, true, source);
        } else {
            heroClass = GameCore::HeroClassTypes(-1);
        }
    }

    GameCore::Game::HeroesManager::Get().LogEvent(heroClass, object->GetID(),
        ::String::Basic("Discovered by: Heroic Tales Project (EFFECT_PLAYER_DISCOVER_HERO)"));
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>> autoregPlayerDiscoverHero;
}

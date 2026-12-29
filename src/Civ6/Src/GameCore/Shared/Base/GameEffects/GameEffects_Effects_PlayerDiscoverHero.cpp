#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerDiscoverHero.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::PlayerDiscoverHero>> autoregPlayerDiscoverHero;
}

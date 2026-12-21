#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/PlayerDiscoverHero.hpp"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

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
        .ArgumentType("database")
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

} // namespace GameEffects::Effects

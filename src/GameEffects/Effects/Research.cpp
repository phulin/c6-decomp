#include "GameEffects/Effects/Research.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <optional>

namespace Simulation::ResearchEffects {
namespace {
// Resolve rule graphs and callbacks alongside the subject's active components.
// During initialization the roster can exist before upkeep or a player ID.
struct ResearchContext {
    const GameCore::Game::Techs& technologies;
    const GameCore::Game::Culture& civics;
    const Research::ResearchEffects& effects;
    GameCore::Random& gameplay;
    const Civics::CultureTurn* turn;
    Initialization::GrantPlayer* starting;
};

std::optional<ResearchContext> ResolveResearch(GameCore::Player::Instance& player) {
    auto* starting = player.EditUnits();
    auto* grants = starting ? starting->grants : player.game ? player.game->grants : nullptr;
    auto* game = grants ? &grants->game : player.game;
    if (!game) return {};
    if (auto* upkeep = player.active_upkeep())
        return ResearchContext{upkeep->tech_rules, upkeep->civic_rules, upkeep->research_effects,
                               game->gameplay, &upkeep->culture_turn, nullptr};
    if (!grants) return {};
    if (!starting) {
        auto it = grants->players.find(player.GetID());
        if (it == grants->players.end()) return {};
        starting = &it->second;
    }
    if (starting->grants != grants) return {};
    return ResearchContext{grants->techs, grants->civics, starting->research_effects,
                           game->gameplay, nullptr, starting};
}

Id negate(Id amount) {
    return static_cast<Id>(0u - static_cast<std::uint32_t>(amount));
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x25a09b0
GrantBoostWithGreatPerson::GrantBoostWithGreatPerson() = default;

// Linux XP2 RVA 0x23adfb0
bool GrantBoostWithGreatPerson::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_bTechBoost = args.GetBooleanValue("TechBoost", true);
    m_bOtherPlayers = args.GetBooleanValue("OtherPlayers", true);
    m_eGreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClass", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x23ae080
bool GrantBoostWithGreatPerson::Apply(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->AddGreatPersonEarnedBoost(int(m_eGreatPersonClass), m_bTechBoost, m_bOtherPlayers);
    return true;
}

// Linux XP2 RVA 0x23ae0b0
bool GrantBoostWithGreatPerson::Remove(PlayerReference player) {
    auto* points = player->EditGreatPeoplePoints();
    if (!points) return false;
    points->RemoveGreatPersonEarnedBoost(int(m_eGreatPersonClass), m_bTechBoost, m_bOtherPlayers);
    return true;
}

// Linux XP2 RVA 0x2431780
bool AdjustCivicBoost::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2432a20
bool AdjustTechnologyBoost::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23499f0
bool AdjustCivicBoost::Initialize(const Simulation::ResearchEffects::Object& context, const Simulation::ResearchEffects::Arguments& args) {
    owner = context;
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2349ac0
void AdjustCivicBoost::AttachModifier(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2349ad0
void AdjustCivicBoost::DetachModifier(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2349ae0
void AdjustCivicBoost::BeforeUpdate(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2349af0
void AdjustCivicBoost::AfterUpdate(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2349b00
bool AdjustCivicBoost::Apply(const Simulation::ResearchEffects::Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->culture.ChangeModifiedBoost(amount);
    return true;
}

// Linux XP2 RVA 0x2349b40
bool AdjustCivicBoost::Remove(const Simulation::ResearchEffects::Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->culture.ChangeModifiedBoost(Simulation::ResearchEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2354600
bool AdjustTechnologyBoost::Initialize(const Simulation::ResearchEffects::Object& context, const Simulation::ResearchEffects::Arguments& args) {
    owner = context;
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23546e0
void AdjustTechnologyBoost::AttachModifier(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x23546f0
void AdjustTechnologyBoost::DetachModifier(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2354700
void AdjustTechnologyBoost::BeforeUpdate(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2354710
void AdjustTechnologyBoost::AfterUpdate(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x2354720
bool AdjustTechnologyBoost::Apply(const Simulation::ResearchEffects::Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->techs.ChangeModifiedBoost(amount);
    return true;
}

// Linux XP2 RVA 0x2354760
bool AdjustTechnologyBoost::Remove(const Simulation::ResearchEffects::Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->techs.ChangeModifiedBoost(Simulation::ResearchEffects::negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c700
bool AdjustFreeCivicBoostWonderEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c780
bool AdjustFreeCivicBoostWonderEra::Apply(PlayerReference player) {
    player->EditCulture()->ChangeFreeCivicBoostWonderEra(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c7a0
bool AdjustFreeCivicBoostWonderEra::Remove(PlayerReference player) {
    player->EditCulture()->ChangeFreeCivicBoostWonderEra(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234c7c0
bool AdjustFreeCivicBoostWonderEra::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234c8e0
bool AdjustFreeTechBoostWonderEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x234c960
bool AdjustFreeTechBoostWonderEra::Apply(PlayerReference player) {
    player->EditTechs()->ChangeFreeTechBoostWonderEra(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c980
bool AdjustFreeTechBoostWonderEra::Remove(PlayerReference player) {
    player->EditTechs()->ChangeFreeTechBoostWonderEra(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x234c9a0
bool AdjustFreeTechBoostWonderEra::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x24ea1d0
GrantPlayerRandomCivic::GrantPlayerRandomCivic() = default;

// Linux XP2 RVA 0x236bcf0
bool GrantPlayerRandomCivic::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236bd70
bool GrantPlayerRandomCivic::Apply(const ModifierObjectReference& subject, int) {
    auto* view = subject ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    auto* player = view ? view->EditPlayer() : nullptr;
    if (!player) return false;
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    auto* culture = player->EditCulture();
    if (live->turn) {
        culture->GrantRandomCivics(live->civics, m_Amount, live->gameplay, *live->turn);
    } else {
        auto& state = *live->starting;
        auto& grants = *state.grants;
        const Simulation::Policies::Context context{grants.policies, live->civics, *culture, live->technologies,
            state.techs, grants.game.GetCurrentGameTurn(), grants.ConfiguredEra(), player->GetEra()};
        Simulation::Civics::CultureTurn turn;
        turn.policies = &state.policies;
        turn.context = &context;
        turn.policy_signal = state.policy_observer;
        culture->GrantRandomCivics(live->civics, m_Amount, live->gameplay, turn);
    }
    return true;
}

// Linux XP2 RVA 0x236bdb0
bool GrantPlayerRandomCivic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24ea730
GrantPlayerRandomTechnology::GrantPlayerRandomTechnology() = default;

// Linux XP2 RVA 0x236bde0
bool GrantPlayerRandomTechnology::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x236be60
bool GrantPlayerRandomTechnology::Apply(const ModifierObjectReference& subject, int) {
    auto* view = subject ? subject->QueryInterface<IPlayerInterface>() : nullptr;
    auto* player = view ? view->EditPlayer() : nullptr;
    if (!player) return false;
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditTechs()->GrantRandomTechs(live->technologies, m_Amount, live->gameplay, live->effects);
    return true;
}

// Linux XP2 RVA 0x236bea0
bool GrantPlayerRandomTechnology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bfb0
bool GrantPlayerSpecificTechBoostGreatPerson::Initialize(const Simulation::ResearchEffects::Object& context, const Simulation::ResearchEffects::Arguments& args) {
    tech = args.tech_type;
    grant_tech_if_boosted = args.grant_tech_if_boosted;
    owner = context;
    return true;
}

// Linux XP2 RVA 0x236c0a0
void GrantPlayerSpecificTechBoostGreatPerson::AttachModifier(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x236c0b0
void GrantPlayerSpecificTechBoostGreatPerson::DetachModifier(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x236c0c0
void GrantPlayerSpecificTechBoostGreatPerson::BeforeUpdate(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x236c0d0
void GrantPlayerSpecificTechBoostGreatPerson::AfterUpdate(Simulation::ResearchEffects::Id) const {}

// Linux XP2 RVA 0x236c0e0
bool GrantPlayerSpecificTechBoostGreatPerson::Apply(const Simulation::ResearchEffects::Resolve& resolve) const {
    auto* player = resolve(owner);
    if (!player) return false;
    auto& techs = player->techs;
    const auto& game = player->technologies;
    if (grant_tech_if_boosted && techs.HasBoostBeenTriggered(game, tech)) {
        if (!techs.HasTech(game, tech)) {
            const auto cost = static_cast<std::uint32_t>(techs.GetResearchCost(game, tech));
            techs.SetResearchProgress(game, tech, static_cast<Simulation::ResearchEffects::Id>(cost << 8), player->effects);
        }
    } else {
        techs.TriggerBoost(game, tech, 3, player->effects);
    }
    return false;
}

// Linux XP2 RVA 0x236c1a0
bool GrantPlayerSpecificTechBoostGreatPerson::Remove(const Simulation::ResearchEffects::Resolve&) const { return false; }

// Linux XP2 RVA 0x236c1b0
bool GrantPlayerSpecificTechBoostGreatPerson::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24eb770
GrantPlayerSpecificTechnology::GrantPlayerSpecificTechnology() = default;

// Linux XP2 RVA 0x236c210
bool GrantPlayerSpecificTechnology::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_TechType = GameCore::TechTypes(
        args.GetDefinitionIndex("TechType", GameCore::Definitions::GetTechnologyDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236c280
bool GrantPlayerSpecificTechnology::Apply(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    if (!player->GetTechs()->HasTech(live->technologies, int(m_TechType)))
        player->EditTechs()->SetTech(live->technologies, int(m_TechType), true, live->effects);
    return false;
}

// Linux XP2 RVA 0x236c2d0
bool GrantPlayerSpecificTechnology::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236c2e0
bool GrantPlayerSpecificTechnology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24e2460
GrantAllTechnologyBoostByEra::GrantAllTechnologyBoostByEra() = default;

// Linux XP2 RVA 0x2369ae0
bool GrantAllTechnologyBoostByEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_StartEra = GameCore::EraTypes(
        args.GetDefinitionIndex("StartEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    m_EndEra = GameCore::EraTypes(
        args.GetDefinitionIndex("EndEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2369b90
bool GrantAllTechnologyBoostByEra::Apply(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditTechs()->GrantAllBoostsByEra(live->technologies, int(m_StartEra), int(m_EndEra), live->effects);
    return false;
}

// Linux XP2 RVA 0x2369bb0
bool GrantAllTechnologyBoostByEra::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x2369bc0
bool GrantAllTechnologyBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24ed460
GrantRandomCivicBoostByEra::GrantRandomCivicBoostByEra() = default;

// Linux XP2 RVA 0x236c9d0
bool GrantRandomCivicBoostByEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_StartEra = GameCore::EraTypes(
        args.GetDefinitionIndex("StartEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    m_EndEra = GameCore::EraTypes(
        args.GetDefinitionIndex("EndEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236cac0
bool GrantRandomCivicBoostByEra::Apply(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditCulture()->GrantRandomBoostsByEra(live->civics, m_Amount, int(m_StartEra), int(m_EndEra),
        live->gameplay);
    return false;
}

// Linux XP2 RVA 0x236caf0
bool GrantRandomCivicBoostByEra::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236cb00
bool GrantRandomCivicBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24edf20
GrantRandomTechnologyBoostByEra::GrantRandomTechnologyBoostByEra() = default;

// Linux XP2 RVA 0x236ccd0
bool GrantRandomTechnologyBoostByEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_StartEra = GameCore::EraTypes(
        args.GetDefinitionIndex("StartEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    m_EndEra = GameCore::EraTypes(
        args.GetDefinitionIndex("EndEraType", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236cdc0
bool GrantRandomTechnologyBoostByEra::Apply(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditTechs()->GrantRandomBoostsByEra(live->technologies, m_Amount, int(m_StartEra), int(m_EndEra),
        live->gameplay, live->effects);
    return false;
}

// Linux XP2 RVA 0x236cdf0
bool GrantRandomTechnologyBoostByEra::Remove(PlayerReference) { return false; }

// Linux XP2 RVA 0x236ce00
bool GrantRandomTechnologyBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x24ed9c0
GrantRandomCivicBoostsOnNewEra::GrantRandomCivicBoostsOnNewEra() = default;

// Linux XP2 RVA 0x236cb30
bool GrantRandomCivicBoostsOnNewEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ApplyImmediately = args.GetBooleanValue("ApplyImmediately", false);
    return true;
}

// Linux XP2 RVA 0x236cbe0
bool GrantRandomCivicBoostsOnNewEra::Apply(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditCulture()->SetNumFreeCivicBoostOnNewEra(live->civics, m_Amount, m_ApplyImmediately,
        player->GetEra(), live->gameplay);
    return true;
}

// Linux XP2 RVA 0x236cc00
bool GrantRandomCivicBoostsOnNewEra::Remove(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditCulture()->SetNumFreeCivicBoostOnNewEra(live->civics, Simulation::ResearchEffects::negate(m_Amount), false,
        player->GetEra(), live->gameplay);
    return true;
}

// Linux XP2 RVA 0x24ee480
GrantRandomTechnologyBoostsOnNewEra::GrantRandomTechnologyBoostsOnNewEra() = default;

// Linux XP2 RVA 0x236ce30
bool GrantRandomTechnologyBoostsOnNewEra::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_ApplyImmediately = args.GetBooleanValue("ApplyImmediately", false);
    return true;
}

// Linux XP2 RVA 0x236cee0
bool GrantRandomTechnologyBoostsOnNewEra::Apply(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditTechs()->SetNumFreeTechBoostOnNewEra(live->technologies, m_Amount, m_ApplyImmediately,
        player->GetEra(), live->gameplay, live->effects);
    return true;
}

// Linux XP2 RVA 0x236cf00
bool GrantRandomTechnologyBoostsOnNewEra::Remove(PlayerReference player) {
    auto live = Simulation::ResearchEffects::ResolveResearch(*player);
    if (!live) return false;
    player->EditTechs()->SetNumFreeTechBoostOnNewEra(live->technologies, Simulation::ResearchEffects::negate(m_Amount), false,
        player->GetEra(), live->gameplay, live->effects);
    return true;
}

// Linux XP2 RVA 0x23499d0
const char* AdjustCivicBoost::GetTypeName() { return "EFFECT_ADJUST_CIVIC_BOOST"; }

// Linux XP2 RVA 0x23499e0
void AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2349b80
void AdjustCivicBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2349b80: ret
    */
    ::xp2::unimplemented(0x2349b80);
}

// Linux XP2 RVA 0x2349b90
bool AdjustCivicBoost::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x2349ba0
bool AdjustCivicBoost::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x247f840
void AdjustCivicBoost::Construct() {
    /* XP2 assembly
    0x247f840: push   rbx
    0x247f841: mov    rbx,rdi
    0x247f844: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x247f849: mov    rax,QWORD PTR [rip+0x1687f48]        # 3b07798 <vtable for GameEffects::Effects::AdjustCivicBoost+0xcb480>
    0x247f850: add    rax,0x10
    0x247f854: mov    QWORD PTR [rbx],rax
    0x247f857: xorps  xmm0,xmm0
    0x247f85a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x247f85e: pop    rbx
    0x247f85f: ret
    */
    ::xp2::unimplemented(0x247f840);
}

// Linux XP2 RVA 0x234c6e0
const char* AdjustFreeCivicBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_CIVIC_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c6f0
void AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c8c0
const char* AdjustFreeTechBoostWonderEra::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_WONDER_ERA"; }

// Linux XP2 RVA 0x234c8d0
void AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23545e0
const char* AdjustTechnologyBoost::GetTypeName() { return "EFFECT_ADJUST_TECHNOLOGY_BOOST"; }

// Linux XP2 RVA 0x23545f0
void AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23547a0
void AdjustTechnologyBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23547a0: ret
    */
    ::xp2::unimplemented(0x23547a0);
}

// Linux XP2 RVA 0x23547b0
bool AdjustTechnologyBoost::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x23547c0
bool AdjustTechnologyBoost::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x24acf60
void AdjustTechnologyBoost::Construct() {
    /* XP2 assembly
    0x24acf60: push   rbx
    0x24acf61: mov    rbx,rdi
    0x24acf64: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24acf69: mov    rax,QWORD PTR [rip+0x1665f80]        # 3b12ef0 <vtable for GameEffects::Effects::AdjustTechnologyBoost+0xd18e8>
    0x24acf70: add    rax,0x10
    0x24acf74: mov    QWORD PTR [rbx],rax
    0x24acf77: xorps  xmm0,xmm0
    0x24acf7a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24acf7e: pop    rbx
    0x24acf7f: ret
    */
    ::xp2::unimplemented(0x24acf60);
}

// Linux XP2 RVA 0x2369ac0
const char* GrantAllTechnologyBoostByEra::GetTypeName() { return "EFFECT_GRANT_ALL_TECHNOLOGY_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x2369ad0
void GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23adf90
const char* GrantBoostWithGreatPerson::GetTypeName() { return "EFFECT_GRANT_BOOST_WITH_GREAT_PERSON"; }

// Linux XP2 RVA 0x23adfa0
void GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236bcd0
const char* GrantPlayerRandomCivic::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_CIVIC"; }

// Linux XP2 RVA 0x236bce0
void GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236bdc0
const char* GrantPlayerRandomTechnology::GetTypeName() { return "EFFECT_GRANT_PLAYER_RANDOM_TECHNOLOGY"; }

// Linux XP2 RVA 0x236bdd0
void GrantPlayerRandomTechnology::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236bf90
const char* GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() { return "EFFECT_GRANT_PLAYER_SPECIFIC_TECH_BOOST_GREAT_PERSON"; }

// Linux XP2 RVA 0x236bfa0
void GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x236c1c0
void GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x236c1c0: ret
    */
    ::xp2::unimplemented(0x236c1c0);
}

// Linux XP2 RVA 0x236c1d0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x236c1e0
bool GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x24eb1f0
void GrantPlayerSpecificTechBoostGreatPerson::Construct() {
    /* XP2 assembly
    0x24eb1f0: push   rbx
    0x24eb1f1: mov    rbx,rdi
    0x24eb1f4: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x24eb1f9: mov    rax,QWORD PTR [rip+0x1626208]        # 3b11408 <vtable for GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson+0xc87c0>
    0x24eb200: add    rax,0x10
    0x24eb204: mov    QWORD PTR [rbx],rax
    0x24eb207: xorps  xmm0,xmm0
    0x24eb20a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24eb20e: pop    rbx
    0x24eb20f: ret
    */
    ::xp2::unimplemented(0x24eb1f0);
}

// Linux XP2 RVA 0x236c1f0
const char* GrantPlayerSpecificTechnology::GetTypeName() { return "EFFECT_GRANT_PLAYER_SPECIFIC_TECHNOLOGY"; }

// Linux XP2 RVA 0x236c200
void GrantPlayerSpecificTechnology::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236c920
const char* GrantRandomCivicBoostByEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x236c930
void GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("StartEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.Argument("EndEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
}

// Linux XP2 RVA 0x236cb10
const char* GrantRandomCivicBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_CIVIC_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236cb20
void GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236cc20
const char* GrantRandomTechnologyBoostByEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_BY_ERA"; }

// Linux XP2 RVA 0x236cc30
void GrantRandomTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("StartEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
    info.Argument("EndEraType")
        .ArgumentType("database")
        .DatabaseKind("KIND_ERA")
        .IsRequired();
}

// Linux XP2 RVA 0x236ce10
const char* GrantRandomTechnologyBoostsOnNewEra::GetTypeName() { return "EFFECT_GRANT_RANDOM_TECHNOLOGY_BOOST_ON_NEW_ERA"; }

// Linux XP2 RVA 0x236ce20
void GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects

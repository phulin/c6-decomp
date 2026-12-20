#include "GameCore/City/Instance.hpp"
#include "PlayerArchiveFixture.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "DiplomacyEffectFixture.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/DiplomaticRelations.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameEffects/Effects/World.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/City/Culture.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace Simulation;
using namespace Simulation::Diplomacy;

void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

struct Fixture : Test::ConstructionFixture, SkipTurn::Effects {
    GameCore::Player::Diplomacy players[5];
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{5};
    Contact::Manager contacts{game, relations, sessions, 4};
    GameCore::Player::Treasury money{0};
    TreasuryInputs gold;
    GameCore::Player::Resources stock{Economic{100}, {}};
    GameCore::Player::Congress congress[5];
    GameCore::Player::Stats observations{money, congress[0]};
    Deals::Treaties terms{relations};
    Deals::Context context;
    WarContext wars{context};
    ProposalEffects proposals{wars};
    DiplomacyState state{contacts, proposals};
    GameCore::Player::Diplomacy& owner = players[0];

    Fixture() {
        game.lists.majors = {2, 0, 1};
        game.lists.alive = {2, 0, 1, 3, 4};
        terms.alive = game.lists.alive;
        processor.turn = context.turn = 12;
        context.treaties = &terms;
        for (Int i : game.lists.alive) {
            game.players[i].id = i;
            game.players[i].game = &game;
            game.players[i].ever_alive = true;
            config.slots[i].level = i < 3 ? Initialization::major :
                i == 3 ? Contact::minor : Initialization::barbarian;
            if (!i) config.slots[i].SetAsHuman();
            else config.slots[i].SetAsAI();
            processor.players[i].valid = processor.players[i].alive = true;
            players[i].player = i;
            relations.players[i] = &players[i];
            context.players.emplace(i, Deals::Player{money, gold, stock});
            context.players.at(i).major = i < 3;
            proposals.congress[i] = &congress[i];
            state.cities[i] = &cities.players[i];
            state.stats[i] = &observations;
        }
        state.unit_count = 4;
        state.city_world = &cities;
        state.Bind();
        PlayerDiploInitParameters init;
        init.serialization = true;
        for (Int i : game.lists.alive) players[i].Initialize(i, state, init);
    }

    ~Fixture() override { for (auto& p : players) p.Uninitialize(); }
    std::optional<bool> CanStartOperation(Int, Int, Int) override { return {}; }
    void Send(Int, Simulation::Movement::Id, SkipTurn::Event) override {}
    void ProcessPending() override {}
    void UpdateEndTurnBlockingState(Int) override {}
};

void city_scores() {
    Fixture f;
    f.sessions.players[0].ai = true;
    f.sessions.players[1].alive = true;
    f.relations.SetHasMet(0, 1, 1);
    for (int i : {0, 1}) f.game.player_to_id[i] = f.game.player_to_index[i] = i;
    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    DiplomacyEffectContext context{f.relations};
    Modifiers::EffectBindings bindings;
    bindings.diplomacy = &context;
    GameEffects::Instance effects(objects.pool, std::move(bindings));
    auto owner = objects.MakeObject(&f.game.players[0]);
    auto subject = objects.MakeObject(&f.game.players[1]);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    definition->id = "AGENDA_SPIRIT_OF_TUCAPEL";
    GameEffects::EffectParameters parameters{effects, std::make_shared<Modifiers::DefinitionRef>(definition), owner};
    const auto other = GameCore::PlayerTypes(1);
    GameEffects::Effects::DiplomacyCulturalId culture;
    check(culture.Initialize(parameters) && !culture.SupportsRemove(), "city defaults");
    GameEffects::IModifierEffect& score = culture;
    score.BeforeUpdate(10);
    auto& board = f.owner.EditBlackboard();
    f.state.stats[0] = nullptr;
    f.observations.history.annexed = 6;
    f.observations.history.revolted = 2;
    check(!score.Apply({}, 10) && score.Apply(subject, 10) && culture.GetCurrentValue(other) == 9,
          "subject annexations less revolts capped at three");
    f.observations.history.revolted = 7;
    check(score.Apply(subject, 10) && !board.trackers[1][10].IsActive(), "zero net gain deactivates");
    auto& args = definition->arguments;
    args.emplace_back("CityGainLowerBound", "-2");
    args.emplace_back("ScorePerCity", "2.38671875");
    check(culture.Initialize(parameters) && score.Apply(subject, 10) &&
          culture.GetCurrentValue(other) == -2 && score.Remove(subject, 10) && !board.trackers[1][10].IsActive(),
          "signed net loss and explicit removal");

    GameEffects::Effects::DiplomacyTension tension;
    f.relations.ChangeTensionScore(1, 0, 4, 15);
    args.emplace_back("ReductionTurns", "2");
    check(tension.Initialize(parameters) && !tension.SupportsRemove(), "tension");
    GameEffects::IModifierEffect& pulse = tension;
    pulse.BeforeUpdate(11);
    check(pulse.Apply(subject, 11) && tension.GetCurrentValue(other) == 4 && !board.trackers[1][11].IsActive() &&
          pulse.Remove(subject, 11), "tension applies symmetric score then immediately deactivates");

    GameEffects::Effects::DiplomacyConvertCity conversion;
    GameCore::Trade::Manager trade(f.map);
    f.relations.trade = &trade;
    const Trade::CityID a{0, 1}, b{1, 2};
    trade.cities.push_back({a});
    trade.cities.push_back({b});
    args.clear();
    check(conversion.Initialize(parameters) && !conversion.SupportsRemove(), "conversion");
    GameEffects::IModifierEffect& penalty = conversion;
    penalty.BeforeUpdate(12);
    check(penalty.Apply(subject, 12) && !conversion.GetCurrentValue(other), "no route has zero penalty");
    GameCore::Trade::Route route;
    route.Initialize(1, 1, {1, 1}, b, a, 1);
    trade.graph.AddPath(b, a, {0, 1});
    trade.graph.AddRoute(b, a, route);
    check(penalty.Apply(subject, 12) && conversion.GetCurrentValue(other) == 2 &&
          penalty.Remove(subject, 12) && board.trackers[1][12].IsActive(), "inbound route and inert removal");
    args.emplace_back("ConversionPenalty", "-1.00390625");
    route.Initialize(2, 1, {0, 2}, a, b, 1);
    trade.graph.AddPath(a, b, {1, 0});
    trade.graph.AddRoute(a, b, route);
    check(conversion.Initialize(parameters) && penalty.Apply(subject, 12) &&
          conversion.GetCurrentValue(other) == -2 && !f.gameplay.calls, "signed penalty once across both directions");
}

void lifecycle() {
    Fixture f;
    auto& p = f.owner;
    auto& signals = f.game.GetSignals();
    PlayerDiploInitParameters init;
    check(!init.scratch && !init.serialization && !f.gameplay.calls, "defaults and load path");
    p.Uninitialize();
    check(p.SubscriptionCount() == 0 && !p.state && p.m_pPlayer.IsNULL() && p.blackboard.trackers.empty() && p.archive_id == UINT32_MAX,
          "uninitialization");
    p.messages.push_back({});
    signals.player_connected.Emit(0);
    check(p.messages.size() == 1, "listener removed");
    int reports = 0;
    f.state.report = [&](Id type, Int player, Int value) {
        check(type == 0x52e2805c && value == 1 && player == 0 && p.messages.empty(), "initial border report");
        ++reports;
    };
    p.Initialize(0, f.state, init);
    GameCore::Random reference;
    for (int i = 0; i < 64; ++i) reference.Get(100);
    for (int i = 0; i < 64; ++i)
        check(p.blackboard.GetFirstImpression(i) == reference.Get(100), "second pass retained");
    check(f.gameplay.calls == 128 && f.gameplay.seed == reference.seed && reports == 1 &&
          p.archive_id == GameCore::Player::ComponentID{GameCore::PlayerTypes(0), 0, GameCore::Player::ComponentID::PLAYER_DIPLOMACY}.GetBits(), "startup RNG and archive ID");
    check(p.m_pPlayer.get() == &f.game.players[0] && &GetPlayer(p) == &f.game.players[0] && &EditPlayer(p) == &f.game.players[0] &&
          f.game.players[0].EditDiplomacy() == &p, "parent and live lookup");
    p.SetWarmongerScalingMultiplier(91);
    check(p.warmonger_scaling_q8 == 91, "raw signed scale");
    p.denounced_turn[1] = 15;
    p.gossip[1][55] = 3;
    p.delegation[2] = p.blocked_entry[1] = true;
    p.AddDiplomaticCombatModifier(2, 3, 4, false);
    f.wars.rules[0].index = 0;
    p.SetAllianceTourismMultiplier(21);
    p.EditAllocatedWeariness().push_back({7, 5});
    f.state.discussion_count = 3;
    p.EditCongressDiscussions()[63].values = {true, true};
    p.Reset(init);
    check(!p.AllianceTourismMultiplier() && p.AllocatedWeariness().empty() && p.CongressDiscussions()[0].values == std::deque<bool>(3) &&
          p.CongressDiscussions()[63].values == std::deque<bool>(3), "reset clears bound effects and all discussion rows");
    check(f.gameplay.calls == 192 && p.warmonger_scaling_q8 == 256 && p.gossip.empty() &&
          !p.delegation[2] && !p.blocked_entry[1] && p.blocked_entry.size() == 4 && p.CombatModifiers().empty() &&
          p.denounced_turn[1] == -1 && p.Bans().size() == 1 && reports == 1, "reset state");
    p.messages.push_back({});
    p.OnPlayerConnected(1);
    check(!p.messages.empty(), "unrelated connection");
    p.OnPlayerConnected(0);
    check(p.messages.empty(), "human reconnection");
    f.players[1].messages.push_back({});
    signals.player_connected.Emit(1);
    check(f.players[1].messages.size() == 1, "AI retains retry queue");
    f.state.report = {};
    init.scratch = true;
    f.game.scratch_player.scratch = true;
    f.state.scratch.EditConvertedCities()[1] = true;
    f.state.scratch.EditCitiesRazed()[1] = 2;
    f.state.scratch.SetNoOccupationPenalties(true);
    f.state.scratch.Initialize(64, f.state, init);
    check(f.state.scratch.Bans() == eastl::vector<Int>(1) && !f.state.scratch.ConvertedCities()[1] &&
          !f.state.scratch_occupation.GetNumCitiesRazed(1) && !f.state.scratch_occupation.IsNoOccupationPenalties(),
          "scratch has independent action and occupation state");
    check(f.state.scratch.SubscriptionCount() == 0 && f.gameplay.calls == 192 &&
          &GetPlayer(f.state.scratch) == &f.game.scratch_player, "scratch skips registration and draws");
    f.state.scratch.Uninitialize();
    p.Uninitialize();
    Initialization::PlayerParameters params;
    params.id = 0;
    params.serialization = true;
    check(f.game.InitializePlayerInstance(params) && p.state == &f.state && p.SubscriptionCount() != 0 &&
          f.gameplay.calls == 192, "initializer binds the component and forwards the load flag");
    f.game.UninitializePlayerInstance(0);
    check(p.SubscriptionCount() == 0 && !p.state, "player teardown unsubscribes diplomacy");
}

void conflict_events() {
    Fixture f;
    auto& p = f.owner;
    auto& signals = f.game.GetSignals();
    PlayerDiploInitParameters init;
    init.serialization = true;
    p.Initialize(0, f.state, init);
    f.game.player_to_index[1] = 1;
    check(p.SubscriptionCount() == 16, "reinitialization replaces all diplomacy subscriptions");
    p.OnNukeUsed(1, {2, 3}, 9);
    check(!p.NukesUsedAgainstMe(1), "peace ignores event");
    f.terms.SetAtWar(f.context, 0, 1, Int(War::surprise));
    p.OnNukeUsed(1, {2, 3}, 9);
    signals.nuke_used.Emit(1, {7, 8}, 0);
    check(p.NukesUsedAgainstMe(1) == 2 && !f.players[2].NukesUsedAgainstMe(1),
          "all opposing players count the event regardless of location");
    f.game.player_to_index[1] = -1;
    signals.nuke_used.Emit(1, {}, 0);
    f.game.player_to_index[1] = 1;
    f.processor.players[1].alive = false;
    signals.nuke_used.Emit(1, {}, 0);
    check(p.NukesUsedAgainstMe(1) == 2, "eliminated actor");
    f.processor.players[1].alive = true;
    p.nukes_used_against[1] = INT32_MAX;
    signals.nuke_used.Emit(1, {}, 0);
    check(p.NukesUsedAgainstMe(1) == INT32_MIN, "signed counter rollover");
    p.Reset(init);
    check(!p.NukesUsedAgainstMe(1) && !f.gameplay.calls, "reset clears counters without loading draws");
    p.Uninitialize();
    signals.nuke_used.Emit(1, {}, 0);
    check(!p.NukesUsedAgainstMe(1), "listener removed on teardown");
}

void player_reset() {
    Fixture f;
    auto& game = f.game;
    auto& player = game.players[0];
    f.gameplay.Initialize(91);
    f.map_rng.Initialize(13);
    GameCore::Random reference;
    reference.Initialize(91);
    auto& diplomacy = f.owner;
    diplomacy.delegation[1] = true;
    const auto subscriptions = diplomacy.SubscriptionCount();
    const auto archive = diplomacy.archive_id;
    check(player.Reset() && !diplomacy.delegation[1] && !player.IsParticipant() &&
          diplomacy.archive_id == archive && diplomacy.SubscriptionCount() == subscriptions &&
          f.gameplay.calls == 64, "one diplomacy reset after loading a player");
    for (int i = 0; i < 64; ++i)
        check(diplomacy.blackboard.GetFirstImpression(i) == reference.Get(100), "first impression order");
    check(f.gameplay.seed == reference.seed, "diplomacy reset final state");

    auto& scratch = game.scratch_player;
    Initialization::PlayerParameters params;
    params.id = Initialization::Initializer::scratch_id;
    params.scratch = true;
    params.serialization = true;
    check(game.InitializePlayerInstance(params) && scratch.IsScratch() && f.gameplay.calls == 64,
          "scratch initialization bypasses impressions");
    check(scratch.Reset() && !scratch.IsScratch() && scratch.IsInitialized() &&
          f.state.scratch.SubscriptionCount() == 0 && f.gameplay.calls == 128,
          "scratch cleared before diplomacy arguments are read");
    for (int i = 0; i < 64; ++i)
        check(f.state.scratch.blackboard.GetFirstImpression(i) == reference.Get(100), "scratch impression order");
    game.UninitializePlayerInstance(params.id);
    check(!f.state.scratch.state && f.gameplay.calls == 128 && f.gameplay.seed == reference.seed &&
          !f.map_rng.calls && f.map_rng.seed == 13, "teardown uses slot ID and does not draw");
}

void contacts() {
    Fixture f;
    auto& p = f.owner;
    p.IncrementGossipReports(1, 42);
    check(!p.GetNumGossipReports(1, 42) && p.gossip.empty(), "no implicit first contact");
    p.SetHasMet(1, f.contacts);
    p.SetHasMet(3, f.contacts);
    p.SetHasMet(4, f.contacts);
    p.IncrementGossipReports(1, 42);
    p.IncrementGossipReports(1, 42);
    p.IncrementGossipReports(3, 42);
    check(p.GetNumGossipReports(1, 42) == 2 && !p.GetNumGossipReports(1, 41) &&
          p.gossip.size() == 1 && p.GetNumMajorsMet(f.contacts) == 1 && p.GetNumPlayersMet(f.contacts) == 2,
          "gossip and met rosters");
    p.gossip[1][42] = UINT32_MAX;
    p.IncrementGossipReports(1, 42);
    check(!p.GetNumGossipReports(1, 42), "unsigned wrap");
    f.game.players[0].era = 5;
    f.game.GetSignals().players_met.Emit(0, 1);
    check(p.GetMetEra(1, f.relations) == 5 && p.GetMetEra(0, f.relations) == -1 &&
          p.GetMetEra(-1, f.relations) == -1, "era snapshot");

    f.contacts.sources = {{.index = 0, .delegate = true}, {.index = 1, .tech = true}};
    p.delegation[1] = true;
    p.TechResearched(2, 7);
    check(!p.GetVisibilityOn(1), "foreign technology ignored");
    p.TechResearched(0, 7);
    check(p.GetVisibilityOn(1) == 1, "recheck all other majors");
    Test::PlayerAmountFixture live;
    live.upkeep.diplomacy = &p;
    Test::DiplomacyRow(GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions(),
                       &GameCore::Definition::DiplomaticVisibilitySource::SetVisibilitySourceType, "SOURCE_TECH", 1);
    auto visibility = Test::DiplomacyProduct<GameEffects::Effects::AddDiploVisibility>(live,
        {{"Amount", "2.00390625"}, {"Source", "SOURCE_TECH"}});
    check(visibility->Apply(live.recipient, 0) && !visibility->Remove(live.recipient, 0) &&
          !visibility->SupportsRemove() && p.GetVisibilityOn(1) == 3 && p.GetVisibilityOn(2) == 2,
          "dynamic visibility recalculated");
    check(NameToDiplomaticSourceType(0x20e42219) == 0 && NameToDiplomaticSourceType(0x29aa130b) == 6 &&
          NameToDiplomaticSourceType(0) == -1, "source type conversion");
    f.wars.rules[17] = {.index = 1, .obsolete_civic = 3, .no_delegation = true};
    f.wars.rules[19] = {.index = 0, .obsolete_civic = 3};
    std::vector<Int> revoked;
    f.wars.delegation = [&](Int, Int other, bool value) {
        check(!value, "revocation"); revoked.push_back(other);
    };
    p.CivicCulturevated(0, 4);
    p.CivicCulturevated(1, 3);
    check(revoked.empty(), "obsolete civic gates");
    f.game.GetSignals().civic_culturevated.Emit(0, 3);
    check(revoked == std::vector<Int>{2, 1} && !p.delegation[1] && p.GetVisibilityOn(1) == 2, "civic and order");

    p.promises[1][42] = {};
    p.last_promises[1][42] = {};
    p.AddIncursionData(1, 42, 1);
    f.terms.SetAtWar(f.context, 0, 1, Int(War::surprise));
    p.OnPlayerDestroyed(0);
    check(f.relations.IsAtWar(0, 1), "own destruction ignored");
    f.context.players.at(1).alive = false;
    p.OnPlayerDestroyed(1);
    check(!f.relations.IsAtWar(0, 1) && p.promises.at(1).empty() && p.incursions.at(1).empty() && p.last_promises.at(1).empty(),
          "destroyed player cleanup");
}

void diplomatic_quarter() {
    Fixture f;
    Test::PlayerAmountFixture live;
    auto& p = f.owner;
    live.upkeep.diplomacy = &p;
    Test::DiplomacyRow(GameCore::Definitions::GetYieldDefinitions(), &GameCore::Definition::Yield::SetYieldType,
                       "YIELD_SCIENCE", 3);
    using Delegation = GameEffects::Effects::PlayerAdjustYieldFromDelegations;
    using Embassy = GameEffects::Effects::PlayerAdjustYieldFromEmbassies;
    auto delegation = Test::DiplomacyProduct<Delegation>(live, {{"YieldType", "YIELD_SCIENCE"}, {"Amount", "2.75"}});
    auto embassy = Test::DiplomacyProduct<Embassy>(live, {{"YieldType", "YIELD_SCIENCE"}, {"Amount", "-1.25"}});
    auto subject = live.recipient;
    f.players[1].delegation[0] = f.players[2].delegation[0] = f.players[1].embassy[0] = true;
    p.ChangeYieldPerDelegation(7, 3);
    check(std::string_view(Delegation::GetTypeName()) == "EFFECT_PLAYER_ADJUST_YIELD_FROM_DELEGATIONS" &&
          delegation->Apply(subject, 0) && p.CalculateYieldPerDelegation(3) == 4 &&
          delegation->Remove(subject, 0) && p.GetYieldPerDelegation(3) == -2 &&
          !p.CalculateYieldPerDelegation(3), "delegation effect replaces previous rate");
    check(std::string_view(Embassy::GetTypeName()) == "EFFECT_PLAYER_ADJUST_YIELD_FROM_EMBASSIES" &&
          embassy->Apply(subject, 0) && p.GetYieldPerEmbassy(3) == -2 &&
          embassy->Remove(subject, 0) && p.CalculateYieldPerEmbassy(3) == 2 && p.GetYieldPerDelegation(3) == -2,
          "embassy removal writes negated signed amount");
    live.definition->arguments = {{"YieldType", "yield_science"}, {"Amount", "99"}};
    check(embassy->Initialize(live.params) && embassy->Apply(subject, 0) && embassy->Remove(subject, 0) &&
          delegation->Initialize(live.params) && delegation->Apply(subject, 0) && delegation->Remove(subject, 0) &&
          p.GetYieldPerEmbassy(3) == 2 && p.GetYieldPerDelegation(3) == -2, "unknown yield ignored");
    live.definition->arguments = {{"YieldType", "YIELD_SCIENCE"}};
    for (auto& product : {delegation, embassy}) {
        check(product->Initialize(live.params) && !product->Apply({}, 2) && product->Apply(subject, 2) &&
              product->Remove(subject, 2), "yield effect dispatch");
    }
    check(!p.GetYieldPerDelegation(3) && !p.GetYieldPerEmbassy(3) && !f.gameplay.calls,
          "missing amount clears both rates without RNG");
}

void yields_and_effects() {
    Fixture f;
    auto& p = f.owner;
    p.ChangeYieldPerDelegation(8, 3);
    p.ChangeYieldPerDelegation(5, 3);
    p.ChangeYieldPerEmbassy(6, 3);
    p.ChangeYieldPerEmbassy(-2, 4);
    p.ChangeYieldPerEmbassy(7, -1);
    p.ChangeYieldPerDelegation(7, -1);
    f.players[1].delegation[0] = f.players[2].delegation[0] = f.players[3].delegation[0] = true;
    f.players[1].embassy[0] = p.embassy[2] = true;
    check(p.GetYieldPerDelegation(3) == 5 && p.GetYieldPerEmbassy(3) == 6 &&
          p.CalculateYieldPerDelegation(3) == 10 && p.CalculateYieldPerEmbassy(3) == 6 &&
          p.CalculateYieldPerEmbassy(4) == 0 && !p.GetYieldPerEmbassy(-1) && !p.GetYieldPerDelegation(-1),
          "incoming major delegations, replacement and nonpositive rates");
    p.AddDiplomaticYieldModifier(2, 2, 0, -9, false);
    p.AddDiplomaticYieldModifier(2, 2, 0, 4, false);
    p.AddDiplomaticYieldModifier(2, 2, 0, 3, false);
    p.AddDiplomaticYieldModifier(2, 2, 0, -1, true);
    p.AddDiplomaticYieldModifier(2, 2, 3, 99, true);
    p.AddDiplomaticMovementModifier(2, 2, 1);
    p.AddDiplomaticCombatModifier(2, 2, -1, false);
    check(!p.GetCurrentDiplomaticYieldModifier(0, 1), "zero stamp is inactive");
    p.source_turn[2] = p.source_turn[7] = 10;
    check(p.GetCurrentDiplomaticYieldModifier(0, 12) == 3 && !p.GetCurrentDiplomaticYieldModifier(0, 13),
          "inclusive expiry and greatest nonstacking value");
    p.RemoveDiplomaticYieldModifier(2, 2, 0, 4, false);
    check(p.GetCurrentDiplomaticYieldModifier(0, 12) == 2, "next best row");
    Test::PlayerAmountFixture live;
    live.upkeep.diplomacy = &p;
    Test::DiplomacyRow(GameCore::Definitions::GetYieldDefinitions(), &GameCore::Definition::Yield::SetYieldType,
                       "YIELD_FOOD", 0);
    auto yields = Test::DiplomacyProduct<GameEffects::Effects::AddDiploYieldModifier>(live, {
        {"DiplomaticYieldSource", "CITY_CAPTURED"}, {"YieldType", "YIELD_FOOD"}, {"TurnsActive", "2.00390625"},
        {"Amount", "7"}, {"StackWithOtherDiploYieldModifiers", "1"}});
    check(yields->SupportsRemove() &&
          yields->Apply(live.recipient, 0) && yields->Apply(live.recipient, 0) && p.GetCurrentDiplomaticYieldModifier(0, 12) == 16 &&
          yields->Remove(live.recipient, 0) && p.GetCurrentDiplomaticYieldModifier(0, 12) == 2, "remove every identical row");
    auto moves = Test::DiplomacyProduct<GameEffects::Effects::AddDiploMovementModifier>(live, {
        {"DiplomaticYieldSource", "WAR_DECLARATION_INITIATED"}, {"TurnsActive", "2"}, {"Amount", "1.00390625"}});
    check(moves->Apply(live.recipient, 0) &&
          !moves->Remove(live.recipient, 0) && !moves->SupportsRemove(), "movement remains attached");
    p.AddDiplomaticMovementModifier(7, 2, 90);
    check(p.GetCurrentDiplomaticMovementModifier(12) == 2 && !p.GetCurrentDiplomaticMovementModifier(13),
          "movement skips captured source");
    Simulation::Movement::Unit unit;
    unit.base_moves = 2;
    unit.modifiers.diplomacy = &p;
    check(unit.GetMaxMoves() == 4, "live movement bonus");
    auto combat = Test::DiplomacyProduct<GameEffects::Effects::AddDiploCombatModifier>(live, {
        {"DiplomaticYieldSource", "WAR_DECLARATION_INITIATED"}, {"TurnsActive", "2"},
        {"Amount", "-1.00390625"}, {"ReligiousOnly", "1"}});
    check(combat->Apply(live.recipient, 0) &&
          !combat->SupportsRemove() && !combat->Remove(live.recipient, 0), "religious modifier");
    p.AddDiplomaticCombatModifier(7, 2, 90, true);
    check(p.GetCurrentDiplomaticCombatModifier(true, 12) == -2 &&
          p.GetCurrentDiplomaticCombatModifier(false, 12) == -1, "religious split and signed rounding");
    Simulation::Combat::MeleeUnit soldier;
    Simulation::Combat::MeleeContext melee;
    f.state.BindCombat(melee);
    check(!f.state.GetDiplomaticCombatBonus(nullptr, Simulation::Combat::CombatType::melee) &&
          f.state.GetDiplomaticCombatBonus(&soldier, Simulation::Combat::CombatType::religious) == -512 &&
          melee.bonus(Simulation::Combat::Bonus::diplomatic, soldier, soldier, Simulation::Combat::CombatType::melee, true) == -256,
          "combat Q8 binding");
    CityYields income{f.city.city, f.city.citizens, f.city.queue, f.yields, f.city.plot_state};
    income.diplomacy = &p;
    check(income.CalculateYield(0).modifier.Value() == 2 * 256, "live yield modifier");
    live.definition->arguments = {{"DiplomaticYieldSource", "PROTECTORATE_WAR_INITIATED"}, {"YieldType", "YIELD_FOOD"}};
    check(yields->Initialize(live.params), "protectorate source");
    live.definition->arguments.front().value = "unknown";
    check(yields->Initialize(live.params) && yields->Apply(live.recipient, 0) &&
          int(p.YieldModifiers().back().m_eSource) == 8, "unknown source retains prior value");
    live.definition->arguments.clear();
    check(moves->Initialize(live.params) && moves->Apply(live.recipient, 0) &&
          int(p.MovementModifiers().back().m_eSource) == 1, "default liberation");

    // TRAIT_TERRITORIAL_WAR_COMBAT in the pinned XP2 gameplay catalog.
    Modifiers::ModifierRegistry registry;
    const auto type = GameCore::Utilities::MakeHash("EFFECT_ADD_DIPLOMATIC_COMBAT_MODIFIER");
    registry.rows.push_back({0, type, 1});
    Modifiers::RegisterEffects(registry, live.effects);
    check(registry.effects.size() == 1 && registry.effects.front()->type == type, "registered combat modifier");
    live.definition->arguments = {{"DiplomaticYieldSource", "TERRITORIAL_EXPANSION_WAR_INITIATED"},
                                  {"TurnsActive", "10"}, {"Amount", "5"}, {"ReligiousOnly", "0"}};
    auto territorial = registry.effects.front()->create(live.definition, live.owner);
    live.definition->arguments.clear();
    auto subject = std::dynamic_pointer_cast<GameEffects::Objects::ModifierObject>(live.recipient);
    p.source_turn[6] = 12;
    check(territorial && !territorial->apply(live.owner, 0) && territorial->apply(subject, 0) &&
          !territorial->remove(subject, 0) && p.GetCurrentDiplomaticCombatModifier(false, 22) == 5 &&
          !p.GetCurrentDiplomaticCombatModifier(true, 22) && !p.GetCurrentDiplomaticCombatModifier(false, 23),
          "territorial war bonus applies through the last turn only");
}

void city_events() {
    Fixture f;
    auto& city = f.city;
    auto& observer = f.players[1];
    auto& owner = f.owner;
    auto& second = f.cities.players[1].cities.try_emplace(9, WorkerCityID{1,9},
        f.grants.State(1).religion).first->second;
    city.city.population = 2;
    city.founded = 12;
    city.name = "Delta";
    city.identity.original_owner = 1;
    second.city.population = 6;
    second.identity.location = {7, 6};
    f.state.incursion_distance = 2;
    f.state.primary_regions[1] = {-1, 5};
    f.state.region = [](const auto&) { return 5; };
    city.original_capital = true;
    observer.OnCityBuilt(city, false);
    check(observer.incursions.empty(), "original capital excluded");
    city.original_capital = false;
    observer.OnCityBuilt(city, true);
    check(observer.GetIncursionsSince(0, 0xfadf5055, 0) == 1, "one settlement incursion within range");
    f.state.city_percent = 50;
    f.state.final_city = 200;
    f.state.raze_percent = 150;
    f.state.city_state_conquest = 30;
    f.wars.rules[0x1b4d9d8f] = {.capture_percent = 82, .raze_percent = 120};
    f.wars.rules[0x1379da9e] = {.capture_percent = 52, .raze_percent = 60};
    check(owner.AdjustCityWarmongerBySize(41, city) == 21 &&
          owner.AdjustCityWarmongerBySize(41, second) == 41, "truncate reduction before subtraction");
    check(owner.ComputeCityWarmongerPoints(city, 1, War::peace, false) == 21 &&
          owner.ComputeCityWarmongerPoints(city, 1, War::reconquest, false) == 13 &&
          owner.ComputeCityWarmongerPoints(city, 3, War::peace, true) == 45, "capture rules and minor rate");
    f.wars.players[4].free_cities = true;
    check(!owner.ComputeCityWarmongerPoints(city, 4, War::formal, false), "free city exemption");
    Congress::EmergencyStore emergencies;
    emergencies.entries.emplace_back(1, -1, 10, 16).members = {0};
    f.state.emergencies = &emergencies;
    city.identity.original_owner = 0;
    check(!owner.ComputeCityWarmongerPoints(city, 1, War::emergency, false) &&
          owner.ComputeCityWarmongerPoints(city, 1, War::emergency, true) == 15, "emergency recapture");
    city.identity.original_owner = 1;
    observer.OnCityOccupied(1, city);
    check(observer.source_turn[7] == 12 && f.relations.grievance_log.empty(), "stamp before contact gate");
    f.relations.SetHasMet(0, 1, 1);
    SetLastWarmongerPenalty(city, 1, 71);
    check(GetLastWarmongerPenalty(city, 1) == 71 && !GetLastWarmongerPenalty(city, 2), "city penalties per observer");
    observer.OnCityOccupied(1, city);
    check(city.last_warmonger_penalty[1] == 21 && f.relations.GetGrievanceScore(1, 0) == 21 &&
          f.relations.grievance_log.back().detail == "Delta", "occupation writes and reports");
    observer.OnCityCeded(3, city);
    check(f.relations.GetGrievanceScore(1, 0) == 42, "cession uses city owner");
    f.state.refund_percent = -50;
    observer.OnCityReturned(0, city);
    check(f.relations.GetGrievanceScore(1, 0) == 32, "return uses former owner and negated refund");
    observer.OnLastCityOccupied(1, city);
    check(city.last_warmonger_penalty[1] == 42 && f.relations.GetGrievanceScore(1, 0) == 74,
          "last major city multiplier");
    observer.OnCityRazed(1, city);
    check(f.relations.GetGrievanceScore(1, 0) == 104, "raze rate");
    f.players[2].OnCityRazed(1, city);
    owner.OnCityRazed(1, city);
    check(owner.source_turn[7] == 12 && !f.players[2].source_turn[7], "raze stamps only owner");
    observer.OnCityRazed(3, city);
    check(f.relations.GetGrievanceScore(1, 0) == 149, "city-state raze without previous contact");
    f.state.liberate_major = 6;
    f.state.revive = 15;
    f.state.liberation_points = 11;
    owner.OnCityLiberated(0, second);
    check(f.congress[0].favor == 21 && f.observations.GetHasRevivedPlayer(1), "liberation and revival");
    f.game.GetSignals().city_liberated.Emit(0, &second);
    check(f.congress[0].favor == 27 && observer.GetIncursionsSince(0, 0x626c7a34, 0) == 1 &&
          f.relations.GetGrievanceScore(1, 0) == 138, "single revival and liberation forgiveness");
}

void declarations() {
    Fixture f;
    f.relations.SetHasMet(0, 1, 1);
    f.relations.SetHasMet(0, 2, 1);
    f.relations.SetHasDeclaredFriendship(1, 2, true, 1);
    f.wars.rules[0x1b4d9d8f].warmonger_percent = 47;
    f.state.friend_share = 50;
    f.state.defensive = 100;
    auto& p = f.owner;
    p.OnWarDeclared(0, 1, War::surprise, false);
    check(p.GetNumWarsDeclared() == 1 && p.GetNumSurpriseWarsDeclared() == 1 && p.GetTurnLastWarInitiated() == 12 &&
          p.GetTurnLastSurpriseWarInitiated() == 12, "declarer timestamps");
    auto& target = f.players[1];
    target.OnWarDeclared(0, 1, War::surprise, true);
    check(target.GetTurnLastWarReceived() == 12 && f.relations.GetGrievanceScore(1, 0) == 47, "target grievance");
    int warnings = 0;
    f.state.grievance_notice = [&](Int observer, Int actor, Int victim, Int amount) {
        check(observer == 2 && actor == 0 && victim == 1 && amount == 23, "grievance message");
        ++warnings;
    };
    f.players[2].OnWarDeclared(0, 1, War::surprise, false);
    check(warnings == 1 && f.relations.GetGrievanceScore(2, 0) == 23, "third party shares");
    for (auto type : {War::territorial, War::liberation, War::protectorate})
        f.game.GetSignals().diplomacy_war(f.game.players[0], 0, 1, type, false);
    check(p.wars_declared == 4 && p.source_turn[5] && p.source_turn[6] && p.source_turn[8], "typed war stamps");
    f.state.grievance_notice = {};
    f.state.envoy_grievances = 9;
    f.state.tokens = [](Int, Int) { return 1; };
    f.players[2].OnWarDeclared(0, 3, War::formal, false);
    check(f.observations.GetMetCityStateWarCounts(0) == -1 && f.relations.GetGrievanceScore(2, 0) == 32,
          "minor war with envoys");
}

void expulsion() {
    Fixture f;
    auto& player = f.owner;
    auto& host = f.players[1];
    Test::PlayerAmountFixture live;
    live.upkeep.diplomacy = &host;
    Simulation::Test::CheckBoolean<GameEffects::Effects::AdjustPlayerEnforceBorders>(
        live, live.recipient, "Enable", true, [&] { return host.enforce_borders; });
    auto borders = Simulation::Test::CreateAmount<GameEffects::Effects::AdjustPlayerEnforceBorders>(live, "false", "Enable");
    check(borders->Remove(live.recipient, 0) && host.enforce_borders &&
          borders->Apply(live.recipient, 0) && !host.enforce_borders, "remove writes the inverse, apply writes the setting");
    Simulation::Movement::Player owner;
    Simulation::Movement::Plot tile;
    tile.owner = 1;
    Simulation::Movement::UnitDefinition def;
    auto& unit = owner.units[4];
    unit.type = 2;
    unit.owner = 0;
    unit.formation = 3;
    owner.formations[3].members = {4};
    const TerritoryFilter filter{1, 1}, block{1, 7};
    check(filter(&tile, &unit, &def) && !block(&tile, &unit, &def) && block(&tile, &unit, nullptr),
          "reason seven leaves defined units to normal placement");
    def.trader = true;
    check(!filter(&tile, &unit, &def), "trade exemption");
    def.trader = false;
    unit.enter_foreign = true;
    check(!filter(&tile, &unit, &def), "foreign entry exemption");
    unit.enter_foreign = false;
    auto& roster = f.state.units[0];
    roster.units = &owner;
    roster.order = {4, 7};
    owner.units[7] = unit;
    owner.units[7].formation = 6;
    owner.formations[6].members = {7};
    GameCore::Rules::Players::Shared::Instance placement{f.map, owner.formations[3], owner.units, 0, 0};
    placement.players[1] = {};
    f.state.BindPlacement(placement);
    SkipTurn::Context context{};
    SkipTurn::Operations operations;
    operations.queue.emplace_back(SkipTurn::Operation{context.skip_id});
    GameCore::Unit::Operations::Manager first{unit, operations, nullptr, context, f};
    GameCore::Unit::Operations::Manager second{owner.units[7], operations, nullptr, context, f};
    roster.operations = [&](Id id) -> GameCore::Unit::Operations::Manager& { return id == 4 ? first : second; };
    roster.location = [](Id) { return PlotCoord{4, 4}; };
    roster.plot = [&](PlotCoord) { return &tile; };
    bool territory = true;
    int moved = 0;
    roster.validator = [&](Id id) {
        return [&, id](const auto& u, auto pos, Id options, PlotCoord* result, Int range,
                        Simulation::Movement::PlacementFilter reject) {
            check(options == 16 && range == INT32_MAX && pos == PlotCoord{4, 4} &&
                  bool(reject) == territory, "placement arguments");
            if (reject && !reject(&tile, &u, &def) && !placement.players[1].IsBlockedEntry(u.type)) return 1;
            *result = {Int(id), 5};
            return 2;
        };
    };
    roster.set = [&](Id id, PlotCoord to, Id flags, Id options) {
        check(to == PlotCoord{Int(id), 5} && flags == 1 && !options, "formation set");
        ++moved;
    };
    PlotCoord result{};
    player.open_borders_from[1] = 1;
    check(!player.ExpelFromTerritory(1, 1, &result) && !moved, "open borders avoid scan");
    check(player.ExpelFromTerritory(1, 3, &result) && result == PlotCoord{7, 5} &&
          operations.queue.empty() && first.unit.activity == SkipTurn::awake && second.unit.activity == SkipTurn::awake,
          "war overrides, last result and wake");
    player.open_borders_from[1] = 0;
    int notices = 0, reports = 0;
    f.state.notify = [&](Id type, Int recipient, Int other, PlotCoord dest) {
        check(recipient == 0 && other == 1 && dest == PlotCoord{7, 5} &&
              type == (host.blocked_entry[2] ? 0x90fa1800u : 0x84ad28f0u), "expulsion notice");
        ++notices;
    };
    f.state.report = [&](Id type, Int actor, Int open) {
        check(type == 0x52e2805c && actor == 1 && !open && notices == 1, "border report after moves");
        ++reports;
    };
    live.definition->arguments.clear();
    check(borders->Initialize(live.params) && borders->Apply(live.recipient, 0) && host.enforce_borders,
          "default enables borders");
    host.SetCanEnforceBorders(true);
    check(reports == 1 && player.IsEnforcingBorders(1) && placement.players[1].enforces(),
          "changed borders and live placement");
    Test::DiplomacyRow(GameCore::Definitions::GetUnitDefinitions(), &GameCore::Definition::Unit::SetUnitType, "UNIT_TEST", 2);
    auto block_type = Test::DiplomacyProduct<GameEffects::Effects::AdjustBlockEntryUnitType>(live, {{"UnitType", "UNIT_TEST"}});
    check(block_type->SupportsRemove() && block_type->Apply(live.recipient, 0), "resolved unit type expels visitors");
    host.SetBlockedEntry(2, true);
    check(placement.players[1].IsBlockedEntry(2) && notices == 3 && moved == 8, "repeated blocks repeat scan");
    check(block_type->Remove(live.recipient, 0), "remove unit entry block");
    check(!placement.players[1].IsBlockedEntry(2) && notices == 3, "unblock skips scan");
    territory = false;
    f.state.occupants = [](PlotCoord) { return std::vector<std::pair<Int, Id>>{{1, 1}, {0, 12}, {0, 4}, {0, 7}}; };
    first.unit.activity = 0;
    check(player.ExpelFromTile(1, {4,4}, &result) && moved == 10 &&
          result == PlotCoord{4, 5} && !first.unit.activity, "tile snapshot, first result and no wake");
}
} // namespace

static void archive_lifetime() {
    using Owner = GameCore::Player::Diplomacy;
    Fixture f;
    for (auto& player : f.players) player.Uninitialize();
    auto& events = f.game.GetSignals();
    struct Observer : Simulation::Test::PlayerArchiveFixture {
        decltype(events)& signals;
        explicit Observer(decltype(events)& game) : signals(game) {}
        void Release(FAutoArchive& archive, const FAutoArchive::Variable& field) noexcept override {
            // 0x2aa0a94..0x2aa0b8b releases the five trailing fields before all handles.
            valid &= signals.player_connected.Empty() == (released >= 5);
            valid &= signals.players_met.Empty() == (released >= 5);
            PlayerArchiveFixture::Release(archive, field);
        }
    } sync(events);
    f.wars.rules[42].index = 0;
    {
        Owner contact(&sync);
        PlayerDiploInitParameters init;
        init.serialization = true;
        contact.Initialize(0, f.state, init);
        contact.source_turn[8] = 27;
        const auto clear_changes = [&] {
            for (auto& field : contact.m_syncArchive.variables) field.dirty = false;
        };
        const auto changed = [&](std::string_view name) {
            const auto& fields = contact.m_syncArchive.variables;
            const auto it = std::ranges::find(fields, name, &FAutoArchive::Variable::name);
            return it != fields.end() && it->dirty;
        };
        clear_changes();
        contact.messages.emplace_back(false, 3, 77, true);
        contact.ChangeBannedDiploActions(0, 2);
        contact.AddBannedDiploActionsSpecificCivilizations(0, 3);
        contact.AddDiploActionPrereqOverride(0, 6, 7);
        check(changed("m_aiBannedDiploActions") && changed("m_aBannedDiploActionsSpecificCivilizations") &&
              changed("m_aDiploActionOverrides"), "ban counters, civilization bans and overrides mark archive changes");
        clear_changes();
        contact.RemoveBannedDiploActionsSpecificCivilizations(0, 2);
        check(changed("m_aBannedDiploActionsSpecificCivilizations") && !changed("m_aiBannedDiploActions"),
              "specific ban rebuild edits only its own field even on a miss");
        contact.SetAllianceTourismMultiplier(23);
        contact.EditAllocatedWeariness().push_back({7, 5});
        contact.ChangeYieldPerDelegation(9, 2);
        contact.SetVisibilitySource(63, 8);
        contact.AddDynamicVisibility(1, 8, 3);
        contact.EditConvertedCities()[3] = true;
        GameCore::AI::Diplomatic occupation;
        occupation.relations = &contact;
        occupation.SetOccupyingOriginalCity(3, true);
        occupation.ChangeNumCitiesRazed(3, 2);
        occupation.ChangeNumCitiesLiberated(3, 1);
        occupation.SetNoOccupationPenalties(true);
        check(sync.value<std::array<bool, 64>>("m_bOccupiesOriginalCity")[3] &&
              sync.value<std::array<bool, 64>>("m_bConvertedCity")[3] &&
              sync.value<std::array<int, 64>>("m_iCitiesRazed")[3] == 2 &&
              sync.value<std::array<int, 64>>("m_iCitiesLiberated")[3] == 1 &&
              sync.value<bool>("m_bNoOccupationPenalties"), "occupation and conversion use the registered slots");
        using Losses = Types::Vector<GameCore::Player::CityWarWeariness, Types::LinearAlloc::Default<1, 0>>;
        check(sync.value<Losses>("m_aWarWearinessAllocations").at(0).m_iAmenitiesLost == 5 &&
              sync.value<eastl::vector<int>>("m_aiBannedDiploActions").front() == 2 &&
              sync.value<int>("m_AllianceTourismMultiplier") == 23 &&
              sync.value<GameCore::YieldIndexList<int>>("m_aYieldPerDelegation")[2] == 9 &&
              sync.value<Owner::HeldMessages>("m_heldMessages").at(0).m_messageHash == 77 &&
              contact.GetVisibilitySource(63) == 8 && contact.VisibilitySources().capacity() == 64 &&
              contact.GetBannedDiploActionsSpecificCivilizations(42, 3, f.wars),
              "owned rows survive until reverse archive release");
        check(sync.active->owner == &contact && sync.active->header.m_typeName == "PlayerDiplomacy" &&
              sync.fields.size() == 74 && sync.fields.front().name == "m_diplomaticVisibility" &&
              sync.fields.back().name == "m_abUnitsBlockedEntry" &&
              sync.value<int>("m_iTurnLastProtectorateWarInitiated") == 27 &&
              contact.SubscriptionCount() == 16 && !events.player_connected.Empty(), "all diplomacy handles and fields");
        check(changed("m_aWarWearinessAllocations") && changed("m_bConvertedCity") &&
              changed("m_bOccupiesOriginalCity") && changed("m_bNoOccupationPenalties") &&
              changed("m_iCitiesLiberated") && changed("m_iCitiesRazed") &&
              changed("m_aYieldPerDelegation") && changed("m_AllianceTourismMultiplier") &&
              changed("m_aDynamicBonuses") && changed("m_visibilitySource"), "gameplay writes mark the owning fields");
        clear_changes();
        const auto other = GameCore::PlayerTypes(3);
        check(contact.GetNumCitiesLiberated(other) == 1 && contact.GetNumCitiesRazed(other) == 2 &&
              contact.IsNoOccupationPenalties() && contact.IsOccupyingOriginalCity(other) &&
              !contact.IsOccupyingOriginalCity(GameCore::PlayerTypes(-1)) && contact.HasCityConvertedBy(3) &&
              contact.GetBannedDiploActions(42, f.wars) && contact.GetCityWarWeariness(7) == 5 &&
              std::ranges::none_of(contact.m_syncArchive.variables, &FAutoArchive::Variable::dirty),
              "occupation, conversion, ban and allocation queries leave the archive clean");
        events.player_connected.Emit(0);
        check(changed("m_heldMessages"), "connection clears the registered queue");
        check(contact.messages.empty(), "active connection listener clears held messages");
        contact.messages.emplace_back(true, 1, 88, false);
        contact.promises[1][2].turn = 12;
        contact.last_promises[2][3].turn = 17;
        contact.AddIncursionData(1, 2, 13);
        contact.IncrementGossipReports(1, 2);
    }
    check(sync.valid && sync.detached && sync.released == 74 && sync.ids.size() == 1 &&
          events.players_met.Empty() && events.player_connected.Empty() && events.city_liberated.Empty() &&
          events.player_destroyed.Empty() && events.route_ended.Empty() && events.route_started.Empty() &&
          events.tech_researched.Empty() && events.civic_culturevated.Empty() && events.player_turn_start.Empty() &&
          events.city_built.Empty() && events.nuke_used.Empty() && events.city_occupied.Empty() &&
          events.last_occupied.Empty() && events.city_ceded.Empty() && events.city_razed.Empty() &&
          events.city_returned.Empty(), "diplomacy removes all sixteen listeners on destruction");
    Simulation::Test::PlayerArchiveFixture rejected;
    rejected.reject = 73;
    try {
        Owner incomplete(&rejected);
    } catch (const std::runtime_error&) {
        check(rejected.valid && rejected.released == 73 && rejected.detached,
              "failed final registration unwinds only the preceding fields");
        return;
    }
    check(false, "final registration should fail");
}

int main() try {
    archive_lifetime();
    city_scores();
    lifecycle();
    conflict_events();
    player_reset();
    contacts();
    diplomatic_quarter();
    yields_and_effects();
    city_events();
    declarations();
    expulsion();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

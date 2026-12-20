#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"
#include "GameComponentFixture.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"

#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Goody_Hut.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Reporting/Notification.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <iostream>
#include <stdexcept>
#include <tuple>
#include <utility>

namespace {
using namespace Simulation;
using namespace Simulation::SecretSocieties;
namespace init = Simulation::Initialization;
using Ids = std::vector<Id>;
using GameCore::PlayerTypes;
using GameCore::SecretSocietyTypes;
using Players = eastl::vector<PlayerTypes>;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

constexpr Id minor = 3;
constexpr PlotCoord capital{6, 5}, origin{2, 3}, elsewhere{8, 6};
constexpr auto invalid = PlotCoord::Default();

Governors::Rules governor_rules() {
    Governors::Rules rules;
    rules.governors.resize(2);
    rules.promotions.resize(5);
    rules.governors[0].societies = {0};
    rules.governors[0].promotions = {0, 1, 2};
    rules.governors[1].societies = {2};
    rules.governors[1].promotions = {3, 4};
    rules.promotions[0].base = rules.promotions[3].base = true;
    rules.promotions[1] = {false, {0}, {2}};
    rules.promotions[2] = {false, {1}, {2}};
    rules.promotions[4] = {false, {3}, {1}};
    return rules;
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Game::Capabilities::Manager caps;
    GameCore::Game::DiplomaticRelations relations{4};
    GameCore::Player::Diplomacy dip[4];
    GameCore::Player::Influence influence[4];
    DismissalCommands::Player levy[4];
    Influence::EnvoyOrders orders{relations};
    Governors::Rules rules = governor_rules();
    GameCore::Player::CulturalIdentity ids[3]{{0}, {1}, {2}};
    Identity::Context context{};
    GameCore::Player::Governors titles[3]{{ids[0], context, rules}, {ids[1], context, rules},
                                   {ids[2], context, rules}};
    GameCore::Game::SecretSocietyManager m;
    std::vector<Notice> notices;
    std::vector<std::tuple<Hash, Id, Id>> reports;

    Fixture() {
        game.allocation = {0, 2, 1, minor};
        for (Id i : game.allocation) {
            auto& slot = config.slots[i];
            if (i == 0) slot.SetAsHuman();
            else slot.SetAsAI();
            slot.level = i == minor ? Contact::minor : init::major;
            game.players[i].id = i;
            game.players[i].ever_alive = true;
            processor.players[i].alive = processor.players[i].valid = true;
            dip[i].player = i;
            relations.players[i] = &dip[i];
            levy[i].level = Influence::CivilizationLevel{i != minor, i == minor};
            const auto kind = i == minor ? Influence::Kind::minor : Influence::Kind::major;
            orders.players.emplace(i, Influence::EnvoyPlayer{influence[i], levy[i], kind});
            if (i != minor) {
                m.governors[i] = &titles[i];
                titles[i].societies = &m;
            }
        }
        game.grants = &grants;
        game.InitializeLists();
        game.SetCurrentGameTurn(23);
        game.players[minor].capital = capital;
        game.capability_manager = &caps;
        caps.Initialize(Capabilities::Rules{{capability}});
        orders.alive = game.lists.alive;
        orders.BindGame(game);
        m.session = &game;
        m.rules = &rules;
        m.plots = &yields;
        m.relations = &relations;
        m.definitions = {Definition{0, 100}, std::nullopt, Definition{1, 0, 100},
                         Definition{-1, 0, 0, 100}, Definition{-1, 0, 0, 0, 100}};
        m.notify = [&](Notice n) { notices.push_back(n); };
        m.report = [&](Hash h, Id player, Id type) { reports.emplace_back(h, player, type); };
        m.Initialize();
    }
};

void component() {
    Fixture f;
    f.m.Uninitialize();
    auto& signals = f.game.GetSignals();
    {
        Components::Context context;
        GameCore::XP2::Game::Instance registry{context, [](auto, auto) -> Components::Factory {
            return [] { return std::make_unique<Components::Component>(); };
        }};
        registry.resolve_game = Simulation::Test::GameFactory;
        registry.RegisterComponents();
        check(registry.society_index == 23 && registry.society_hash == GameCore::Utilities::MakeHash("SecretSocietyManager") &&
              !GameCore::Game::SecretSocietyManager::Edit(registry) && !GameCore::Game::SecretSocietyManager::Get(registry), "registry before creation");
        GameCore::Game::SecretSocietyManager::RegisterComponent(registry, "SecretSocietyManager", [&] {
            auto manager = GameCore::Game::SecretSocietyManager::CreateComponent();
            check(!manager->GetParent() && manager->societies.empty() && manager->archive_id == 0x59ffff,
                  "manager defaults");
            manager->session = &f.game;
            return manager.release();
        });
        registry.resolve_map = Simulation::Test::MapFactory;
        registry.CreateComponents();
        auto* manager = GameCore::Game::SecretSocietyManager::Edit(registry);
        check(manager && GameCore::Game::SecretSocietyManager::Get(registry) == manager && manager->EditParent() == &f.game &&
              manager->GetParent() == &f.game && registry.m_kComponentRegistry.size() == 34, "registry identity");
        manager->Initialize(&registry);
        check(manager->parent == &registry && !signals.governor_appointed.Empty() && !signals.game_era_changed.Empty() &&
              !signals.find_wonder.Empty() && !signals.improvement_destroyed_by_unit.Empty() &&
              !signals.gave_influence_token.Empty() && !signals.unit_trigger_goody_hut.Empty() &&
              !signals.diplomatic_visibility_changed.Empty(), "seven subscriptions");
    }
    check(signals.governor_appointed.Empty() && signals.game_era_changed.Empty() &&
          signals.find_wonder.Empty() && signals.improvement_destroyed_by_unit.Empty() &&
          signals.gave_influence_token.Empty() && signals.unit_trigger_goody_hut.Empty() &&
          signals.diplomatic_visibility_changed.Empty(), "destruction releases handles");
}

void lifecycle() {
    Fixture f;
    auto& m = f.m;
    GameCore::Game::SecretSociety empty, typed{SecretSocietyTypes(2)};
    check(empty.type == SecretSocietyTypes(-1) && typed.type == SecretSocietyTypes(2) &&
          !empty.level && !typed.level && empty.turn == -1 && typed.turn == -1 &&
          empty.location == invalid && typed.location == invalid && typed.members.empty() &&
          typed.aware.empty(), "society defaults");
    m.CreateSociety(2, origin);
    f.game.SetCurrentGameTurn(24);
    m.CreateSociety(2, elsewhere);
    check(m.GetSociety(2) && m.GetSociety(2) == m.EditSociety(2) && m.GetSociety(2)->turn == 23 &&
          m.GetSociety(2)->location == origin && !m.GetSociety(0) && !m.EditSociety(-1), "creation");
    m.CreateSociety(-1, invalid);
    check(m.societies.size() == 2 && !m.GetSociety(-1), "sentinel is stored but unsearchable");
    m.Reset();
    auto& s = f.game.GetSignals();
    check(m.societies.empty() && !s.find_wonder.Empty(), "reset keeps subscriptions");
    m.UnsubscribeFromSignals();
    s.find_wonder.Emit(0, 1, origin);
    check(s.find_wonder.Empty() && !f.gameplay.calls, "unsubscribed");
    m.SubscribeToSignals();
    m.SubscribeToSignals();
    f.m.definitions[2]->natural_wonder = 1;
    f.gameplay.Initialize(1);
    s.find_wonder.Emit(0, 1, origin);
    check(f.gameplay.calls == 1 && m.societies.empty(), "resubscribe replaces handles");
    m.CreateSociety(0, origin);
    m.Uninitialize();
    check(m.societies.empty() && s.find_wonder.Empty() && m.GetParent() == &f.game, "teardown");
    f.game.capability_manager = nullptr;
    m.Initialize();
    check(!m.IsActive() && s.find_wonder.Empty() && !m.IsAllowedToUse(0), "disabled capability");
    m.session = nullptr;
    m.CreateSociety(0, origin);
    m.SubscribeToSignals();
    check(m.societies.empty() && s.find_wonder.Empty(), "detached manager");
}

void allowances() {
    Fixture f;
    auto& m = f.m;
    m.DiscoverSociety(0, 0, origin);
    m.JoinSociety(0, 0);
    f.caps.engine = [](Id player, Hash type) {
        check(type == capability, "allowance key");
        return player == 0 ? 2 : 0;
    };
    f.caps.Initialize(f.config);
    check(m.IsActive() && m.IsAllowedToUse(0) && m.IsAllowedToUse(1), "multiplayer human 2 and nonhuman");
    f.config.slots[1].SetAsHuman();
    check(!m.IsAllowedToUse(1), "human denied");
    m.AttemptDiscoverSociety(1, 0, invalid, 100);
    m.DiscoverSociety(1, 0, origin);
    check(!f.gameplay.calls && !m.IsAware(1, 0), "denial before draw or award");
    f.config.game_mode = 0xe9685ee7;
    f.game.SetLocalPlayer(0);
    check(!m.IsAllowedToUse(0) && !m.IsMember(0, 0) && m.IsAware(0, 0) &&
          m.GetNumPlayersInSociety(0) == 1, "single player allowance hides membership only");
    f.game.SetLocalPlayer(-1);
    check(m.IsAllowedToUse(1) && m.IsMember(0, 0), "no local player bypasses allowance");
    f.caps.Initialize(Capabilities::Rules{{99}});
    check(!m.IsActive() && !m.IsAllowedToUse(0), "missing mode");
}

void discovery() {
    Fixture f;
    auto& m = f.m;
    std::vector<Hash> order;
    f.titles[0].events.report = [&](Hash event, auto...) {
        check(m.IsAware(0, 2) && f.titles[0].GetGovernorPoints() == 1, "awareness before title");
        order.push_back(event);
    };
    m.report = [&](Hash event, Id, Id) { order.push_back(event); };
    m.notify = [&](Notice n) {
        check(n.first == (n.society == 2) && n.recipient == 0, "first-discovery flag");
        order.push_back(n.type);
    };
    f.game.GetSignals().society_discovered.Subscribe([&](Id id, Id type) {
        check(id == 0 && m.IsAware(id, type), "discovery signal state");
        order.push_back(1);
    });
    m.DiscoverSociety(minor, 2, invalid);
    m.DiscoverSociety(0, -1, invalid);
    m.DiscoverSociety(0, 2, origin);
    m.DiscoverSociety(0, 2, elsewhere);
    m.DiscoverSociety(0, 0, elsewhere);
    check(order == std::vector<Hash>{0xda3ef23d, 0xeace7288, 0xc9d2ed78, 1, 0xeace7288, 0xc9d2ed78, 1} &&
          f.titles[0].points == 1 && !f.titles[0].HasTitleBeenConsidered() &&
          m.GetSociety(2)->location == origin && m.GetSociety(2)->aware == Players{PlayerTypes(0)} &&
          m.IsAwareOfAnySociety(0) && !m.IsAwareOfAnySociety(1) && !m.IsMemberOfAnySociety(0) &&
          f.titles[0].IsAwareOfSecretSociety(2) && !f.gameplay.calls, "one title, ordered signals, no roll");
}

void chance() {
    Fixture f;
    auto& m = f.m;
    m.AttemptDiscoverSociety(0, -1, origin, 100);
    m.AttemptDiscoverSociety(minor, 0, origin, 100);
    check(!f.gameplay.calls, "invalid attempts consume nothing");
    m.AttemptDiscoverSociety(0, 0, origin, -5);
    check(f.gameplay.calls == 1 && f.gameplay.seed == 0x3039 && !m.IsAware(0, 0), "zero still rolls");
    m.AttemptDiscoverSociety(0, 0, origin, 125);
    check(f.gameplay.calls == 2 && f.gameplay.seed == 0xd3dc167e && m.IsAware(0, 0), "upper clamp");
    m.AttemptDiscoverSociety(0, 0, origin, 100);
    check(f.gameplay.calls == 3 && f.gameplay.seed == 0xa70427df && f.notices.size() == 1,
          "direct attempts roll even on repeat");

    f.yields.plots.at(f.map.GetPlotIndex(origin)).continent = 7;
    f.yields.plots.at(f.map.GetPlotIndex(elsewhere)).continent = 7;
    m.CreateSociety(2, elsewhere);
    // One of three majors aware gives 33. The other society on this continent gives 30.
    // At 80 percent, (33 + 30) * 0.8 truncates to 50.
    f.gameplay.Initialize(37);
    m.AttemptDiscoverSociety(1, 0, origin, 80);
    check(f.gameplay.calls == 1 && f.gameplay.seed == 0x81a985fa && !m.IsAware(1, 0), "roll equals 50");
    f.gameplay.Initialize(72);
    m.AttemptDiscoverSociety(1, 0, origin, 80);
    check(f.gameplay.calls == 1 && f.gameplay.seed == 0x7fc63ee1 && m.IsAware(1, 0), "roll 49");
    m.CreateSociety(3, elsewhere);
    m.CreateSociety(4, elsewhere);
    f.gameplay.Initialize(75);
    m.AttemptDiscoverSociety(2, 0, origin, 100);
    check(!m.IsAware(2, 0), "two of three aware, clamped geography, roll 26");
    f.gameplay.Initialize(1);
    m.AttemptDiscoverSociety(2, 0, origin, 100);
    check(m.IsAware(2, 0), "roll 25, geography floor");
    f.gameplay.Initialize(28);
    m.AttemptDiscoverSociety(0, 0, origin, 100);
    check(f.gameplay.calls == 1 && f.notices.size() == 3 && !f.map_rng.calls, "no repeated discovery");
    f.game.lists.ever_majors = {0, 1, 2, 4, 5, 6, 7, 8, 9};
    m.EditSociety(0)->aware = {PlayerTypes(0), PlayerTypes(1)};
    f.gameplay.Initialize(19);
    m.AttemptDiscoverSociety(2, 0, invalid, 100);
    check(m.IsAware(2, 0) && f.gameplay.seed == 0xe1b80250,
          "Q8 truncates two ninths to 56, so roll 88 beats 89");
    m.EditSociety(0)->aware = {PlayerTypes(0), PlayerTypes(1), PlayerTypes(4), PlayerTypes(5), PlayerTypes(6), PlayerTypes(7), PlayerTypes(8), PlayerTypes(9)};
    f.gameplay.Initialize(14);
    m.AttemptDiscoverSociety(2, 0, invalid, 100);
    check(m.IsAware(2, 0), "awareness term floors at ten, roll 59");
    f.game.lists.ever_majors.clear();
    m.EditSociety(0)->aware.pop_back();
    f.gameplay.Initialize(35);
    m.AttemptDiscoverSociety(2, 0, invalid, 100);
    check(m.IsAware(2, 0) && f.gameplay.seed == 0xfe1ce920, "invalid plot and missing count default to 50 each");
}

void requirements() {
    using GameCore::Context::Globals;
    using Manager = GameCore::Game::SecretSocietyManager;
    Fixture f;
    Components::Context context;
    Components::Game components{context, {}, f.config, f.map_rng, f};
    components.state->game.signals = f.game.signals;
    Manager::RegisterComponent(components, "SecretSocietyManager", [] { return Manager::CreateComponent().release(); });
    components.AddComponent(Manager::CreateComponent(), "SecretSocietyManager");
    auto& manager = *Manager::Edit(components);
    manager.session = &f.game;
    manager.relations = &f.relations;
    manager.definitions = f.m.definitions;
    manager.governors = f.m.governors;

    Modifiers::Events::Objects objects{f.cities, f.yields, {}};
    GameEffects::Instance effects(objects.pool);
    components.effects = &effects;
    struct Restore {
        GameCore::Game::Instance* previous;
        ~Restore() { Globals::ms_pkCurrentGame = previous; }
    } restore{std::exchange(Globals::ms_pkCurrentGame, &components)};
    auto& signals = f.game.GetSignals();
    check(&effects.GetSignals() == &signals && &std::as_const(effects).GetSignals() == &signals,
          "both effects accessors return the active game's signal bus");

    const auto owner = objects.MakeObject(&f.game.players[0]);
    const auto other = objects.MakeObject(&f.game.players[1]);
    const auto stranger = objects.MakeObject(&f.game.players[2]);
    auto& system = effects.GetRequirementSystem();
    // Ethiopia mode requirement IDs and the XP2 Types hashes.
    const char* allianceId = "REQUIRE_ALLIANCE_SHARES_SECRET_SOCIETY";
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        allianceId, GameCore::Utilities::MakeHash("REQUIREMENT_ALLIANCE_SHARES_SECRET_SOCIETY")));
    const char* sameId = "REQUIRE_PLAYER_IS_SAME_SECRET_SOCIETY";
    const char* differentId = "REQUIRE_PLAYER_IS_DIFFERENT_SECRET_SOCIETY";
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        sameId, static_cast<Hash>(-1808663958)));
    system.AddRequirementDefinition(std::make_shared<GameEffects::SimpleRequirementDefinition>(
        differentId, static_cast<Hash>(-787293642)));
    {
        auto alliance = Modifiers::Events::MakeObject(objects, Modifiers::Collections::AllianceReference{1, 0, 0});
        auto shared = system.GetRequirement(alliance, stranger, allianceId);
        auto invalid = system.GetRequirement(owner, stranger, allianceId);
        check(shared && invalid && !shared->IsMet() && !invalid->IsMet(), "alliance context required");
        int changes = 0;
        shared->GetOnStateChanged().Subscribe([&](auto*, auto, auto) { ++changes; });
        auto same = system.GetRequirement(owner, other, sameId);
        check(same && !same->IsMet() && signals.society_discovered.Empty() &&
              !signals.society_joined.Empty() && !signals.society_left.Empty(), "same listens to membership only");
        auto different = system.GetRequirement(owner, stranger, differentId);
        auto reverse = system.GetRequirement(stranger, owner, differentId);
        check(different && reverse && !different->IsMet() && !reverse->IsMet() &&
              !signals.society_discovered.Empty(), "different also listens for awareness");

        manager.DiscoverSociety(0, 0, origin);
        manager.DiscoverSociety(1, 0, origin);
        manager.JoinSociety(0, 0);
        check(!same->IsMet(), "awareness is insufficient");
        manager.JoinSociety(1, 0);
        check(same->IsMet() && shared->IsMet() && changes == 1, "second partner joins society zero");
        shared->ForceState(GameEffects::NotMet);
        signals.society_left.Emit(2, 0);
        check(!shared->IsMet() && changes == 1, "nonpartner subject ignored");
        signals.society_joined.Emit(0, 2);
        check(shared->IsMet() && changes == 2, "first partner rechecks live membership regardless of payload");
        manager.DiscoverSociety(2, 2, origin);
        manager.JoinSociety(2, 2);
        check(!different->IsMet() && !reverse->IsMet(), "unobserved membership");
        manager.DiscoverSociety(0, 2, elsewhere);
        check(different->IsMet() && !reverse->IsMet(), "only the context learned the other membership");

        same->ForceState(GameEffects::NotMet);
        different->ForceState(GameEffects::NotMet);
        signals.society_discovered.Emit(1, 0);
        signals.society_joined.Emit(2, 0);
        check(!same->IsMet() && different->IsMet(), "ignore unrelated join and reevaluate the subject regardless of society");
        different->ForceState(GameEffects::NotMet);
        signals.society_left.Emit(1, 2);
        check(same->IsMet() && !different->IsMet(), "unrelated leave does not invalidate different");
        signals.society_joined.Emit(0, 2);
        check(different->IsMet(), "context joins");
        manager.LeaveSociety(0, 0);
        check(!same->IsMet() && !different->IsMet() && !shared->IsMet() && changes == 3,
              "context leave sees the compacted membership");

        auto missing = std::make_shared<GameEffects::Objects::ModifierObject>(99);
        auto badContext = system.GetRequirement(missing, other, sameId);
        auto badSubject = system.GetRequirement(owner, missing, differentId);
        check(badContext && badSubject && !badContext->IsMet() && !badSubject->IsMet(), "missing player interfaces");
        badContext->ForceState(GameEffects::Met);
        badSubject->ForceState(GameEffects::Met);
        signals.society_left.Emit(0, 2);
        signals.society_joined.Emit(1, 2);
        check(badContext->IsMet() && badSubject->IsMet(), "both player interfaces required for invalidation");
    }
    check(signals.society_discovered.Empty() && signals.society_joined.Empty() && signals.society_left.Empty() &&
          !f.gameplay.calls, "leaf destruction disconnects all channels and checks use no gameplay draws");
}

void delivery() {
    namespace N = GameCore::Reporting::Notification;
    Fixture f;
    Test::DefinitionContext live{f.game};
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    struct Effects : NotificationEffects {
        std::vector<unsigned> added;
        void Added(int player, const N::Instance& record) override {
            check(player == 0 && record.owner == 0 && record.id == added.size() &&
                  record.added_turn == 23 && !record.automatic, "attached society notice");
            added.push_back(record.type);
        }
        void Activated(int, const N::Instance&, bool) override {}
        void Dismissed(int, const N::Instance&) override {}
        void LocalBlockingChanged(int, int) override {}
    } effects;
    const AutoDecision definitions[]{
        {DecisionType(0xc9d2ed78), 0, false}, {DecisionType(0x5edb214e), 0, false},
        {DecisionType(0x918e668a), 0, false}, {DecisionType(0x04000066), 0, false}};
    TurnNotifications slot{manager, effects};
    slot.update.automatic = definitions;
    slot.update.configured_human = true;
    live.notifications[0] = &slot;
    TurnNotifications ai{manager, effects};
    ai.update.automatic = definitions;
    live.notifications[1] = &ai;
    f.m.report = {};
    f.m.notify = {};
    auto reports = std::make_shared<std::vector<unsigned>>();
    for (unsigned hash : {0xeace7288u, 0x83d6ba74u}) {
        GameCore::Cache::Dispatcher::Register(hash,
            [reports](unsigned event, const GameCore::Events::EventData1* data, const Data::TypedVariantMap*) {
                if (data->iData1 == 0 && data->iData2 == 0) reports->push_back(event);
            }, {});
    }
    f.m.definitions[0]->name = "LOC_SOCIETY";
    f.game.GetSignals().society_discovered.Subscribe([&](Id player, Id type) {
        if (player == 0 && type == 0)
            check(effects.added == std::vector<unsigned>{0xc9d2ed78} &&
                  *reports == std::vector<unsigned>{0xeace7288}, "discovery event and notice precede signal");
    });
    f.m.DiscoverSociety(0, 0, origin);
    f.m.DiscoverSociety(0, 0, elsewhere);
    const auto& discovery = manager.players[0].records.front();
    check(discovery.parameters.GetSize() == 3 && discovery.parameters.GetVariant(0xd6fcf3e4).AsInt() == 0 &&
          discovery.parameters.GetVariant(0xa1fbc372).AsInt() == 0 &&
          discovery.parameters.GetVariant(0x38f292c8).GetType() == Data::VariantValueType::dvt_Bool &&
          discovery.Integer(0x38f292c8) == 1, "first discovery typed payload");
    f.m.JoinSociety(0, 0);
    f.m.JoinSociety(0, 0);
    check(manager.players[0].records.back().parameters.GetSize() == 2 &&
          *reports == std::vector<unsigned>{0xeace7288, 0x83d6ba74},
          "membership reports once, omitting first-discovery flag");
    f.m.DiscoverSociety(1, 0, origin);
    f.relations.SetHasMet(0, 1, 2);
    f.m.JoinSociety(1, 0);
    const auto& observer = manager.players[0].records.back();
    check(effects.added == std::vector<unsigned>{0xc9d2ed78, 0x5edb214e, 0x918e668a} &&
          manager.players[1].records.empty() && observer.message_arguments.size() == 2 &&
          observer.summary_arguments == observer.message_arguments &&
          std::get<SavedText>(observer.summary_arguments[1].value).key == "LOC_SOCIETY",
          "AI suppressed, met member receives leader and society text");
    f.rules.promotions[1].earliest_eras = {7};
    f.m.OnGameEraChanged(6, 7);
    check(effects.added.size() == 4 && effects.added.back() == 0x04000066 &&
          manager.players[0].records.back().summary_arguments.size() == 1, "era notice to bound member");
    const N::Type type(0xc9d2ed78);
    check(type.m_hType == 0xc9d2ed78 && !type.m_hSubType, "native type initializes subtype");
    using GameCore::Reporting::Value;
    const Value a(10, 5), b(10, 6);
    check(N::Send(PlayerTypes(-1), type, a, b).IsInvalid() && N::Send(PlayerTypes(1), type, a, b).IsInvalid() &&
          N::Send(PlayerTypes(2), type, a, b).IsInvalid() &&
          N::Send(PlayerTypes(0), {77}, a, b).IsInvalid(), "invalid, nonhuman, unbound and unknown suppression");
    slot.update.game_uninitializing = true;
    check(N::Send(PlayerTypes(0), type, a, b, b).IsInvalid() && effects.added.size() == 4,
          "teardown suppresses typed delivery");
}

void membership() {
    Fixture f;
    auto& m = f.m;
    check(m.GetSocietyMembership(0) == -1 && !m.GetNumPlayersInSociety(-1) &&
          m.AreMembersOfSameSociety(0, 1) == -1 && !m.IsKnownMemberOfDifferentSociety(0, 1),
          "no membership");
    m.JoinSociety(0, 0);
    m.DiscoverSociety(0, 1, origin);
    m.JoinSociety(0, 1);
    m.DiscoverSociety(0, 0, origin);
    m.JoinSociety(1, 0);
    m.JoinSociety(minor, 0);
    m.LeaveSociety(0, 0);
    check(!m.IsMemberOfAnySociety(0) && !m.GetNumPlayersInSociety(0),
          "missing society, definition, awareness or major");
    m.DiscoverSociety(1, 0, origin);
    f.relations.SetHasMet(0, 1, 2);
    f.notices.clear();
    f.reports.clear();
    Ids joined, left;
    f.game.GetSignals().society_joined.Subscribe([&](Id player, Id type) {
        check(m.IsMember(player, type) && f.notices.back().type == 0x5edb214e, "joined after notice");
        joined.push_back(player);
    });
    f.game.GetSignals().society_left.Subscribe([&](Id player, Id type) {
        check(type == 0 && std::get<0>(f.reports.back()) == 0x6de27f3d, "left after report");
        left.push_back(player);
    });
    m.JoinSociety(0, 0);
    m.JoinSociety(0, 0);
    m.JoinSociety(1, 0);
    check(joined == Ids{0, 1} && f.notices == std::vector<Notice>{{0x5edb214e, 0, 0},
          {0x5edb214e, 1, 0}, {0x918e668a, 0, 0, 1}} &&
          f.reports.size() == 2 && std::get<0>(f.reports[0]) == 0x83d6ba74,
          "existing met member receives join notice once");
    check(m.GetSocietyMembership(0) == 0 && m.IsMemberOfAnySociety(1) &&
          m.AreMembersOfSameSociety(0, 1) == 0 && !m.IsKnownMemberOfDifferentSociety(0, 1) &&
          m.GetNumPlayersInSociety(0) == 2, "same society type zero");
    f.relations.effects.same_society = [&](Id a, Id b) { return m.AreMembersOfSameSociety(a, b); };
    f.relations.points_society = 6;
    check(f.relations.GetAlliancePointsPerTurn(0, 1, {}) == 6, "live alliance bonus");
    m.DiscoverSociety(2, 2, origin);
    m.JoinSociety(2, 2);
    m.DiscoverSociety(0, 2, elsewhere);
    m.JoinSociety(0, 2);
    check(m.GetSocietyMembership(0) == 0 && m.IsKnownMemberOfDifferentSociety(0, 2) &&
          !m.IsKnownMemberOfDifferentSociety(2, 0) && m.AreMembersOfSameSociety(0, 2) == -1,
          "exclusive membership and directional knowledge");
    m.LeaveSociety(2, 0);
    m.LeaveSociety(1, 0);
    check(m.GetSociety(0)->members == Players{PlayerTypes(0), PlayerTypes(1)}, "leaving from the tail preserves entry");
    m.LeaveSociety(0, 0);
    check(m.GetSociety(0)->members == Players{PlayerTypes(1), PlayerTypes(1)} && m.GetNumPlayersInSociety(0) == 2 &&
          !m.IsMember(0, 0) && m.IsAware(0, 0) && left == Ids{1, 0} &&
          f.relations.GetAlliancePointsPerTurn(0, 1, {}) == 0, "compaction without erase");
}

void eras_and_choices() {
    Fixture f;
    auto& m = f.m;
    GameCore::Game::GreatPeople people;
    Score::Eras scores;
    GameCore::Game::Eras world{f.game, people, f.techs, f.culture, scores};
    people.eras = {{10, 0}, {30, 0}, {20, 0}};
    people.current_era = 0;
    auto& t = f.titles[0];
    t.game_eras = &world;
    check(!t.AppointGovernor(0), "no title");
    m.DiscoverSociety(0, 0, origin);
    check(!t.AppointGovernor(1) && t.AppointGovernor(0) && t.GetSecretSociety() == 0 &&
          t.GetGovernorPointsSpent() == 1 && !t.AppointGovernor(0), "external appointment joins");
    m.DiscoverSociety(0, 2, origin);
    t.ChangeGovernorPoints(1);
    check(!t.CanEarnPromotion(0, 1) && !t.CanAppointGovernor(1), "era and membership restrictions");
    people.current_era = 1;
    check(t.CanEarnPromotion(0, 1), "era chronology can be later despite a lower index");
    people.eras[1].chronology = 20;
    check(!t.CanEarnPromotion(0, 1), "equal chronology favors the distinct minimum era");
    people.current_era = 0;
    GameCore::Governor::Instance g(f.rules);
    g.SetOwner(1);
    g.SetType(0);
    m.OnGovernorAppointed(nullptr);
    m.OnGovernorAppointed(&g);
    check(!m.IsMember(1, 0), "unaware appointment");
    m.DiscoverSociety(1, 0, origin);
    m.OnGovernorAppointed(&g);
    m.DiscoverSociety(2, 2, elsewhere);
    g.SetOwner(2);
    g.SetType(1);
    m.OnGovernorAppointed(&g);
    check(m.IsMember(1, 0) && m.IsMember(2, 2), "appointment picks matching reference");
    m.CreateSociety(3, invalid);
    m.CreateSociety(8, invalid);
    f.notices.clear();
    m.OnGameEraChanged(2, 3);
    check(f.notices.empty(), "no late or previous-era notice");
    m.OnGameEraChanged(3, 1);
    check(f.notices == std::vector<Notice>{{0x04000066, 2, 2}}, "only matching condition");
    f.notices.clear();
    f.processor.players[1].alive = false;
    world.SetCurrentEra(2, 45);
    world.SetCurrentEra(2, 46);
    check(f.notices == std::vector<Notice>{{0x04000066, 0, 0}, {0x04000066, 1, 0},
          {0x04000066, 0, 0}, {0x04000066, 1, 0}} && t.GetGovernorPointsSpent() == 1 &&
          t.CanEarnPromotion(0, 1) && !t.CanEarnPromotion(0, 2), "promotion then member order, no auto-promotion");
    check(t.PromoteGovernor(0, 1) && t.GetGovernorPointsSpent() == 2 && !f.gameplay.calls,
          "caller selects the title");
}

void envoys() {
    Fixture f;
    auto& m = f.m;
    auto& target = f.orders.players.at(minor);
    target.received[0] = 2;
    m.OnPlayerGaveInfluenceToken(-1, minor, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, -1, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(minor, minor, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, 2, 1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, minor, 0, -1, false);
    m.OnPlayerGaveInfluenceToken(0, minor, -1, -1, false);
    m.OnPlayerGaveInfluenceToken(0, minor, 1, -1, false);
    target.virtual_tokens[0] = 1;
    m.OnPlayerGaveInfluenceToken(0, minor, 2, -1, false);
    check(!f.gameplay.calls && m.societies.empty(), "role, missing, nonpositive and mismatched totals");
    f.game.players[minor].capital.reset();
    m.OnPlayerGaveInfluenceToken(0, minor, 3, 1, true);
    m.OnPlayerGaveInfluenceToken(0, minor, 3, -1, false);
    check(f.gameplay.calls == 1 && m.GetSociety(0)->location == invalid && f.titles[0].points == 1,
          "first delta includes virtual tokens, absent capital, no reroll");
    f.game.players[minor].capital = elsewhere;
    f.game.GetSignals().society_discovered.Subscribe([&](Id player, Id type) {
        if (player == 1 && type == 0) f.game.players[minor].capital = capital;
    });
    m.definitions[2]->city_state = 100;
    m.definitions[3]->city_state = -1;
    f.relations.SetHasMet(1, minor, 0);
    const Influence::Player sender{1, true, f.levy[1].level};
    auto& player = f.influence[1];
    player.tokens_to_give = 2;
    player.duplicate_first_tokens = 1;
    f.gameplay.Initialize(0);
    check(player.GiveTokenToPlayer(sender, f.orders.Target(minor, 1), f.orders) &&
          f.orders.GetTokensReceived(minor, 1) == 2 && player.tokens_to_give == 1 &&
          f.gameplay.calls == 2 && f.gameplay.seed == 0xd3dc167e && m.IsAware(1, 0) &&
          m.IsAware(1, 2) && m.GetSociety(2)->location == capital && f.titles[1].points == 1,
          "first grant dispatches in definition order before the ordinary token");
    m.definitions[3]->city_state = 100;
    f.orders.minimum = 5;
    check(player.GiveTokenToPlayer(sender, f.orders.Target(minor, 1), f.orders) &&
          !player.GiveTokenToPlayer(sender, f.orders.Target(minor, 1), f.orders) &&
          f.gameplay.calls == 2 && !m.IsAware(1, 3), "later and rejected orders skip discovery");
}

void visibility_change() {
    Fixture f;
    auto& m = f.m;
    f.relations.SetHasMet(0, 2, 1);
    f.dip[2].SetVisibilityOn(0, 3, f.relations);
    f.processor.players[2].alive = false;
    m.DiscoverSociety(0, 0, origin);
    m.JoinSociety(0, 0);
    check(m.IsAware(2, 0) && !m.IsMember(2, 0) && f.titles[2].points == 1 &&
          !m.IsAware(1, 0) && !f.gameplay.calls, "join checks ever-alive observers");
    auto* viewer = f.game.GetPlayer(1);
    auto* target = f.game.GetPlayer(0);
    f.dip[1].SetVisibilityOn(0, 4, f.relations);
    m.OnDiplomaticVisibilityChanged(viewer, target);
    f.relations.SetHasMet(1, 0, 4);
    m.OnDiplomaticVisibilityChanged(nullptr, target);
    m.OnDiplomaticVisibilityChanged(viewer, nullptr);
    f.dip[1].SetVisibilityOn(0, 2, f.relations);
    m.OnDiplomaticVisibilityChanged(viewer, target);
    check(!m.IsAware(1, 0), "no contact, null participant, insufficient visibility");
    GameCore::Diplomacy::Manager sessions;
    Contact::Manager contacts{f.game, f.relations, sessions, 5};
    GameCore::Game::Gossip::Manager history{contacts};
    f.dip[1].SetVisibilityOn(0, 3, f.relations);
    check(!m.IsAware(1, 0), "visibility write precedes gossip dispatch");
    f.dip[1].RecordVisibilityLevels(history);
    check(m.IsAware(1, 0) && f.titles[1].points == 1 && !f.gameplay.calls &&
          history.history.size() == 1, "live gossip grant without a society roll");
    m.OnDiplomaticVisibilityChanged(viewer, target);
    m.DiscoverSociety(0, 2, origin);
    m.OnDiplomaticVisibilityChanged(viewer, target);
    check(!m.IsAware(1, 2) && f.titles[1].points == 1 && !f.gameplay.calls, "awareness alone does not spread");
}

void map_signals() {
    Fixture f;
    auto& m = f.m;
    auto& unit = f.grants.State(0).units.try_emplace(10, 0, 3, 10u).first->second;
    auto& city_state = f.grants.State(minor).units.try_emplace(11, minor, 3, 11u).first->second;
    unit.operations.location = elsewhere;
    f.game.GetSignals().camp = 7;
    m.OnFindWonder(minor, 2, origin);
    m.OnFindWonder(0, -1, origin);
    m.OnImprovementDestroyedByUnit(7, nullptr);
    m.OnImprovementDestroyedByUnit(7, &city_state);
    m.OnImprovementDestroyedByUnit(6, &unit);
    m.OnUnitTriggerGoodyHut(nullptr, 5);
    m.OnUnitTriggerGoodyHut(&unit, -1);
    m.OnUnitTriggerGoodyHut(&city_state, 5);
    check(!f.gameplay.calls, "map filters old and invalid events");
    m.OnFindWonder(0, 2, origin);
    m.OnFindWonder(0, 2, elsewhere);
    m.OnImprovementDestroyedByUnit(7, &unit);
    check(m.GetSociety(2)->location == origin && m.GetSociety(3)->location == elsewhere &&
          f.gameplay.calls == 2, "wonder and camp discovery sites");
    unit.operations.location = capital;
    GameCore::Player::Goody_Hut village{f.grants};
    village.types = {{1, -1, {{5, 1}}}};
    village.Initialize(0);
    village.ApplyGoodyHut(&unit, nullptr, 1);
    m.OnUnitTriggerGoodyHut(&unit, 5);
    check(f.gameplay.calls == 5 && f.gameplay.seed == 0x0daa96f5 && m.GetSociety(4)->location == capital &&
          f.titles[0].points == 1 && !f.map_rng.calls, "two village draws then society roll");
    auto& other = f.grants.State(1).units.try_emplace(12, 1, 3, 12u).first->second;
    m.OnUnitTriggerGoodyHut(&other, 5);
    check(f.gameplay.calls == 6 && m.IsAware(1, 4), "major village handler");
}

} // namespace

int main() {
    try {
        component();
        lifecycle();
        allowances();
        discovery();
        chance();
        membership();
        delivery();
        requirements();
        eras_and_choices();
        envoys();
        visibility_change();
        map_signals();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2dcbf10 SecretSociety::toString

// XP2 test 0x2dcc690 SecretSocietyManager::InitializeLogging
// XP2 test 0x2dccf70 SecretSocietyManager::LogEvent

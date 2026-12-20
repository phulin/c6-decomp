#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/AdjustGovernorPointsEffect.hpp"
#include "GameCore/AI/AiMapChange.hpp"
#include "Simulation/YieldAnalysis.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "ConstructionFixture.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

// XP2 test 0x2117660 Governors::LogGovernorAnalysis

namespace GameCore::AI {

struct GovernorsTest {
    static bool Updated(const Governors& governors) { return governors.m_governorAnalyzer.m_isUpdated; }

    static void Run(Player::Instance& minor, GlobalAi& global) {
        const auto check = [](bool condition, const char* message) {
            if (!condition) throw std::runtime_error(message);
        };
        using Status = OffTurnProcessingStatus;
        using Priority = Control::ControlPriority;
        GovernorAnalyzer unbound;
        unbound.Execute(0);
        check(unbound.m_isUpdated, "unbound analyzer publishes completion");
        unbound.ResetTurn();
        check(!unbound.m_isUpdated, "analyzer reset clears completion");

        Simulation::Components::Context context;
        using namespace Simulation::Components;
        GameCore::XP2::Game::Instance components{context, {}};
        auto& registry = components.CreatePlayerManager();
        const auto id = minor.GetID();
        auto config = minor.game->config;
        GameCore::Phase::Processor processor;
        GameCore::Random gameplay, map;
        Simulation::Initialization::Initializer game{config, processor, gameplay, map, minor.game->effects};
        game.components = &components;
        game.InitializePlayerManager();
        auto& owner = *game.ManagerInitializePlayer(id, 1);
        auto& slot = registry.roster.at(id);
        auto& titles = Player::Governors::Edit(&slot);
        titles.points = 1;
        auto& rules = titles.standalone->rules;
        rules.governors.resize(2);
        rules.governors[1].collection_index = 1;
        rules.governors[1].promotions = {0};
        rules.promotions.resize(1);
        auto& defs = const_cast<Definition::GovernorCollection&>(Definitions::GetGovernorDefinitions());
        auto& promotions = const_cast<Definition::GovernorPromotionCollection&>(Definitions::GetGovernorPromotionDefinitions());
        check(!defs.GetCount() && !promotions.GetCount(), "empty synthetic governor catalog");
        for (const auto& row : rules.governors) defs.push_back(std::make_unique<Definition::Governor>(row));
        promotions.push_back(std::make_unique<Definition::GovernorPromotion>());

        owner.InitializeAiSystems();
        owner.InitializeAiSystems();
        auto& governors = Governors::Edit(&slot);
        check(&Governors::Get(slot) == &governors && &Governors::Get(&slot) == &governors &&
              &Governors::Edit(slot) == &governors, "all AI accessors share the registered instance");
        auto& job = governors.m_governorAnalyzer;
        auto& signals = owner.GetSignals();
        auto& economy = owner.GetEconomicAI();
        check(economy.IsInitialized() && signals.start_new_turn.GetSubscriptionCount() == 2 &&
              signals.off_turn_processing.GetSubscriptionCount() == 2 && !signals.turn_activate.Empty(),
              "Economic and Governors each attach once without a city roster");
        economy.Uninitialize();
        check(governors.boundTo(owner) && governors.m_syncArchive.GetID() == (0x340000u | unsigned(owner.GetID())) &&
              governors.m_syncArchive.variables.size() == 3 && signals.off_turn_processing.GetSubscriptionCount() == 1 &&
              signals.start_new_turn.GetSubscriptionCount() == 1 && signals.received_new_contract.GetSubscriptionCount() == 1 &&
              signals.turn_activate.Empty(), "AI slot zero subscribes once independently of control activation");
        check(!job.m_canUseGovernors && job.m_analyses->get().size() == 2 &&
              job.m_promotionAnalyses->get().size() == 1 && !job.m_isUpdated, "minor initializes both lists");
        auto& row = (*job.m_analyses)[1];
        auto& promotion = (*job.m_promotionAnalyses)[0];
        check(row.m_player == &owner && row.m_governor == GovernorTypes{1} &&
              promotion.m_player == &owner && promotion.m_promotion == GovernorPromotionTypes{0} &&
              promotion.m_forGovernors.size() == 1 && promotion.m_forGovernors[0] == GovernorTypes{1},
              "promotion membership uses player eligibility in catalog order");
        auto copy = row;
        GovernorAnalysis moved{std::move(copy)};
        copy = moved;
        moved = std::move(copy);
        auto related = promotion;
        GovernorPromotionAnalysis movedPromotion{std::move(related)};
        related = movedPromotion;
        movedPromotion = std::move(related);
        check(moved.m_player == &owner && moved.m_governor == GovernorTypes{1} &&
              movedPromotion.m_player == &owner && movedPromotion.m_forGovernors == promotion.m_forGovernors,
              "copy and move retain the player binding, index and eligible governors");
        promotion.m_value = FixedPoint{17};
        check(row.Value() == FixedPoint{-1} && governors.BestGovernorValue() == FixedPoint{0} &&
              promotion.Value() == FixedPoint{17} && promotion.HasGovernor(GovernorTypes{1}) &&
              !promotion.HasGovernor(GovernorTypes{0}), "empty cities and unowned promotion");
        row.m_values = {FixedPoint{-3}, FixedPoint{5}, FixedPoint{2}};
        check(row.Value() == FixedPoint{5} && governors.BestGovernorValue() == FixedPoint{5},
              "unowned governor takes the best cached city");
        AdjustGovernorPointsEffect points;
        std::unique_ptr<GameEffectAnalysis::AnalysisData> data(points.InitializeData({{"Delta", "-2"}}));
        GameModifierAnalysis analysis;
        analysis.Player = &owner;
        analysis.ExpectedBonusValue = 40;
        analysis.TimeHorizon = 9;
        AiMapChanges changes;
        check(points.Analyze(analysis, data.get(), changes) && analysis.ExpectedBonusValue == 20,
              "signed title change is a single weighted payment");
        Control::Handle contract;
        check(!signals.received_new_contract.Dispatch(contract), "governors decline contracts");

        GrandStrategic pendingStrategy;
        CultureAi pendingCulture;
        owner.grand_strategic_ai = &pendingStrategy;
        owner.culture_ai = minor.culture_ai;
        owner.m_pkDiplomaticAi = minor.m_pkDiplomaticAi;
        int polls{};
        const auto stop = [&] {
            ++polls;
            check(global.AreJobsRunning() && governors.DoOffTurn({}) == Status::NOT_PROCESSED,
                  "done guard is set before continuation and caller barrier");
            return Status::PROCESSED_STOP;
        };
        check(governors.DoOffTurn(stop) == Status::NOT_PROCESSED, "wait for production");
        owner.grand_strategic_ai = minor.grand_strategic_ai;
        owner.culture_ai = &pendingCulture;
        check(governors.DoOffTurn(stop) == Status::NOT_PROCESSED, "wait for policies");
        owner.culture_ai = minor.culture_ai;
        owner.m_pkDiplomaticAi = &minor.game->players[0].GetDiplomaticAI();
        check(governors.DoOffTurn(stop) == Status::NOT_PROCESSED && !polls && !job.m_isUpdated &&
              !global.AreJobsRunning(), "unfinished diplomacy consumes no scheduler poll");
        owner.m_pkDiplomaticAi = minor.m_pkDiplomaticAi;
        const auto status = governors.DoOffTurn(stop);
        global.WaitForJobs();
        check(status == Status::PROCESSED_STOP && polls == 1 && job.m_isUpdated && promotion.m_value == FixedPoint{17},
              "minor worker finishes without evaluating the populated catalogs");
        check(signals.start_new_turn.Dispatch(Priority{4}) && !job.m_isUpdated, "reset ignores priority and requests work");
        const auto again = governors.DoOffTurn([] { return Status::PROCESSED_CONTINUE; });
        global.WaitForJobs();
        check(again == Status::PROCESSED_CONTINUE && job.m_isUpdated && titles.CanAppoint(),
              "next turn runs once and propagates continue");
        governors.DoTurnActivate(Priority{3}, true);
        governors.DoTurnActivate(Priority{2}, false);
        check(titles.GetNumGovernors() == 0 && titles.GetGovernorPointsSpent() == 0 &&
              titles.GetGovernorPoints() == 1, "minor activation leaves titles and appointments untouched");

        // Test GovernorAnalysis::Value(CityID) edge and match cases (0x2116850).
        const Player::CityID cityA{PlayerTypes{id}, 101u};
        const Player::CityID cityB{PlayerTypes{id}, 102u};
        const Player::CityID minorCapId{PlayerTypes{2}, 201u};
        const Player::CityID missingCity{PlayerTypes{id}, 999u};
        row.m_cityIds.clear();
        row.m_values.clear();
        check(row.Value(cityA) == FixedPoint{-1}, "empty analysis returns -1 for CityID");
        row.m_cityIds = {cityA};
        row.m_values = {FixedPoint{5}, FixedPoint{6}};
        check(row.Value(cityA) == FixedPoint{-1}, "mismatched city/value sizes return -1");
        row.m_cityIds = {Player::CityID{PlayerTypes{-1}, UINT32_MAX}, cityA, cityB, minorCapId};
        row.m_values = {FixedPoint{0}, FixedPoint{8}, FixedPoint{15}, FixedPoint{4}};
        check(row.Value(cityA) == FixedPoint{8} && row.Value(cityB) == FixedPoint{15} &&
              row.Value(minorCapId) == FixedPoint{4} && row.Value(missingCity) == FixedPoint{-1},
              "CityID lookup returns matching Q8 value or -1");

        // Test full DoTurnActivate (0x2117120) and DoKnapsackAssignments (0x21178e0) with live operations.
        {
            // Configure rules for 2 governors (0: domestic, 1: city-state capable) and 2 promotions.
            rules.governors[0].collection_index = 0;
            rules.governors[0].promotions = {0};
            rules.governors[1].collection_index = 1;
            rules.governors[1].city_state = true;
            rules.governors[1].promotions = {0, 1};
            rules.promotions.resize(2);
            rules.promotions[0].base = true;
            rules.promotions[1].base = false;
            rules.promotions[1].prerequisites = {0};
            defs.clear();
            for (const auto& r : rules.governors) defs.push_back(std::make_unique<Definition::Governor>(r));
            promotions.push_back(std::make_unique<Definition::GovernorPromotion>());
            governors.Uninitialize();
            governors.Initialize(&slot);

            // Set up own cities and an alive minor player with a capital (plus a second minor with no capital).
            Simulation::Test::ConstructionFixture cityWorld(101u);
            Simulation::CityTransfer::World transferWorld{cityWorld.cities, nullptr};
            auto& ownCities = cityWorld.cities.players[id];
            auto* cA = ownCities.AddAt(101u, cityWorld.grants.State(id).religion);
            cA->key = {id, 101u};
            cA->identity.owner = id;
            auto* cB = ownCities.AddAt(102u, cityWorld.grants.State(id).religion);
            cB->key = {id, 102u};
            cB->identity.owner = id;
            Simulation::CityTransfer::Player ownerTransfer{transferWorld, id};
            Simulation::CityTransfer::Roster ownerRoster{ownerTransfer};
            owner.roster = &ownerRoster;

            const int minorA = 4;
            const int minorB = 5;
            game.ManagerInitializePlayer(minorA, 1);
            game.ManagerInitializePlayer(minorB, 1);
            auto& minorPlayerA = game.players.at(minorA);
            auto& minorPlayerB = game.players.at(minorB);
            auto& minorCitiesA = cityWorld.cities.players[minorA];
            auto* mCap = minorCitiesA.AddAt(201u, cityWorld.grants.State(minorA).religion);
            mCap->key = {minorA, 201u};
            mCap->original_capital = true;
            mCap->identity.capital = true;
            mCap->identity.city_state = true;
            mCap->identity.owner = minorA;
            (void)cityWorld.cities.players[minorB];
            Simulation::CityTransfer::Player minorATransfer{transferWorld, minorA};
            Simulation::CityTransfer::Player minorBTransfer{transferWorld, minorB};
            Simulation::CityTransfer::Roster minorARoster{minorATransfer};
            Simulation::CityTransfer::Roster minorBRoster{minorBTransfer};
            minorPlayerA.roster = &minorARoster;
            minorPlayerB.roster = &minorBRoster;
            game.lists.minors = {minorB, minorA};

            // Bind governor sites for own cities + minorA capital.
            titles.identity().id = id;
            titles.identity().met.push_back(minorA);
            const Player::CityID minorCap{PlayerTypes{minorA}, 201u};
            std::array<Simulation::Governors::Site, 3> sites{
                Simulation::Governors::Site{101u, cA->identity},
                Simulation::Governors::Site{102u, cB->identity},
                Simulation::Governors::Site{201u, mCap->identity},
            };
            sites[2].can_give_tokens = true;
            titles.cities = sites;

            // Bind PlayerOperations + Messages::Manager.
            GameCore::Player::Operations::Manager opRegistry;
            opRegistry.Initialize();
            struct OpEffects : Simulation::PlayerOperations::Effects {
                int reports = 0;
                void ReportOperation(int, unsigned) override { ++reports; }
                void UpdateEndTurnBlockingState(int) override {}
            } opEffects;
            Simulation::PlayerOperations::Manager opManager{opRegistry, opEffects, id, true, true, false, false};
            opManager.governors = &titles;
            Simulation::Messages::Manager msgManager;
            msgManager.Initialize();
            msgManager.BindPlayerOperations([&](int p) { return p == id ? &opManager : nullptr; });
            game.messages = &msgManager;

            auto& g0 = (*job.m_analyses)[0];
            auto& g1 = (*job.m_analyses)[1];
            auto& p0 = (*job.m_promotionAnalyses)[0];
            auto& p1 = (*job.m_promotionAnalyses)[1];
            const Player::CityID invCity{PlayerTypes{-1}, UINT32_MAX};
            g0.m_cityIds = {invCity, cityA, cityB, minorCap};
            g0.m_values = {FixedPoint{0}, FixedPoint{10}, FixedPoint{6}, FixedPoint{-1}};
            g1.m_cityIds = {invCity, cityA, cityB, minorCap};
            g1.m_values = {FixedPoint{0}, FixedPoint{5}, FixedPoint{12}, FixedPoint{20}};
            p0.m_value = FixedPoint{4};
            p1.m_value = FixedPoint{25};

            // Wrong priority does nothing.
            titles.points = 1;
            governors.DoTurnActivate(Priority{1}, true);
            check(!titles.HasGovernor(0) && !titles.HasGovernor(1), "non-priority-2 activation skips appointment");

            // Priority 2 appoints governor 1 (value 20 > governor 0 value 10) and assigns it to minorCap (value 20).
            governors.DoTurnActivate(Priority{2}, true);
            check(titles.HasGovernor(1) && !titles.HasGovernor(0), "DoTurnActivate appoints highest-value unowned governor");
            check(titles.GetGovernor(1)->GetAssignedCityID() == Simulation::Governors::CityID{minorA, 201u},
                  "DoKnapsackAssignments assigns governor 1 to alive minor capital after skipping capital-less minor");

            // With 0 spare titles (cannot appoint or promote), DoTurnActivate still runs knapsack reassignment!
            g1.m_values = {FixedPoint{0}, FixedPoint{30}, FixedPoint{12}, FixedPoint{5}};
            check(!titles.CanAppoint() && !titles.CanPromote(), "no unspent titles remain");
            governors.DoTurnActivate(Priority{2}, false);
            check(titles.GetGovernor(1)->GetAssignedCityID() == Simulation::Governors::CityID{id, 101u},
                  "DoTurnActivate runs DoKnapsackAssignments even when unable to appoint or promote");

            // Grant another title: governor 1 promotion 1 (value 25 > unowned governor 0 value 10) is chosen!
            titles.points = 2;
            governors.DoTurnActivate(Priority{2}, false);
            check(titles.GetGovernor(1)->HasPromotion(1) && !titles.HasGovernor(0),
                  "DoTurnActivate promotes owned governor when eligible promotion beats unowned governor");

            // Grant another title: promotion 1 is already owned, so unowned governor 0 (value 10) is appointed!
            // Then test displacement: governor 1 is currently in cityA (value 30) and cityB (value 12);
            // set governor 0 value at cityA = 50, cityB = 1 so governor 0 displaces governor 1 in cityA!
            titles.points = 3;
            g0.m_values = {FixedPoint{0}, FixedPoint{50}, FixedPoint{1}, FixedPoint{-1}};
            governors.DoTurnActivate(Priority{2}, false);
            check(titles.HasGovernor(0), "already-owned promotion is skipped and unowned governor 0 is appointed");
            check(titles.GetGovernor(0)->GetAssignedCityID() == Simulation::Governors::CityID{id, 101u} &&
                  titles.GetGovernor(1)->GetAssignedCityID() == Simulation::Governors::CityID{id, 102u},
                  "knapsack displaces existing governor in cityA and reassigns displaced governor to cityB");

            // Human player gate skips activation entirely.
            titles.points = 4;
            g1.m_values = {FixedPoint{0}, FixedPoint{0}, FixedPoint{0}, FixedPoint{100}};
            game.config.EditPlayerConfiguration(id).SetAsHuman();
            governors.DoTurnActivate(Priority{2}, true);
            check(titles.GetGovernor(1)->GetAssignedCityID() == Simulation::Governors::CityID{id, 102u},
                  "human player skips governor AI activation");
            game.config.EditPlayerConfiguration(id).SetAsAI();

            // Clean up temporary bindings before restoring original test flow.
            game.messages = nullptr;
            msgManager.Uninitialize();
            owner.roster = nullptr;
            minorPlayerA.roster = nullptr;
            minorPlayerB.roster = nullptr;
            game.lists.minors.clear();
            game.UninitializePlayerInstance(minorA);
            game.UninitializePlayerInstance(minorB);
            titles.cities = {};
            titles.identity().met.clear();
            titles.Reset();
            titles.points = 1;
            rules.governors[0].promotions.clear();
            rules.governors[1].promotions = {0};
            rules.governors[1].city_state = false;
            rules.promotions.resize(1);
            defs.clear();
            for (const auto& r : rules.governors) defs.push_back(std::make_unique<Definition::Governor>(r));
            promotions.clear();
            promotions.push_back(std::make_unique<Definition::GovernorPromotion>());
            governors.Uninitialize();
            governors.Initialize(&slot);
            (*job.m_promotionAnalyses)[0].m_value = FixedPoint{17};
        }
        auto& restoredPromotion = (*job.m_promotionAnalyses)[0];
        titles.Add()->type = 1;
        check(governors.BestGovernorValue() == FixedPoint{17}, "owned governor uses eligible promotions");
        restoredPromotion.m_value = FixedPoint{-1};
        check(governors.BestGovernorValue() == FixedPoint{0}, "owned governor no longer contributes city value");
        governors.Uninitialize();
        check(!governors.boundTo(owner) && governors.m_syncArchive.GetID() == UINT32_MAX &&
              !signals.start_new_turn.GetSubscriptionCount() && !signals.off_turn_processing.GetSubscriptionCount() &&
              !signals.received_new_contract.GetSubscriptionCount(), "shutdown detaches all three listeners");
        owner.grand_strategic_ai = nullptr;
        owner.culture_ai = nullptr;
        owner.m_pkDiplomaticAi = nullptr;
        owner.InitializeAiSystems();
        check(governors.boundTo(owner) && !owner.owned_governors_ai, "rebind the registered component");
        game.UninitializePlayerInstance(id);
        check(!owner.player_signals && !governors.boundTo(owner) && governors.m_syncArchive.GetID() == UINT32_MAX,
              "player shutdown releases Governors before destroying its signals");
        game.UninitializePlayerManager();
        promotions.clear();
        defs.clear();
    }
};

bool GovernorJobUpdated(Player::Instance& owner) {
    auto* governors = Governors::Find(owner);
    if (!governors || !governors->boundTo(owner)) throw std::runtime_error("missing player governor AI");
    return GovernorsTest::Updated(*governors);
}

void TestGovernorScheduler(Player::Instance& player, GlobalAi& ai) { GovernorsTest::Run(player, ai); }

} // namespace GameCore::AI

#include "GameCore/AI/Governors.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Player/Governors.hpp"

// XP2 test 0x2116bb0 Governors::Get
// XP2 test 0x2116be0 Governors::Get
// XP2 test 0x2116c00 Governors::Get
// XP2 test 0x2116c20 Governors::Edit
// XP2 test 0x2116c70 Governors::Edit
// XP2 test 0x2117660 Governors::LogGovernorAnalysis
// XP2 test 0x21178e0 Governors::DoKnapsackAssignments
// XP2 test 0x2117eb0 Governors::BestGovernorValue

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
        GameCore::XP2::Game::Instance components{context, [](Group, std::string_view name) -> Factory {
            if (name == "AIGovernors") return {};
            if (name == "Governors") return [] { return std::make_unique<GameCore::Player::Governors>(); };
            return [] { return std::make_unique<Component>(); };
        }};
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
        auto& job = governors.m_governorAnalyzer;
        auto& signals = owner.GetSignals();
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

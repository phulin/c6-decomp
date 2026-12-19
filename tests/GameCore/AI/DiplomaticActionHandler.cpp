#include "GameCore/AI/DiplomaticActionHandler.hpp"

// XP2 test 0x2084330 DiplomaticActionHandler::toString

#include "BehaviorTreeGame.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"

#include <stdexcept>
#include <utility>

namespace GameCore::AI {

struct DiplomaticActionHandlerTest {
    static void setValues(DiplomaticActionHandler& h, FixedPoint alliance, FixedPoint war, FixedPoint penalties) {
        h.m_allianceValue = alliance;
        h.m_warValue = war;
        h.m_warValuePenalties = penalties;
    }
    static bool hasState(const DiplomaticActionHandler& h, bool init, DiplomaticActionEvaluators* evals,
                         PlayerTypes owner, PlayerTypes opponent) {
        return h.m_isInitialized == init && h.m_evaluators == evals &&
               h.m_owner == owner && h.m_opponent == opponent;
    }
};

struct DiplomaticActionEvaluatorsTest {
    static void bind(DiplomaticActionEvaluators& e, unsigned index,
                     std::function<bool(const Player::Instance&, const Player::Instance&, bool)> ready,
                     std::function<void(Player::Instance&, const Player::Instance&)> prepare,
                     std::function<void(Player::Instance&, const Player::Instance&)> take) {
        e.m_isReadies[index] = std::move(ready);
        e.m_prepareActions[index] = std::move(prepare);
        e.m_takeActions[index] = std::move(take);
    }
};

} // namespace GameCore::AI

void TestDiplomaticActionHandler() {
    using namespace GameCore;
    using namespace GameCore::AI;
    namespace def = GameCore::Definition;

    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };

    Simulation::Test::DefinitionContext context;
    auto& repo = *(context.context.m_pkDefinitions = std::make_unique<def::Repository>());
    auto& actions = const_cast<def::DiplomaticActionCollection&>(repo.GetDiplomaticActionDefinitions());
    for (const char* name : {"DIPLOACTION_DENOUNCE", "DIPLOACTION_OPEN_BORDERS"}) {
        auto row = std::make_unique<def::DiplomaticAction>();
        row->SetDatabaseRowId(1 + static_cast<int>(actions.size()));
        row->SetCollectionIndex(static_cast<unsigned>(actions.size()));
        row->SetDiplomaticActionType(name);
        actions.push_back(std::move(row));
    }

    GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    global.Initialize();
    auto& evaluators = global.GetDiplomaticActionEvaluators();

    auto& game = context.game;
    auto bindPlayer = [&](int id) -> Player::Instance& {
        context.config.slots[id].level = Simulation::Initialization::major;
        context.config.slots[id].SetAsAI();
        game.turn_state(id).valid = true;
        game.turn_state(id).alive = true;
        game.player_to_index[id] = id;
        auto& p = game.players[id];
        p.id = id;
        p.game = &game;
        p.ever_alive = true;
        return p;
    };
    auto& owner = bindPlayer(0);
    auto& opponent = bindPlayer(1);

    Diplomatic diplo;
    owner.m_pkDiplomaticAi = &diplo;
    diplo.Initialize(&owner);

    constexpr DiplomaticActions denounce{0};
    constexpr DiplomaticActions openBorders{1};

    int readyCalls = 0;
    bool lastPrep = false;
    bool readyResult = true;
    int prepareCalls = 0;
    int takeCalls = 0;
    const Player::Instance* seenA = nullptr;
    const Player::Instance* seenB = nullptr;

    DiplomaticActionEvaluatorsTest::bind(
        evaluators, 0,
        [&](const Player::Instance& a, const Player::Instance& b, bool prep) {
            ++readyCalls;
            seenA = &a;
            seenB = &b;
            lastPrep = prep;
            return readyResult;
        },
        [&](Player::Instance& a, const Player::Instance& b) {
            ++prepareCalls;
            seenA = &a;
            seenB = &b;
        },
        [&](Player::Instance& a, const Player::Instance& b) {
            ++takeCalls;
            seenA = &a;
            seenB = &b;
        });

    // 1. Uninitialized handler gates IsReady, PrepareForAction, and TakeAction.
    DiplomaticActionHandler handler;
    check(!handler.IsInitialized(), "default handler is uninitialized");
    check(!handler.IsReady(denounce, true) && readyCalls == 0,
          "uninitialized handler IsReady returns false without invoking evaluator");
    handler.PrepareForAction(denounce);
    handler.TakeAction(denounce);
    check(prepareCalls == 0 && takeCalls == 0,
          "uninitialized handler PrepareForAction and TakeAction are no-ops");

    // 2. Initialized handler checks partner closed flag then delegates to evaluators.
    handler.Initialize(PlayerTypes{0}, PlayerTypes{1});
    check(handler.IsReady(denounce, true) && readyCalls == 1 && lastPrep &&
          seenA == &owner && seenB == &opponent,
          "initialized handler IsReady forwards owner, opponent, and isPrepped");

    readyResult = false;
    check(!handler.IsReady(denounce, false) && readyCalls == 2 && !lastPrep,
          "initialized handler IsReady propagates false result");

    readyResult = true;
    diplo.ChangePartnerActionClosed(PlayerTypes{1}, denounce, true);
    check(!handler.IsReady(denounce, true) && readyCalls == 2,
          "closed partner action short-circuits IsReady without invoking evaluator");
    diplo.ChangePartnerActionClosed(PlayerTypes{1}, denounce, false);
    check(handler.IsReady(denounce, false) && readyCalls == 3,
          "reopened partner action delegates to evaluator again");

    seenA = nullptr;
    seenB = nullptr;
    handler.PrepareForAction(denounce);
    check(prepareCalls == 1 && seenA == &owner && seenB == &opponent,
          "PrepareForAction forwards owner and opponent to evaluators");

    seenA = nullptr;
    seenB = nullptr;
    handler.TakeAction(denounce);
    check(takeCalls == 1 && seenA == &owner && seenB == &opponent,
          "TakeAction forwards owner and opponent to evaluators");

    // Unbound / sentinel action delegates cleanly without error.
    check(!handler.IsReady(DiplomaticActions{-1}, false), "sentinel action is not ready");
    handler.PrepareForAction(DiplomaticActions{-1});
    handler.TakeAction(DiplomaticActions{-1});
    check(prepareCalls == 1 && takeCalls == 1, "sentinel action leaves callbacks untouched");

    // 3. Move constructor and move assignment (swap semantics matching XP2 0x20858e0 / 0x2085990).
    handler.ChangeDesirability(denounce, FixedPoint{14});
    handler.ChangeCost(openBorders, FixedPoint{-25});
    DiplomaticActionHandlerTest::setValues(handler, FixedPoint{7}, FixedPoint{19}, FixedPoint{3});

    DiplomaticActionHandler moved(std::move(handler));
    check(DiplomaticActionHandlerTest::hasState(moved, true, &evaluators, PlayerTypes{0}, PlayerTypes{1}) &&
          moved.GetAllianceValue() == FixedPoint{7} && moved.GetWarValue() == FixedPoint{19} &&
          moved.GetWarCost() == FixedPoint{3} &&
          moved.Desirability(denounce, nullptr, nullptr, DealDirection{0}) == FixedPoint{14} &&
          moved.Cost(openBorders, nullptr, nullptr, DealDirection{0}) == FixedPoint{975},
          "move constructor transfers all scalar and vector state");
    check(DiplomaticActionHandlerTest::hasState(handler, false, nullptr, PlayerTypes{-1}, PlayerTypes{-1}) &&
          !handler.IsInitialized(),
          "moved-from handler resets to default uninitialized state");

    DiplomaticActionHandler assigned;
    DiplomaticActionHandlerTest::setValues(assigned, FixedPoint{1}, FixedPoint{2}, FixedPoint{4});
    assigned = std::move(moved);
    check(DiplomaticActionHandlerTest::hasState(assigned, true, &evaluators, PlayerTypes{0}, PlayerTypes{1}) &&
          assigned.GetAllianceValue() == FixedPoint{7} && assigned.GetWarValue() == FixedPoint{19} &&
          assigned.GetWarCost() == FixedPoint{3} &&
          moved.GetAllianceValue() == FixedPoint{1} && moved.GetWarValue() == FixedPoint{2} &&
          moved.GetWarCost() == FixedPoint{4} && !moved.IsInitialized(),
          "move assignment swaps all fields with rhs");

    diplo.Uninitialize();
    global.Uninitialize();
}

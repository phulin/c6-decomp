#include "Simulation/Religion/Types.hpp"
#include "GameCore/AI/DiplomaticActionEvaluators.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include "BehaviorTreeGame.hpp"
#include "Database/Sqlite.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Processor.hpp"

#include <stdexcept>
#include <utility>

namespace GameCore::AI {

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

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

void TestDiplomaticActionEvaluators() {
    using namespace GameCore::AI;
    using GameCore::FixedPoint;
    using GameCore::PlayerTypes;
    namespace def = GameCore::Definition;
    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };
    sqlite3* raw{};
    check(!sqlite3_open(":memory:", &raw), "open diplomatic action list database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    check(!sqlite3_exec(raw, R"(
        CREATE TABLE Leaders(LeaderType, InheritFrom);
        CREATE TABLE LeaderTraits(LeaderType, TraitType);
        CREATE TABLE CivilizationTraits(CivilizationType, TraitType);
        CREATE TABLE AgendaTraits(AgendaType, TraitType);
        CREATE TABLE Difficulties(DifficultyType);
        CREATE TABLE AllowedMoves(AllowedMoveType TEXT PRIMARY KEY);
        CREATE TABLE DiplomaticActions(DiplomaticActionType);
        CREATE TABLE AiLists(ListType, LeaderType, System, MinDifficulty, MaxDifficulty, AgendaType);
        CREATE TABLE AiFavoredItems(ListType, Item, Favored BOOLEAN, Value, StringVal, TooltipString);
        INSERT INTO Leaders VALUES ('MINOR',NULL);
        INSERT INTO LeaderTraits VALUES ('MINOR','MINOR_TRAIT');
        INSERT INTO DiplomaticActions(rowid,DiplomaticActionType) VALUES
            (12,'DIPLOACTION_DENOUNCE'),(18,'DIPLOACTION_KEEP_PROMISE_DONT_SPY');
        INSERT INTO AiLists VALUES ('Prefs','MINOR_TRAIT','DiplomaticActions',NULL,NULL,NULL);
        INSERT INTO AiFavoredItems VALUES
            ('Prefs','DIPLOACTION_DENOUNCE',0,99,NULL,NULL),
            ('Prefs','DIPLOACTION_KEEP_PROMISE_DONT_SPY',1,-99,NULL,NULL);
    )", nullptr, nullptr, nullptr), "seed diplomatic action lists");
    Simulation::Test::DefinitionContext context;
    context.context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    auto& repo = *(context.context.m_pkDefinitions = std::make_unique<def::Repository>());
    GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    auto& actions = const_cast<def::DiplomaticActionCollection&>(repo.GetDiplomaticActionDefinitions());
    for (const char* name : {"DIPLOACTION_RENEW_ALLIANCE", "DIPLOACTION_DENOUNCE", "DIPLOACTION_JOINT_WAR",
                             "DIPLOACTION_PROPOSE_PEACE_DEAL", "DIPLOACTION_THIRD_PARTY_WAR",
                             "DIPLOACTION_ALLIANCE_RESEARCH", "DIPLOACTION_VIEW_DEMAND_TRIBUTE",
                             "DIPLOACTION_KEEP_PROMISE_DONT_SPY", "DIPLOACTION_KEEP_PROMISE_DONT_CONVERT",
                             "DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS",
                             "DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR"}) {
        auto row = std::make_unique<def::DiplomaticAction>();
        row->SetDatabaseRowId(11 + actions.size());
        row->SetCollectionIndex(actions.size());
        row->SetDiplomaticActionType(name);
        actions.push_back(std::move(row));
    }

    auto& owner = context.game.players[0];
    auto& other = context.game.players[1];
    owner.id = 0;
    owner.game = &context.game;
    owner.ever_alive = true;
    other.id = 1;
    other.game = &context.game;
    context.config.slots[0].level = Simulation::Religion::minor_level;
    context.config.slots[0].SetAsAI();
    context.config.slots[1].level = Simulation::Initialization::major;
    auto minor = std::make_unique<def::CivilizationLevel>();
    minor->m_CivilizationLevelTypeHash = context.config.slots[0].level;
    auto major = std::make_unique<def::CivilizationLevel>();
    major->m_CivilizationLevelTypeHash = context.config.slots[1].level;
    auto aware = std::make_unique<def::DiplomaticState>();
    aware->SetStateType("DIPLO_STATE_AWARE");
    aware->SetCollectionIndex(0);
    def::DiplomaticStartState start;
    start.SetOpponentCivLevelReference(major.get());
    start.SetDiplomaticStateReference(aware.get());
    minor->m_DiplomaticStartCollection.push_back(&start);
    auto& levels = const_cast<def::CivilizationLevelCollection&>(repo.GetCivilizationLevelDefinitions());
    levels.push_back(std::move(major));
    levels.push_back(std::move(minor));
    const_cast<def::DiplomaticStateCollection&>(repo.GetDiplomaticStateDefinitions()).push_back(std::move(aware));

    const auto seed = context.gameplay.GetSeed();
    const auto draws = context.gameplay.GetCallCount();
    global.Initialize();
    auto& registry = global.GetDiplomaticActionEvaluators();
    constexpr DiplomaticActions denounce{1}, spy{7}, none{-1};
    constexpr PlayerTypes opponent{1};
    check(global.indices.diplomacy.DIPLOACTION_DENOUNCE == denounce && global.indices.diplomacy.DIPLOACTION_VIEW_DEMAND == DiplomaticActions{6} &&
          global.indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY == none, "diplomatic name resolution");
    check(registry.MustReevaluate(DiplomaticActions{2}) && registry.MustReevaluate(DiplomaticActions{4}) &&
          !registry.MustReevaluate(denounce), "only registered deal reevaluations");
    int extra = -3;
    unsigned second = 42;
    for (int i : {-1, 0, 3, 5, 11}) {
        const DiplomaticActions action{i};
        check(!registry.MustReevaluate(action) && !registry.Cost(action, owner, other, nullptr).raw &&
              !registry.Desirability(action, owner, other, nullptr).raw &&
              !registry.EvaluateDeal(action, owner, other, extra, second, DealDirection{0}).raw,
              "sentinel, out of range, unbound and unresolved alliance slots");
    }
    Diplomatic diplo;
    diplo.Initialize(&owner);
    auto& list = diplo.EditDiplomaticPreferences();
    check(list.size() == actions.size() && diplo.GetDiplomaticStateIndex(opponent) == 0 &&
          diplo.GetActionDesirability(none) == DiplomaticPreference::NEUTRAL &&
          diplo.GetPartnerActionPreference(opponent, none) == DiplomaticPreference::DISFAVORED,
          "leaderless action defaults and distinct sentinel handling");
    check(registry.Cost(denounce, owner, other, &diplo) == FixedPoint{10} &&
          registry.Cost(DiplomaticActions{6}, owner, other, &diplo) == FixedPoint{10} &&
          !registry.Desirability(denounce, owner, other, &diplo).raw &&
          !registry.EvaluateDeal(denounce, owner, other, extra, second, DealDirection{0}).raw &&
          extra == -3 && second == 42, "default evaluator dispatch leaves deal fields unchanged");
    list[1] = 3;
    check(!registry.Cost(denounce, owner, other, &diplo).raw, "favored positive cost suppressed");
    list[1] = -4;
    check(registry.Cost(denounce, owner, other, &diplo) == FixedPoint{20}, "disfavored positive cost doubled");

    diplo.ChangePartnerActionWorth(opponent, spy, FixedPoint::FromRaw(-17));
    diplo.ChangePartnerActionWorth(opponent, none, FixedPoint{1});
    check(DiploActions::GetActionWorth(owner, other, &diplo, spy).raw == -17 &&
          !diplo.GetPartnerActionWorth(opponent, none).raw && !diplo.GetPartnerActionWorth(PlayerTypes{2}, spy).raw &&
          !diplo.GetPartnerActionWorth(opponent, denounce).raw, "partner worth is per opponent and action");
    diplo.SetPartnerActionPreference(opponent, spy, DiplomaticPreference::DISFAVORED);
    diplo.SetPartnerActionPreference(opponent, spy, DiplomaticPreference::DISFAVORED);
    diplo.SetPartnerActionPreference(opponent, spy, DiplomaticPreference::NEUTRAL);
    diplo.AdjustTrustValue(opponent, FixedPoint{10});
    check(diplo.GetPartnerActionPreference(opponent, spy) == DiplomaticPreference::DISFAVORED &&
          !registry.Cost(spy, owner, other, &diplo).raw, "one neutral step preserves negative partner preference");
    list[7] = 1;
    check(registry.Cost(spy, owner, other, &diplo).raw == -4000, "general preference wins and doubles negative cost");
    list[7] = 0;
    diplo.SetPartnerActionPreference(opponent, spy, DiplomaticPreference::NEUTRAL);
    for (int i = 7; i < 11; ++i) {
        check(registry.Cost(DiplomaticActions{i}, owner, other, &diplo).raw == -2000 &&
              !registry.Desirability(DiplomaticActions{i}, owner, other, &diplo).raw,
              "promise costs scale trust through truncated Q8 0.02");
    }
    diplo.AdjustTrustValue(opponent, FixedPoint{-110});
    check(registry.Cost(spy, owner, other, &diplo) == FixedPoint{40}, "negative trust clamped at major scale");
    auto wrap = FixedPoint::FromRaw(INT32_MIN);
    wrap -= FixedPoint::FromRaw(1);
    check(wrap.raw == INT32_MAX, "fixed point subtraction wraps");
    global.GetDiploActionHandler().ExecuteLeaderQuery(list, "MINOR", GameCore::CivilizationTypes{-1},
                                                     GameCore::HandicapTypes{0});
    check(list.size() == actions.size() && list[1] == -1 && list[7] == 1 && !list[2],
          "leader preference query translates row IDs and uses Favored instead of Value");

    // Direct tests for DiplomaticActionEvaluators::IsReady, PrepareForAction, TakeAction.
    {
        int readyCalls = 0, prepareCalls = 0, takeCalls = 0;
        bool lastPrep = false, returnReady = true;
        const GameCore::Player::Instance* seenA = nullptr;
        const GameCore::Player::Instance* seenB = nullptr;
        DiplomaticActionEvaluatorsTest::bind(
            registry, 1,
            [&](const GameCore::Player::Instance& a, const GameCore::Player::Instance& b, bool isPrep) {
                ++readyCalls;
                seenA = &a;
                seenB = &b;
                lastPrep = isPrep;
                return returnReady;
            },
            [&](GameCore::Player::Instance& a, const GameCore::Player::Instance& b) {
                ++prepareCalls;
                seenA = &a;
                seenB = &b;
            },
            [&](GameCore::Player::Instance& a, const GameCore::Player::Instance& b) {
                ++takeCalls;
                seenA = &a;
                seenB = &b;
            });
        // Sentinel, out-of-range, and unbound slots return false / no-op.
        for (int i : {-1, 0, 11}) {
            const DiplomaticActions a{i};
            check(!registry.IsReady(a, owner, other, true), "sentinel/out-of-range/unbound IsReady returns false");
            registry.PrepareForAction(a, owner, other);
            registry.TakeAction(a, owner, other);
        }
        check(readyCalls == 0 && prepareCalls == 0 && takeCalls == 0,
              "sentinel/out-of-range/unbound dispatch never invokes callbacks");
        check(registry.IsReady(denounce, owner, other, true) && readyCalls == 1 && lastPrep &&
              seenA == &owner && seenB == &other,
              "IsReady forwards arguments and returns true");
        returnReady = false;
        check(!registry.IsReady(denounce, owner, other, false) && readyCalls == 2 && !lastPrep,
              "IsReady forwards false isPrep and returns false");
        seenA = nullptr;
        seenB = nullptr;
        registry.PrepareForAction(denounce, owner, other);
        check(prepareCalls == 1 && seenA == &owner && seenB == &other,
              "PrepareForAction invokes bound callback with owner and opponent");
        seenA = nullptr;
        seenB = nullptr;
        registry.TakeAction(denounce, owner, other);
        check(takeCalls == 1 && seenA == &owner && seenB == &other,
              "TakeAction invokes bound callback with owner and opponent");
    }

    // Direct tests for DiploActions::GetActionCost and GetActionWorth on matching state actions
    // (including economic gold cost scaling, PURCHASE_DIVISOR rounding, YIELD_GOLD normalization,
    // preference clamping, and partner action worth accumulation).
    {
        auto goldYield = std::make_unique<def::Yield>();
        goldYield->SetCollectionIndex(0);
        goldYield->SetYieldType("YIELD_GOLD");
        goldYield->SetDefaultValue(0.5f);
        const_cast<def::YieldCollection&>(repo.GetYieldDefinitions()).push_back(std::move(goldYield));

        auto speedRow = std::make_unique<def::GameSpeed>();
        speedRow->collection_index = 0;
        speedRow->hash = context.config.speed;
        speedRow->cost_multiplier = 150;
        const_cast<def::GameSpeedCollection&>(repo.GetGameSpeedDefinitions()).push_back(std::move(speedRow));

        GameCore::Game::GlobalParameters params(nullptr);
        const auto* prevParams = GameCore::Context::Globals::ms_pkParameters;
        GameCore::Context::Globals::ms_pkParameters = &params;

        auto* denounceAction = const_cast<def::DiplomaticAction*>(actions.At(1));
        denounceAction->SetCost(29); // 29 * 150% = 43.5 -> 43 -> rounded down mod 5 = 40; * 0.5 gold = 20

        auto* awareState = const_cast<def::DiplomaticState*>(repo.GetDiplomaticStateDefinitions().At(0));
        def::DiplomaticStateAction nullRefRow;
        def::DiplomaticStateAction otherRow;
        otherRow.SetDiplomaticActionReference(actions.At(2));
        otherRow.SetCost(999);
        otherRow.SetWorth(999);
        def::DiplomaticStateAction matchingRow;
        matchingRow.SetDiplomaticActionReference(denounceAction);
        matchingRow.SetCost(30);
        matchingRow.SetWorth(35);
        awareState->m_ValidActions.push_back(nullptr);
        awareState->m_ValidActions.push_back(&nullRefRow);
        awareState->m_ValidActions.push_back(&otherRow);
        awareState->m_ValidActions.push_back(&matchingRow);

        // Negative state returns 10000 for both Cost and Worth.
        GameCore::Player::Instance unmet{};
        unmet.id = 2;
        check(DiploActions::GetActionCost(owner, unmet, &diplo, denounce) == FixedPoint{10000} &&
              DiploActions::GetActionWorth(owner, unmet, &diplo, denounce) == FixedPoint{10000},
              "negative diplomatic state returns 10000 for cost and worth");

        // Positive cost (30), positive worth (35), positive normalized gold (20), partner worth (+5).
        diplo.ChangePartnerActionWorth(opponent, denounce, FixedPoint{5});
        list[1] = 0;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{10} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{20},
              "neutral cost and worth deduct normalized game-speed-adjusted gold and add partner worth");
        list[1] = 1;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{0} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{40},
              "favored suppresses positive cost and positive gold deduction while keeping positive worth");
        list[1] = -1;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{10} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{-15},
              "disfavored keeps positive cost and gold deduction while suppressing positive worth");

        // Negative state cost (-12) and negative state worth (-15), same normalized gold (+20), partner worth (+5).
        matchingRow.SetCost(-12);
        matchingRow.SetWorth(-15);
        list[1] = 0;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{-32} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{-30},
              "neutral negative cost and worth");
        list[1] = 1;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{-12} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{5},
              "favored retains negative cost and suppresses negative worth and positive gold");
        list[1] = -1;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{-20} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{-30},
              "disfavored suppresses negative cost and retains negative worth and gold deduction");

        // Fractional normalized gold: cost 25 at 150% -> 37 -> rounded mod 5 = 35 -> * 0.5 = 17.5.
        denounceAction->SetCost(25);
        matchingRow.SetCost(30);
        matchingRow.SetWorth(30);
        list[1] = 0;
        check(DiploActions::GetActionCost(owner, other, &diplo, denounce) == FixedPoint{12.5f} &&
              DiploActions::GetActionWorth(owner, other, &diplo, denounce) == FixedPoint{17.5f},
              "PURCHASE_DIVISOR rounds scaled gold cost before fractional yield normalization");

        awareState->SetValidActions({});
        GameCore::Context::Globals::ms_pkParameters = prevParams;
    }

    diplo.Uninitialize();
    registry.Uninitialize();
    check(!registry.MustReevaluate(DiplomaticActions{2}), "deal flags cleared on evaluator shutdown");
    registry.Initialize();
    check(registry.MustReevaluate(DiplomaticActions{2}), "deal flags restored on registry reuse");
    global.Uninitialize();
    check(global.indices.diplomacy.DIPLOACTION_DENOUNCE == none && context.gameplay.GetSeed() == seed &&
          context.gameplay.GetCallCount() == draws, "registry lifetime clears indices and consumes no gameplay RNG");
}

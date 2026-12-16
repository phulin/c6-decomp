#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "Serialization/DiplomaticStream.hpp"
#include "Serialization/MessageStream.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace {
using namespace GameCore;
using namespace GameCore::AI;
namespace init = Simulation::Initialization;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

Player::Instance& bind(init::Initializer& game, Diplomatic& ai, int id, unsigned level) {
    game.config.slots[id].level = level;
    game.turn_state(id).valid = true;
    game.player_to_index[id] = id;
    auto& player = game.players[id];
    player.game = &game;
    player.id = id;
    player.ever_alive = true;
    player.m_pkDiplomaticAi = &ai;
    return player;
}

void synthetic(Simulation::Test::DefinitionContext& fixture) {
    fixture.context.m_pkDefinitions = std::make_unique<Definition::Repository>();
    auto row = std::make_unique<Definition::DiplomaticAction>();
    row->SetCollectionIndex(0);
    row->SetDiplomaticActionType("DIPLOACTION_DENOUNCE");
    const_cast<Definition::DiplomaticActionCollection&>(Definitions::GetDiplomaticActionDefinitions()).push_back(std::move(row));
    auto& game = fixture.game;
    Control::Manager control;
    Diplomatic ai;
    auto& player = bind(game, ai, 17, Simulation::Religion::minor_level);
    player.ai_control = &control;
    control.players = game.player_view.storage;
    control.initialized = true;
    ai.Initialize(&player);
    ValueManager values{};
    const auto encode = [&] {
        std::ostringstream bytes;
        Serialization::OStream output{bytes, values, {}};
        output << ai;
        return bytes.str();
    };
    const auto decode = [&](const std::string& data) {
        std::istringstream bytes(data);
        Serialization::IStream input{bytes, values, {}};
        input >> ai;
        check(bytes.peek() == EOF, "diplomatic component boundary");
    };
    constexpr PlayerTypes other{3};
    constexpr DiplomaticActions action{0};
    const auto empty = encode();
    ai.TrackTradedFavor(41);
    ai.TrackTradedFavor(-13);
    ai.AdjustDiplomaticScore(FixedPoint{8}, other, DiplomaticVisibilityTypes{2});
    ai.AdjustTrustValue(other, FixedPoint::FromRaw(-291));
    ai.ChangePartnerActionClosed(other, action, true);
    ai.ChangePartnerActionClosed(other, DiplomaticActions{-1}, false);
    ai.SetPartnerActionPreference(other, action, DiplomaticPreference::DISFAVORED);
    ai.ChangePartnerActionWorth(other, action, FixedPoint::FromRaw(771));
    ai.SetExcludedItem(3, 7, 9);
    auto& handler = ai.EditDiploActionEvaluators()[3];
    handler.Initialize(PlayerTypes{17}, other);
    auto full = encode();
    // A v5 initialized handler writes two one-element hash arrays. The
    // original handle count follows the trust row at offset 7058 + 24.
    std::ostringstream pending;
    for (unsigned word : {1u, 1u, 17u, 123u}) Simulation::MessageStream::Write(pending, word);
    full.replace(7082, 4, pending.str());
    auto contract = std::make_unique<Control::DiplomaticActionContract>();
    contract->editId() = 123;
    contract->editPlayer() = PlayerTypes{17};
    contract->instance = &player;
    Control::Handle keep;
    keep.Subscribe(contract.release());
    control.DirectlyAddContract(keep.get());
    for (int i = 0; i < 2; ++i) {
        decode(empty);
        check(!ai.GetFavorTradedThisTurn() && !ai.GetPartnerActionClosed(other, action) &&
              !ai.GetDiploActionEvaluators()[3].IsInitialized() && !ai.IsItemExcluded(other, 7, 9) &&
              !ai.GetTrustValue(other).raw && keep->m_numHandles == 1 && encode() == empty,
              "empty reload drops stale contracts and relationship data");
        decode(full);
        check(ai.GetPlayer() == &player && ai.GetFavorTradedThisTurn() == 28 &&
              ai.GetDiplomaticScore(other) == 8 && ai.GetKnownDiplomaticScore(other, DiplomaticVisibilityTypes{1}) == 0 &&
              ai.GetKnownDiplomaticScore(other, DiplomaticVisibilityTypes{2}) == 8 &&
              ai.GetPartnerActionPreference(other, action) == DiplomaticPreference::DISFAVORED &&
              ai.GetPartnerActionWorth(other, action).raw == 771 && ai.GetPartnerActionClosed(other, action) &&
              !ai.GetPartnerActionClosed(other, DiplomaticActions{-1}) && ai.IsItemExcluded(other, 7, 9) &&
              ai.GetTrustValue(other).raw == -291 && ai.GetDiploActionEvaluators()[3].IsInitialized() &&
              keep->m_numHandles == 1 && encode() == full, "nonempty live player fields and deferred contract");
        ai.InitializePostLoad();
        ai.InitializePostLoad();
        check(keep->m_numHandles == 2 && player.GetSignals().start_new_turn.count == 1,
              "post-load contract and subscriptions bind once");
    }
    for (auto offset : {0u, 4u, 16u, 1840u, 1844u, 1848u, 1856u, 4865u, 7086u, unsigned(full.size())}) {
        auto bad = full;
        if (offset == full.size()) bad.pop_back();
        else bad[offset] = char(0xff);
        bool rejected = false;
        try { decode(bad); } catch (const std::exception&) { rejected = true; }
        check(rejected, "bad owner, dimensions, version or truncation");
        if (offset > 4) check(!ai.GetPlayer() && !player.GetSignals().start_new_turn.count &&
                             keep->m_numHandles == 1, "failed load detaches incomplete AI");
        decode(full);
    }
    ai.InitializePostLoad();
    check(keep->m_numHandles == 2, "live contract before slot reuse");
    player.Construct(game, 17);
    check(!ai.GetPlayer() && !player.m_pkDiplomaticAi && keep->m_numHandles == 1 &&
          game.GetSignals().war_declared.Empty(), "slot reconstruction releases diplomatic callbacks and contracts");
    bind(game, ai, 17, Simulation::Religion::minor_level);
    player.ai_control = &control;
    decode(full);
    ai.InitializePostLoad();
    player.Destroy();
    check(!ai.GetPlayer() && !player.m_pkDiplomaticAi && keep->m_numHandles == 1 &&
          game.GetSignals().war_declared.Empty(), "player destruction releases the restored diplomatic state");
    control.Uninitialize();
}

void captured(Simulation::Test::DefinitionContext& fixture, sqlite3* db) {
    fixture.context.Initialize(nullptr, std::make_unique<Database::SQLiteConnection>(db));
    fixture.context.LoadCatalogs();
    fixture.global_ai.Initialize();
    auto& game = fixture.game;
    Diplomatic minor, barb, major;
    auto& city = bind(game, minor, 17, Simulation::Religion::minor_level);
    bind(game, barb, 63, init::barbarian);
    bind(game, major, 0, init::major);
    ValueManager values{};
    Serialization::IStream input{std::cin, values, {}};
    Serialization::OStream output{std::cout, values, {}};
    for (int i = 0; i < 2; ++i) {
        input >> minor >> barb >> major;
        output << minor << barb << major;
        constexpr PlayerTypes opponent{0};
        const auto& handler = minor.GetDiploActionEvaluators()[0];
        check(minor.GetNumMajorsMet() == 14 && minor.GetThreatValue(opponent).raw == 23091 &&
              minor.GetThreatRanking(opponent) == 13 && minor.GetThreatRanking(PlayerTypes{10}) == 1 &&
              minor.GetMinimalForceStrengthToWatch().raw == 28672 && handler.IsInitialized() &&
              handler.GetWarValue().raw == -2559744 && handler.GetWarCost().raw == -923648 &&
              std::string_view(minor.GetDiplomaticState(opponent)) == "DIPLO_STATE_PATRON" &&
              city.GetSignals().start_new_turn.count == 1 && barb.GetDiploActionEvaluators().IsReady() &&
              !barb.GetNumMajorsMet(), "checkpoint 203 live state and evaluator cache");
        // Isolate the restored trigger from the subsequent action valuation,
        // which needs the rest of the world and an initialized military AI.
        // Stock City State Ally and Iron Crown oppose one another on
        // declaring war on a minor. Query after writing the archived state.
        auto& preferences = minor.EditDiplomaticPreferences();
        const auto war_on_minor = Definitions::GetDiplomaticActionDefinitions().FindIndex("DIPLOACTION_DECLARE_WAR_MINOR_CIV");
        check(war_on_minor >= 0 && unsigned(war_on_minor) < preferences.size(), "stock diplomatic preference");
        const auto previous = preferences[war_on_minor];
        minor.AddPlayerAgenda(AgendaTypes{-1});
        check(preferences[war_on_minor] == previous, "null agenda leaves actions unchanged");
        city.InitializeAgenda(Definitions::GetAgendaDefinitions().FindIndex("AGENDA_CITY_STATE_ALLY"));
        check(preferences[war_on_minor] == previous - 1, "agenda dispatch applies the action preference");
        minor.AddPlayerAgenda(AgendaTypes{Definitions::GetAgendaDefinitions().FindIndex("AGENDA_IRON_CROWN")});
        check(preferences[war_on_minor] == previous, "opposite preference restores the original score");
        major.Uninitialize();
        minor.EditDiploActionEvaluators()[0].Uninitialize();
        game.GetSignals().war_declared.Emit(17, 0, 0u, false);
        check(std::string_view(minor.GetDiplomaticState(opponent)) == "DIPLO_STATE_WAR_WITH_MAJOR" &&
              minor.GetDiplomaticStateIndex(opponent) == 14,
              "restored city-state trigger consumes the live event");
    }
    check(std::cin.peek() == EOF, "captured Diplomatic ends before Economic");
    minor.Uninitialize();
    barb.Uninitialize();
}
} // namespace

int main(int argc, char** argv) {
    sqlite3* raw{};
    if (argc == 2) check(!sqlite3_open_v2(argv[1], &raw, 1, nullptr), "open archived gameplay database");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    auto fixture = std::make_unique<Simulation::Test::DefinitionContext>();
    Game::Instance active;
    active.global_ai = &fixture->global_ai;
    Context::Globals::ms_pkCurrentGame = &active;
    if (db) captured(*fixture, raw);
    else synthetic(*fixture);
    check(!fixture->gameplay.calls && !fixture->map.calls, "diplomatic load and trigger consume no RNG");
    Context::Globals::ms_pkCurrentGame = nullptr;
    Context::Globals::ms_pkCurrentContext = nullptr;
}

// XP2 test 0x205d5a0 Diplomatic::Diplomatic
// XP2 test 0x205e370 Diplomatic::~Diplomatic
// XP2 test 0x205e600 Diplomatic::~Diplomatic
// XP2 test 0x20602e0 Diplomatic::LogDiplomaticScores
// XP2 test 0x20605d0 Diplomatic::LogActionScores
// XP2 test 0x20612d0 Diplomatic::ReceiveContract
// XP2 test 0x20617f0 Diplomatic::GetDiplomaticModifiers
// XP2 test 0x2061fb0 Diplomatic::OnDealEnacted
// XP2 test 0x2062020 Diplomatic::OnDealReneged
// XP2 test 0x2062170 Diplomatic::OnDeclaredFriend
// XP2 test 0x2062230 Diplomatic::OnDeclaredFriendEnded
// XP2 test 0x20622b0 Diplomatic::OnAlliance
// XP2 test 0x2062330 Diplomatic::OnAllianceEnded
// XP2 test 0x2062500 Diplomatic::OnPlayerIntroduced
// XP2 test 0x2062510 Diplomatic::OnEmergencyAllianceOffered
// XP2 test 0x2062670 Diplomatic::OnEmergencyAllianceStarted
// XP2 test 0x2062a30 Diplomatic::OnEmergencyAllianceEnded
// XP2 test 0x2062cb0 Diplomatic::WillUseNukesAgainst
// XP2 test 0x2062d80 Diplomatic::MakePromise
// XP2 test 0x2063190 Diplomatic::DealValue
// XP2 test 0x2063230 Diplomatic::ChangeDealValue
// XP2 test 0x2063350 Diplomatic::GetGreatestThreat
// XP2 test 0x20635a0 Diplomatic::GetOpponentThreatRatingOfMe
// XP2 test 0x2063660 Diplomatic::GetOpponentTrustRatingOfMe
// XP2 test 0x20637c0 Diplomatic::ClearExcludedItem
// XP2 test 0x2063960 Diplomatic::DisposeOfCapturedCity
// XP2 test 0x2063bc0 Diplomatic::PostAutoArchiveCreate
// XP2 test 0x2063d50 Diplomatic::ConvertDealActionToDiplomaticAction
// XP2 test 0x2063e00 Diplomatic::GetBestAction
// XP2 test 0x2063f10 Diplomatic::EvaluateDeal
// XP2 test 0x2064fb0 Diplomatic::EvaluateDealItemDesirability
// XP2 test 0x2065630 Diplomatic::GetGoldToBalance
// XP2 test 0x2065eb0 Diplomatic::CanBuildDeal
// XP2 test 0x2067ec0 Diplomatic::TryBuildDeal
// XP2 test 0x2067fd0 Diplomatic::ProcessDeal
// XP2 test 0x20692e0 Diplomatic::ProcessAction
// XP2 test 0x2069740 Diplomatic::ProcessActionResult

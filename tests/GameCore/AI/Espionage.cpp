#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "BehaviorTreeGame.hpp"
#include "DefinitionContext.hpp"

#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/PlayerID.hpp"
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <utility>

// XP2 test 0x20b1dd0 Espionage::GetBestOpFor
// XP2 test 0x20b2c70 Espionage::DoOffTurn

namespace {
void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
}

void CheckEspionageAI(Simulation::Initialization::Initializer& game, GameCore::City::Instance& city,
                      GameCore::Rules::Espionage::Shared::Instance& world, const std::function<void()>& resolve,
                      bool detected) {
    using namespace GameCore;
    using Act = AI::EspionageAct;
    using Op = UnitOperationTypes;
    Simulation::Test::DefinitionContext context(game);
    auto& repo = *(context.context.m_pkDefinitions = std::make_unique<Definition::Repository>());
    auto& rows = const_cast<Definition::UnitOperationCollection&>(repo.GetUnitOperationDefinitions());
    AI::GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    using Priority = AI::Control::ControlPriority;
    AI::Espionage fresh;
    const auto& fields = fresh.GetAutoArchive().variables;
    check(fields.size() == 7 && fields[0].name == "m_priority" &&
          *static_cast<const Priority*>(fields[0].value) == Priority{2} &&
          fields[1].name == "m_analyses" && fields[2].name == "m_citySpyMemoryCityId" &&
          fields[3].name == "m_citySpyMemoryCaptures" && fields[4].name == "m_citySpyMemoryTurn" &&
          fields[5].name == "m_spyMissionsAgainstMe" && fields[6].name == "m_doneOffTurn" &&
          !*static_cast<const bool*>(fields[6].value), "constructor archive order and defaults");
    check(fresh.GetMostUsedSpyMission() == Op{-1} &&
          AI::Espionage::GetUnitOperationType(Act::LISTENING_POST) == Op{-1},
          "uninitialized counts and missing definitions");
    for (auto act : {Act::NO_ESPIONAGE, Act::NUM_ESPIONAGE_ACTIONS})
        check(AI::Espionage::GetUnitOperationType(act) == Op{-1} &&
              AI::Espionage::GetUnitOperationOperationType(act) == Op{-1}, "invalid action");

    // Collection order in the operation fixture differs from EspionageAct order.
    for (unsigned i = 0; i < world.types().definitions.size(); ++i)
        rows.push_back(std::make_unique<Definition::UnitOperation>(*world.types().definitions.At(i)));
    constexpr int indices[]{2, 1, 5, 9, 3, 4, 10, 8, 11, 12, 13};
    for (int i = 0; i < 11; ++i)
        check(AI::Espionage::GetUnitOperationType(Act{i}) == Op{indices[i]} &&
              AI::Espionage::GetUnitOperationOperationType(Act{i}) == Op{indices[i]},
              "action maps through both definition and registered handler");
    for (int id : {0, 1, 2, 3, 62, 63}) {
        auto& player = game.players[id];
        player.id = id;
        player.game = &game;
        player.ever_alive = id != 3;
        game.processor.players[id].valid = true;
    }
    game.lists.minors = {0};
    game.lists.free = {62};
    game.lists.barbarians = {63};
    global.InitializeAiSystems();
    auto& manager = global.GetEspionageManager();
    auto& minor = game.players[0];
    auto& ai = minor.GetEspionageAI();
    auto& archive = ai.GetAutoArchive();
    using Memory = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    using CityIds = ::Types::Vector<Player::CityID, ::Types::LinearAlloc::Default<1, 0>>;
    auto& ids = *static_cast<CityIds*>(const_cast<void*>(archive.variables.at(2).value));
    auto& captures = *static_cast<Memory*>(const_cast<void*>(archive.variables.at(3).value));
    auto& turns = *static_cast<Memory*>(const_cast<void*>(archive.variables.at(4).value));
    global.m_valueHorizons = {5, 21, 50, 100};
    const auto cutoff = game.GetCurrentGameTurn() - 21;
    for (int offset : {-2, -1, 0, 1}) {
        ids.push_back(Player::CityID{PlayerTypes{0}, unsigned(10 + offset)});
        captures.push_back(20 + offset);
        turns.push_back(cutoff + offset);
    }
    const auto draws = game.gameplay.GetCallCount();
    ai.DoTurnActivate(AI::Control::ControlPriority{1}, true);
    ai.DoTurnActivate(AI::Control::ControlPriority{2}, false);
    check(turns.size() == 4, "spy memory requires the first activation at the assigned priority");
    ai.DoTurnActivate(AI::Control::ControlPriority{2}, true);
    check(ids.size() == 2 && captures.size() == 2 && turns.size() == 2 && ids[0].GetID() == 10 &&
          captures[0] == 20 && turns[0] == cutoff && turns[1] == cutoff + 1,
          "consecutive expired entries removed in lockstep and the horizon boundary retained");
    const Player::CityID target{PlayerTypes{1}, 10u};
    ai.NoteCapturedSpy(target, PlayerTypes{2});
    check(ids.size() == 3 && ids[2] == target && captures[2] == 1 && turns[2] == game.GetCurrentGameTurn(),
          "matching city number under another owner appends a capture");
    ids.push_back(target);
    captures.push_back(4);
    turns.push_back(cutoff);
    archive.variables[2].dirty = false;
    ai.NoteCapturedSpy(target, PlayerTypes{3});
    check(!archive.variables[2].dirty && captures.size() == 4 && captures[0] == 20 &&
          captures[2] == 2 && captures[3] == 5 && turns[3] == game.GetCurrentGameTurn(),
          "capture refreshes every matching city regardless of reporting player");
    check(draws == game.gameplay.GetCallCount(), "no spy promotion or assignment draw for the minor");
    check(ai.GetOwner() == PlayerTypes{0} && &std::as_const(minor).GetEspionageAI() == &ai &&
          &std::as_const(manager).GetEspionageAi(PlayerTypes{0}) == &ai &&
          manager.GetEspionageAi(PlayerTypes{-1}).GetOwner() == PlayerTypes{1} &&
          std::as_const(manager).GetEspionageAi(PlayerTypes{60}).GetOwner() == PlayerTypes{1} &&
          game.players[62].GetEspionageAI().GetOwner() == PlayerTypes{62} &&
          game.players[63].GetEspionageAI().GetOwner() == PlayerTypes{63},
          "four live owner groups and first-entry fallback");
    check(archive.GetID() == Player::ComponentID{GameCore::PlayerTypes(0), 0, Player::ComponentID::AI_ESPIONAGE}.GetBits() && archive.variables.size() == 7 &&
          archive.variables[5].name == "m_spyMissionsAgainstMe", "mission vector archive binding");
    using Counts = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    const auto& counts = *static_cast<const Counts*>(archive.variables[5].value);
    check(counts.size() == 11 && std::all_of(counts.begin(), counts.end(), [](int n) { return !n; }) &&
          ai.GetMostUsedSpyMission() == Op{2}, "all-zero maximum selects Listening Post");
    global.OnPlayerIntroduced(nullptr, PlayerIntroductionTypes{0});
    manager.OnPlayerIntroduced(PlayerTypes{-1});
    manager.OnPlayerIntroduced(PlayerTypes{65});
    global.OnPlayerIntroduced(&minor, PlayerIntroductionTypes{0});
    global.OnPlayerIntroduced(&game.players[3], PlayerIntroductionTypes{0});
    auto& late = game.players[3].GetEspionageAI();
    check(&minor.GetEspionageAI() == &ai && late.GetOwner() == PlayerTypes{3} &&
          late.GetAutoArchive().GetID() == UINT32_MAX && world.mission_success.size() == 9 &&
          !world.mission_success.contains(Unit::Operations::XP2::SpyBreachDam::GetOperationHash()),
          "duplicate introduction preserves receiver and new nonparticipant has no archive ID");

    ai.Uninitialize();
    check(ai.Initialize(&minor), "restart city-state receiver before rival mission");
    archive.variables[5].dirty = false;
    resolve();
    check(counts[8] == int(detected) && archive.variables[5].dirty == detected &&
          ai.GetMostUsedSpyMission() == Op{detected ? 11 : 2} &&
          game.players[1].GetEspionageAI().GetMostUsedSpyMission() == Op{2} &&
          late.GetMostUsedSpyMission() == Op{2}, "only a detected mission at the owner's city counts");
    check(ai.Initialize(&game.players[1]) && ai.GetOwner() == PlayerTypes{0} && counts[8] == int(detected),
          "repeated initialization leaves owner and history unchanged");
    auto emit = [&](int i) {
        const auto hash = world.types().definitions.At(indices[i])->GetOperationTypeHash();
        auto& signal = world.mission_success.at(hash);
        signal.Emit(1, &city, false);
        signal.Emit(1, &city, true);
    };
    for (int i = 10; i >= 2; --i) {
        if (i != 8 || !detected) emit(i);
        check(counts[i] == 1 && ai.GetMostUsedSpyMission() == Op{indices[detected && i > 8 ? 8 : i]},
              "each listener increments once and ties use the first action");
    }
    emit(10);
    check(ai.GetMostUsedSpyMission() == Op{13}, "strictly larger later count wins");
    AI::CongressSupport selectors;
    AI::GameModifierAnalysis selection;
    const auto spy = Utilities::MakeHash("SpyOperationType");
    check(!selectors.FindTarget(spy, minor, 1, selection), "no spy selector before initialization");
    selectors.Initialize();
    check(!selectors.FindTarget(Utilities::MakeHash("SpyOperation"), minor, 1, selection) &&
          selectors.FindTarget(spy, minor, 1, selection) && selection.UnitOperation == Op{13} &&
          selectors.FindTarget(spy, game.players[1], 2, selection) && selection.UnitOperation == Op{2},
          "stock spy chooser uses each owner's most frequent mission for either option");
    selectors.Uninitialize();
    check(!selectors.FindTarget(spy, minor, 1, selection), "spy selector released on teardown");
    ai.Uninitialize();
    ai.Uninitialize();
    emit(10);
    check(counts[10] == 2 && archive.GetID() == UINT32_MAX, "uninitialize revokes subscriptions");
    check(ai.Initialize(&minor) && counts[10] == 0 && ai.GetMostUsedSpyMission() == Op{2},
          "reinitialization resets mission history");
    emit(10);
    check(counts[10] == 1, "reinitialization installs one receiver");
    // The archive callbacks key by saved player even for the barbarian slot.
    using SpyManager = AI::EspionageManager;
    using FaithManager = AI::ReligiousManager;
    using Simulation::MessageStream::Write;
    auto& faith = global.GetReligiousManager();
    const PlayerTypes barbarian{63};
    FAutoArchiveHeader spyHeader{Player::ComponentID{barbarian, 0, Player::ComponentID::AI_ESPIONAGE}.GetBits()};
    FAutoArchiveHeader faithHeader{Player::ComponentID{barbarian, 0, Player::ComponentID::AI_RELIGION}.GetBits()};
    check(SpyManager::DestroyMajorCivEspionage(spyHeader) && FaithManager::DestroyMajorCivReligious(faithHeader) &&
          SpyManager::DestroyMajorCivEspionage(spyHeader) && FaithManager::DestroyMajorCivReligious(faithHeader) &&
          manager.GetEspionageAi(barbarian).GetOwner() != barbarian &&
          faith.GetReligiousAi(barbarian).GetOwner() != barbarian && &minor.GetEspionageAI() == &ai,
          "destroy removes only the selected owner and succeeds again on a miss");
    std::stringstream wire;
    AI::ValueManager values{{0, 1, 2, 3, 4, 5}};
    Serialization::IStream input{wire, values, {}};
    auto writeSpy = [&](int count) {
        for (int v : {2, 0, 0, 0, 0, 11}) Write(wire, v);
        for (int i = 0; i < 11; ++i) Write(wire, i == 10 ? count : 0);
        Write(wire, true);
    };
    writeSpy(7);
    writeSpy(0);
    auto* restored = SpyManager::CreateMajorCivEspionage(spyHeader, input);
    auto& barbarianAI = manager.GetEspionageAi(barbarian);
    check(restored == &barbarianAI.GetAutoArchive() && restored->GetID() == spyHeader.GetID() &&
          barbarianAI.GetMostUsedSpyMission() == Op{13} &&
          SpyManager::CreateMajorCivEspionage(spyHeader, input) == restored &&
          barbarianAI.GetMostUsedSpyMission() == Op{2}, "restore and reload the same NPC mission history");
    auto& signals = game.players[63].GetSignals();
    auto& done = *static_cast<const bool*>(restored->variables.at(6).value);
    check(done && signals.start_new_turn.Dispatch(Priority{0}) && !done,
          "restored barbarian resets off-turn state without a control manager");
    barbarianAI.NoteCapturedSpy(target, PlayerTypes{1});
    auto& history = *static_cast<Memory*>(const_cast<void*>(restored->variables.at(4).value));
    history.at(0) = cutoff - 1;
    signals.turn_activate.Emit(2, false);
    check(history.size() == 1, "repeat activation preserves restored player memory");
    signals.turn_activate.Emit(2, true);
    check(history.empty(), "first activation prunes restored barbarian memory");
    Write(wire, true);
    Write(wire, 2);
    Write(wire, UINT32_MAX);
    for (bool flag : {true, false, true}) Write(wire, flag);
    for (int v : {2, 257, -12, 0, 0, 1}) Write(wire, v);
    Simulation::Initialization::WritePlayerID(wire, -1);
    Write(wire, UINT32_MAX);
    Write(wire, 0);
    auto* religion = FaithManager::CreateMajorCivReligious(faithHeader, input);
    auto& restoredFaith = faith.GetReligiousAi(barbarian);
    check(religion == &restoredFaith.GetAutoArchive() && religion->GetID() == faithHeader.GetID() &&
          restoredFaith.player() == &game.players[63] && restoredFaith.pantheonPending() &&
          restoredFaith.onlyConvertOwnCities() && restoredFaith.yieldPriorityBoosts().size() == 2 &&
          wire.peek() == EOF, "restore NPC faith archive flags and counted yield priorities");
    global.Uninitialize();
    check(manager.empty() && std::ranges::all_of(world.mission_success, [](const auto& entry) {
        return entry.second.Empty();
    }) && game.gameplay.GetCallCount() == 1, "global teardown removes all nine handlers without additional rolls");
}

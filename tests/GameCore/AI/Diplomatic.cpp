#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/CivilizationLevel.hpp"
#include "GameCore/Definition/DiplomaticStartState.hpp"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definition/DiplomaticStateAction.hpp"
#include "Database/Sqlite.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/PlayerComponent.hpp"
#include <type_traits>
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "Serialization/DiplomaticStream.hpp"
#include "Serialization/MessageStream.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

extern "C" {
int sqlite3_open_v2(const char*, sqlite3**, int, const char*);
int sqlite3_close(sqlite3*);
}

namespace GameCore::AI {
struct DiplomaticLifecycleTest {
    static const FAutoArchive& archive(const Diplomatic& ai) { return ai.m_syncArchive; }
    static auto& requests(Diplomatic& ai) {
        auto& field = ai.m_syncArchive.variables.at(16);
        using Items = ::Types::Vector<TradeItem, ::Types::LinearAlloc::Default<1, 0>>;
        return *static_cast<Items*>(const_cast<void*>(field.value));
    }
};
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

struct ContractProbe final : Control::Contract {
    bool valid = false;
    int updates = 0, executions = 0;
    bool Validate(const Diplomatic&) const override { return valid; }
    bool Update(const Diplomatic&) override { ++updates; return true; }
    bool Execute(Diplomatic&) override { ++executions; return true; }
};

void lifecycle(init::Initializer& game, Player::Instance& player, Diplomatic& ai) {
    const auto& archive = DiplomaticLifecycleTest::archive(ai);
    check(archive.variables.size() == 23 && archive.variables.front().name == "m_priority" &&
          archive.variables[16].name == "m_requestedItems" && archive.variables[19].name == "m_managedContracts" &&
          archive.variables.back().name == "m_minTroublingForce", "ordered diplomatic archive registration");
    ai.Initialize(&player);
    ai.SetTradeWithHuman(true);
    ai.TrackTradedFavor(37);
    ai.AdjustBaseDiplomacy(PlayerTypes{3}, 3);
    ai.Initialize(&player);
    ai.PostAutoArchiveCreate(&player);
    auto& signals = player.GetSignals();
    check(archive.debug_full_payload_delta_union && !ai.GetTradeWithHuman() && !ai.GetFavorTradedThisTurn() &&
          !ai.GetDiplomaticScore(PlayerTypes{3}) && signals.start_new_turn.GetSubscriptionCount() == 1 &&
          signals.received_new_contract.GetSubscriptionCount() == 1, "repeated initialization clears transient state and binds once");
    signals.influence_given_to.Emit(3, 8);
    signals.influence_received_from.Emit(3, -3);
    const auto& base = archive.variables[3];
    check(base.name == "m_baseDiploScores" && base.dirty &&
          (*static_cast<const ::Types::InlineVector<FixedPoint, 64>*>(base.value))[3] == FixedPoint{5} &&
          !ai.GetDiplomaticScore(PlayerTypes{3}), "influence updates only the base Q8 score");

    Control::Handle handle;
    check(!signals.received_new_contract.Dispatch(handle), "null contract rejected");
    auto* probe = new ContractProbe;
    handle.Subscribe(probe);
    check(!signals.received_new_contract.Dispatch(handle) && probe->m_numHandles == 1, "invalid contract rejected");
    probe->valid = true;
    probe->SetStatus(Control::Contract::ContractProgress::CP_ACCEPTED);
    check(signals.received_new_contract.Dispatch(handle) && probe->m_numHandles == 2, "controller retains valid contract");

    auto& requests = DiplomaticLifecycleTest::requests(ai);
    for (int age : {50, 49, 51, 0}) requests.emplace_back().GameTurn = game.GetCurrentGameTurn() - age;
    ai.TrackTradedFavor(7);
    signals.turn_activate.Emit(2, true);
    signals.turn_activate.Emit(3, false);
    check(ai.GetFavorTradedThisTurn() == 7 && requests.size() == 4 && !probe->updates,
          "other priority and repeated activation leave work pending");
    signals.turn_activate.Emit(3, true);
    check(!ai.GetFavorTradedThisTurn() && requests.size() == 2 && requests[0].GameTurn == game.GetCurrentGameTurn() - 49 &&
          requests[1].GameTurn == game.GetCurrentGameTurn() && probe->updates == 2 && probe->executions == 1 &&
          ai.GetDiploActionEvaluators().IsReady(), "inclusive expiry and two updates around one contract execution");
    check(signals.start_new_turn.Dispatch(Control::ControlPriority{1}) && !ai.GetDiploActionEvaluators().IsReady(),
          "next turn resets job readiness");
    probe->SetStatus(Control::Contract::ContractProgress::CP_COMPLETED);
    signals.turn_activate.Emit(3, true);
    check(probe->m_numHandles == 1 && probe->updates == 2 && probe->executions == 1,
          "completed request released before either update");
    ai.Uninitialize();
    ai.Uninitialize();
    check(archive.GetID() == UINT32_MAX && signals.influence_given_to.Empty() && signals.influence_received_from.Empty() &&
          !signals.received_new_contract.GetSubscriptionCount() && !signals.start_new_turn.GetSubscriptionCount() && game.GetSignals().alliance_ended.Empty(),
          "idempotent teardown detaches archive ID and player and game handlers");

    static_assert(std::is_abstract_v<IDiplomatic> && std::is_abstract_v<PlayerComponent>);
    struct Component final : PlayerComponent {
        explicit Component(int& count) : destroyed(count) {}
        ~Component() override { ++destroyed; }
        void Initialize(Player::IInstance*) override {}
        void Uninitialize() override {}
        int& destroyed;
    };
    int destroyed = 0;
    std::unique_ptr<PlayerComponent> component = std::make_unique<Component>(destroyed);
    component.reset();
    check(destroyed == 1, "virtual player component teardown");

    auto controller = std::make_unique<Diplomatic>();
    controller->Initialize(&player);
    std::unique_ptr<IDiplomatic> baseController = std::move(controller);
    check(!baseController->GetDiplomaticScore(PlayerTypes{3}) && !game.GetSignals().friendship_ended.Empty(),
          "live virtual diplomatic controller");
    baseController.reset();
    check(game.GetSignals().friendship_ended.Empty() && signals.influence_received_from.Empty() &&
          !signals.received_new_contract.GetSubscriptionCount() && !signals.start_new_turn.GetSubscriptionCount(), "virtual deletion disconnects live handles");
}

void emergencySignals(init::Initializer& game, Player::Instance& player, Diplomatic& ai) {
    Simulation::Emergency::Events events;
    Congress::Manager congress;
    GameCore::Diplomacy::Manager diplomacy;
    Simulation::Components::Context parent;
    Simulation::Components::Game components(parent, {});
    auto owned = std::make_unique<Emergency::Manager>(congress, diplomacy);
    auto& manager = *owned;
    manager.definitions[0].hostile = false;
    manager.Initialize(&events);
    manager.score_rules.push_back({.score = {0, 1}, .gold = true});
    manager.score_rules.push_back({{0, 2}});
    manager.score_rules.push_back({.score = {1, 3}, .gold = true});
    components.AddComponent(std::move(owned), "EmergencyManager");
    components.emergency_index = 0;
    game.components = &components;
    auto& active = *Context::Globals::GetGame();
    const auto* saved = std::exchange(Context::Globals::ms_pkParameters, &active.parameters);
    constexpr PlayerTypes target{3};
    constexpr DiplomaticActions trade{0};
    active.GetGlobalAi().indices.diplomacy.DIPLOACTION_PROPOSE_TRADE = trade;
    auto& instance = manager.add(3, 0);
    instance.start = 7;
    ai.Initialize(&player);
    ai.Initialize(&player);
    check(!events.started.Empty() && !events.ended.Empty() && !events.offered.Empty(), "emergency subscriptions");
    events.offered.Emit(3, 0, game.GetCurrentGameTurn() - 1);
    events.offered.Emit(player.GetID(), 0, game.GetCurrentGameTurn());
    events.offered.Emit(3, 0, game.GetCurrentGameTurn());
    events.started.Emit(3, 0, 7);
    check(ai.GetPartnerActionWorth(target, trade) == FixedPoint{}, "non-member ignores aid");
    instance.members = {player.GetID()};
    manager.ApplyEmergency(&instance);
    check(ai.GetPartnerActionWorth(target, trade) == FixedPoint{150} &&
          ai.GetPartnerActionPreference(target, trade) == DiplomaticPreference::FAVORED,
          "one gold source increases trade preference and worth once");
    manager.RemoveEmergency(&instance, true, 9);
    check(ai.GetPartnerActionWorth(target, trade) == FixedPoint{} &&
          ai.GetPartnerActionPreference(target, trade) == DiplomaticPreference::NEUTRAL,
          "completed emergency still resolves and reverses aid");
    const auto level = game.config.slots[player.GetID()].level;
    game.config.slots[player.GetID()].level = init::barbarian;
    ai.Initialize(&player);
    check(events.started.Empty() && events.ended.Empty() && events.offered.Empty() &&
          !player.GetSignals().received_new_contract.GetSubscriptionCount(), "barbarian rebind drops listeners");
    game.config.slots[player.GetID()].level = level;
    player.ever_alive = false;
    ai.Initialize(&player);
    check(events.started.Empty() && !player.GetSignals().received_new_contract.GetSubscriptionCount(),
          "absent personality skips subscriptions");
    player.ever_alive = true;
    ai.Uninitialize();
    game.components = nullptr;
    Context::Globals::ms_pkParameters = saved;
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
    lifecycle(game, player, ai);
    emergencySignals(game, player, ai);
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
        check(keep->m_numHandles == 2 && player.GetSignals().start_new_turn.GetSubscriptionCount() == 1,
              "post-load contract and subscriptions bind once");
    }
    for (auto offset : {0u, 4u, 16u, 1840u, 1844u, 1848u, 1856u, 4865u, 7086u, unsigned(full.size())}) {
        auto bad = full;
        if (offset == full.size()) bad.pop_back();
        else bad[offset] = char(0xff);
        bool rejected = false;
        try { decode(bad); } catch (const std::exception&) { rejected = true; }
        check(rejected, "bad owner, dimensions, version or truncation");
        if (offset > 4) check(!ai.GetPlayer() && !player.GetSignals().start_new_turn.GetSubscriptionCount() &&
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

void convertDealAction() {
    using ActionTypes = GameCore::Diplomacy::Deal::Item::ActionTypes;
    auto* savedGame = Context::Globals::ms_pkCurrentGame;
    Context::Globals::ms_pkCurrentGame = nullptr;
    check(Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0xf18dfd9au)}) == DiplomaticActions{-1},
          "convert returns -1 without global AI");
    Context::Globals::ms_pkCurrentGame = savedGame;

    auto& indices = Context::Globals::GetGame()->GetGlobalAi().indices;
    indices.diplomacy.DIPLOACTION_THIRD_PARTY_WAR = DiplomaticActions{10};
    indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY = DiplomaticActions{11};
    indices.diplomacy.DIPLOACTION_OPEN_BORDERS = DiplomaticActions{12};
    indices.diplomacy.DIPLOACTION_MAKE_PEACE = DiplomaticActions{13};
    indices.diplomacy.DIPLOACTION_JOINT_WAR = DiplomaticActions{14};
    indices.diplomacy.DIPLOACTION_DEFENSIVE_PACT = DiplomaticActions{15};
    indices.diplomacy.DIPLOACTION_RESEARCH_AGREEMENT = DiplomaticActions{16};
    indices.diplomacy.DIPLOACTION_ALLIANCE = DiplomaticActions{17};

    check(Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0xb4f62da2u)}) == DiplomaticActions{10} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0xd836ccfcu)}) == DiplomaticActions{11} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0xf18dfd9au)}) == DiplomaticActions{12} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0x209afa81u)}) == DiplomaticActions{13} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0x236dda8au)}) == DiplomaticActions{14} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0x580f9d64u)}) == DiplomaticActions{15} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0x607fb415u)}) == DiplomaticActions{16} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{int(0x6932036bu)}) == DiplomaticActions{17} &&
          Diplomatic::ConvertDealActionToDiplomaticAction(ActionTypes{0x12345678}) == DiplomaticActions{-1},
          "convert maps all 8 deal action hashes and rejects unknown");
}

void dealValuesAndActions(Simulation::Test::DefinitionContext& fixture) {
    using ProposalAction = GameCore::Diplomacy::Deal::ProposalAction;
    using ActionValue = Simulation::Diplomacy::ActionValue;
    fixture.context.m_pkDefinitions = std::make_unique<Definition::Repository>();

    auto addAction = [](unsigned index, const char* name, int cost = 0) {
        auto row = std::make_unique<Definition::DiplomaticAction>();
        row->SetCollectionIndex(index);
        row->SetDiplomaticActionType(name);
        row->SetCost(cost);
        auto* ptr = row.get();
        const_cast<Definition::DiplomaticActionCollection&>(Definitions::GetDiplomaticActionDefinitions()).push_back(std::move(row));
        return ptr;
    };
    auto* actOpenBorders = addAction(0, "DIPLOACTION_OPEN_BORDERS", 0);
    auto* actDelegation = addAction(1, "DIPLOACTION_DIPLOMATIC_DELEGATION", 25);
    addAction(2, "DIPLOACTION_DECLARE_FRIENDSHIP", 0);
    addAction(3, "DIPLOACTION_RESIDENT_EMBASSY", 50);
    auto* actAllianceResearch = addAction(4, "DIPLOACTION_ALLIANCE_RESEARCH", 0);
    addAction(5, "DIPLOACTION_KEEP_PROMISE_DONT_SPY", 0);
    addAction(6, "DIPLOACTION_KEEP_PROMISE_DONT_CONVERT", 0);
    addAction(7, "DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR", 0);
    addAction(8, "DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS", 0);
    addAction(9, "DIPLOACTION_DECLARE_SURPRISE_WAR", 0);
    addAction(10, "DIPLOACTION_DECLARE_FORMAL_WAR", 0);

    auto alliance = std::make_unique<Definition::Alliance>();
    alliance->SetCollectionIndex(0);
    alliance->SetAllianceType("ALLIANCE_RESEARCH");
    {
        Definition::DiplomaticActionReferenceCollection refs;
        refs.push_back(nullptr);
        refs.push_back(actAllianceResearch);
        alliance->SetActionCollection(std::move(refs));
    }
    const_cast<Definition::AllianceCollection&>(Definitions::GetAllianceDefinitions()).push_back(std::move(alliance));

    auto emptyAlliance = std::make_unique<Definition::Alliance>();
    emptyAlliance->SetCollectionIndex(1);
    emptyAlliance->SetAllianceType("ALLIANCE_EMPTY");
    const_cast<Definition::AllianceCollection&>(Definitions::GetAllianceDefinitions()).push_back(std::move(emptyAlliance));

    auto& levels = const_cast<Definition::CivilizationLevelCollection&>(Definitions::GetCivilizationLevelDefinitions());
    auto& states = const_cast<Definition::DiplomaticStateCollection&>(Definitions::GetDiplomaticStateDefinitions());
    auto majorLevel = std::make_unique<Definition::CivilizationLevel>();
    majorLevel->m_CivilizationLevelTypeHash = init::major;
    Definition::DiplomaticStartState startRow;
    startRow.SetOpponentCivLevelReference(majorLevel.get());
    auto stateRow = std::make_unique<Definition::DiplomaticState>();
    stateRow->SetStateType("DIPLO_STATE_NEUTRAL");
    stateRow->SetCollectionIndex(0);
    Definition::DiplomaticStateAction allowedOpen, responseDelegation;
    allowedOpen.SetDiplomaticActionReference(actOpenBorders);
    allowedOpen.SetIsAiAllowed(true);
    allowedOpen.SetWorth(0);
    responseDelegation.SetDiplomaticActionReference(actDelegation);
    responseDelegation.SetIsAiAllowed(false);
    responseDelegation.SetWorth(0);
    Definition::DiplomaticStateActionReferenceCollection validRefs;
    validRefs.push_back(&allowedOpen);
    validRefs.push_back(&responseDelegation);
    stateRow->SetValidActions(std::move(validRefs));
    startRow.SetDiplomaticStateReference(stateRow.get());
    Definition::DiplomaticStartStateReferenceCollection startRefs;
    startRefs.push_back(&startRow);
    majorLevel->SetDiplomaticStartCollection(std::move(startRefs));
    levels.push_back(std::move(majorLevel));
    states.push_back(std::move(stateRow));

    auto& global = Context::Globals::GetGame()->GetGlobalAi();
    global.Initialize();
    auto& indices = global.indices;
    indices.diplomacy.DIPLOACTION_OPEN_BORDERS = DiplomaticActions{0};
    indices.diplomacy.DIPLOACTION_DIPLOMATIC_DELEGATION = DiplomaticActions{1};
    indices.diplomacy.DIPLOACTION_DECLARE_FRIENDSHIP = DiplomaticActions{2};
    indices.diplomacy.DIPLOACTION_RESIDENT_EMBASSY = DiplomaticActions{3};
    indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_SPY = DiplomaticActions{5};
    indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_CONVERT = DiplomaticActions{6};
    indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_SETTLE_TOO_NEAR = DiplomaticActions{7};
    indices.diplomacy.DIPLOACTION_KEEP_PROMISE_DONT_DIG_ARTIFACTS = DiplomaticActions{8};
    indices.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR = DiplomaticActions{9};
    indices.diplomacy.DIPLOACTION_DECLARE_FORMAL_WAR = DiplomaticActions{10};

    auto& game = fixture.game;
    Diplomatic ai;
    auto& p0 = bind(game, ai, 0, init::major);
    Diplomatic otherAi;
    bind(game, otherAi, 1, init::major);
    Diplomatic thirdAi;
    bind(game, thirdAi, 2, init::major);
    game.config.slots[0].SetAsAI();
    game.config.slots[1].SetAsAI();
    game.config.slots[2].SetAsAI();
    ai.Initialize(&p0);

    // Economic AI for ProcessActionResult refund verification.
    CityManager cityManager{&p0};
    p0.m_pkCityAIManager = &cityManager;
    auto& economic = cityManager.economy;
    economic.savings().resize(unsigned(Economic::SAVINGS_TYPE::NUM_SAVINGS_ACCOUNTS));
    for (auto& s : economic.savings()) s = FixedPoint{100};

    // Deal values use the opponent's handler.
    ai.EditDiploActionEvaluators()[1].Initialize(PlayerTypes{0}, PlayerTypes{1});
    ai.ChangeDealValue(DiplomaticActions{-1}, PlayerTypes{1}, FixedPoint{99});
    ai.ChangeDealValue(DiplomaticActions{0}, PlayerTypes{1}, FixedPoint{17});
    ai.ChangeDealValue(DiplomaticActions{9}, PlayerTypes{1}, FixedPoint{5});
    check(ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{0}, nullptr, nullptr, DealDirection{0}) == FixedPoint{17} &&
          ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{9}, nullptr, nullptr, DealDirection{0}) == FixedPoint{5} &&
          ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{10}, nullptr, nullptr, DealDirection{0}) == FixedPoint{5},
          "ChangeDealValue skips -1, adjusts action desirability, and cascades surprise war");

    // Unbound diplomacy returns 0.
    check(ai.DealValue(DiplomaticActions{0}, PlayerTypes{1}) == FixedPoint{0},
          "DealValue returns 0 without bound diplomacy");

    // Bind DiplomacyState with action_valid callback and DiplomaticRelations.
    GameCore::Game::DiplomaticRelations relations(64);
    GameCore::Player::Diplomacy dip0, dip1, dip2;
    dip0.player = 0; dip1.player = 1; dip2.player = 2;
    relations.players[0] = &dip0;
    relations.players[1] = &dip1;
    relations.players[2] = &dip2;
    GameCore::Diplomacy::Manager sessions;
    Simulation::Contact::Manager contacts{game, relations, sessions, 0};
    Simulation::Deals::Context dealContext;
    Simulation::Diplomacy::WarContext warContext{dealContext};
    Simulation::Diplomacy::ProposalEffects proposals{warContext};
    Simulation::Diplomacy::DiplomacyState dipState{contacts, proposals};
    game.player_lifecycle.diplomacy = &dipState;

    bool allowAction = false;
    int seenActor = -1, seenAction = -1, seenTarget = -1;
    bool seenFirst = true, seenSkipDenounce = false, seenSkipState = false, seenNotify = false;
    bool seenReasonsNull = false;
    warContext.action_valid = [&](int actor, int action, int target, bool first, bool skipDenounce,
                                  bool skipState, Simulation::Diplomacy::Fields* reasons, bool notify) {
        seenActor = actor; seenAction = action; seenTarget = target;
        seenFirst = first; seenSkipDenounce = skipDenounce; seenSkipState = skipState;
        seenReasonsNull = reasons == nullptr; seenNotify = notify;
        return allowAction;
    };
    check(ai.DealValue(DiplomaticActions{0}, PlayerTypes{1}) == FixedPoint{0} &&
          seenActor == 0 && seenAction == 0 && seenTarget == 1 &&
          !seenFirst && seenSkipDenounce && seenSkipState && seenReasonsNull && seenNotify,
          "DealValue forwards exact validity flags and returns 0 when invalid");
    allowAction = true;
    check(ai.DealValue(DiplomaticActions{0}, PlayerTypes{1}) == FixedPoint{17},
          "DealValue returns desirability when IsDiplomaticActionValid succeeds");

    // 2. ProcessAction: uninitialized handler paths.
    // Slot 2 already has stateIndex == 0 (initialized by ai.Initialize, inactive) -> activates without re-initializing, returns 2.
    check(!ai.GetDiploActionEvaluators()[2].IsInitialized() && ai.GetDiplomaticStateIndex(PlayerTypes{2}) == 0,
          "slot 2 starts with uninitialized handler and inactive state 0");
    ActionValue openBordersFrom2(2, 0, 0xb4f9542du);
    check(ai.ProcessAction(openBordersFrom2, PlayerTypes{2}) == ProposalAction{2} &&
          ai.GetDiploActionEvaluators()[2].IsInitialized() &&
          ai.GetDiplomaticStateIndex(PlayerTypes{2}) == 0,
          "uninitialized ProcessAction initializes handler, activates existing state, and rejects");

    // Slot 3 was unbound at ai.Initialize -> stateIndex == -1 -> ProcessAction initializes both handler and state and activates, returns 2.
    Diplomatic fourthAi;
    bind(game, fourthAi, 3, init::major);
    game.config.slots[3].SetAsAI();
    check(!ai.GetDiploActionEvaluators()[3].IsInitialized() && ai.GetDiplomaticStateIndex(PlayerTypes{3}) == -1,
          "slot 3 starts with uninitialized handler and stateIndex == -1");
    ActionValue openBordersFrom3(3, 0, 0xb4f9542du);
    check(ai.ProcessAction(openBordersFrom3, PlayerTypes{3}) == ProposalAction{2} &&
          ai.GetDiploActionEvaluators()[3].IsInitialized() &&
          ai.GetDiplomaticStateIndex(PlayerTypes{3}) == 0,
          "uninitialized ProcessAction with stateIndex == -1 initializes handler + state and rejects");

    // Initialized handler with allowed action (open borders = 0): default cost is 1000 > 0 -> rejected (2), closes=false.
    ai.ChangePartnerActionClosed(PlayerTypes{1}, DiplomaticActions{0}, true);
    ActionValue openBordersFrom2AsP1(2, 0, 0xb4f9542du);
    check(ai.ProcessAction(openBordersFrom2AsP1, PlayerTypes{1}) == ProposalAction{2} &&
          !ai.GetPartnerActionClosed(PlayerTypes{1}, DiplomaticActions{0}),
          "cost > 0 rejects and clears closed flag on eFromPlayer");

    // Lower cost to 0 -> allowed action accepted (1).
    ai.EditDiploActionEvaluators()[2].ChangeCost(DiplomaticActions{0}, FixedPoint{-1000});
    ai.ChangePartnerActionClosed(PlayerTypes{1}, DiplomaticActions{0}, true);
    check(ai.ProcessAction(openBordersFrom2AsP1, PlayerTypes{1}) == ProposalAction{1} &&
          !ai.GetPartnerActionClosed(PlayerTypes{1}, DiplomaticActions{0}),
          "allowed action with cost <= 0 accepts and clears closed flag");

    // Response action (delegation = 1): accepted when cost <= 0.
    ai.EditDiploActionEvaluators()[2].ChangeCost(DiplomaticActions{1}, FixedPoint{-1000});
    ActionValue delegationFrom2(2, 0, 0xc08d3473u);
    check(ai.ProcessAction(delegationFrom2, PlayerTypes{2}) == ProposalAction{1},
          "response action with cost <= 0 accepts");

    // Disallowed action (friendship = 2): rejected even with cost <= 0, still opens partner action.
    ai.EditDiploActionEvaluators()[2].ChangeCost(DiplomaticActions{2}, FixedPoint{-1000});
    ai.ChangePartnerActionClosed(PlayerTypes{2}, DiplomaticActions{2}, true);
    ActionValue friendFrom2(2, 0, 0xc0b4a8bfu);
    check(ai.ProcessAction(friendFrom2, PlayerTypes{2}) == ProposalAction{2} &&
          !ai.GetPartnerActionClosed(PlayerTypes{2}, DiplomaticActions{2}),
          "disallowed action rejects even with non-positive cost");

    // Embassy (3) rejected when disallowed.
    ActionValue embassyFrom2(2, 0, 0xe7bac8f1u);
    check(ai.ProcessAction(embassyFrom2, PlayerTypes{2}) == ProposalAction{2},
          "embassy maps to DIPLOACTION_RESIDENT_EMBASSY");

    // Alliance renewal (0x0f46727f): no active alliance -> diploAction == -1 -> accepts (1).
    ActionValue allianceFrom2(2, 0, 0x0f46727fu);
    check(ai.ProcessAction(allianceFrom2, PlayerTypes{2}) == ProposalAction{1},
          "alliance renewal without active alliance accepts without state lookup");

    // Active alliance 0 (has nullptr then actAllianceResearch=4): bypasses state list, checks Cost!
    relations.SetIsAllied(0, 2, 0, 1);
    check(ai.ProcessAction(allianceFrom2, PlayerTypes{2}) == ProposalAction{2},
          "active alliance renewal rejects when cost > 0");
    ai.EditDiploActionEvaluators()[2].ChangeCost(DiplomaticActions{4}, FixedPoint{-1000});
    ai.ChangePartnerActionClosed(PlayerTypes{2}, DiplomaticActions{4}, true);
    check(ai.ProcessAction(allianceFrom2, PlayerTypes{2}) == ProposalAction{1} &&
          !ai.GetPartnerActionClosed(PlayerTypes{2}, DiplomaticActions{4}),
          "active alliance renewal accepts bypassing state lists when cost <= 0");

    // Active alliance 1 (empty action collection) -> diploAction == -1 -> accepts (1).
    relations.SetIsAllied(0, 2, 1, 1);
    check(ai.ProcessAction(allianceFrom2, PlayerTypes{2}) == ProposalAction{1},
          "active alliance with empty action list accepts");

    // Promises (0x7a5c1020): 0x9c55a0d8 rejects directly without closing action; other 4 map and check state.
    ActionValue pledgeFrom2(2, 0, 0x7a5c1020u, 0x9c55a0d8u);
    check(ai.ProcessAction(pledgeFrom2, PlayerTypes{2}) == ProposalAction{2},
          "troop-border promise subtype 0x9c55a0d8 rejects directly");
    int promiseIndex = 5;
    for (std::uint32_t sub : {0xc298a89cu, 0xef5ea8c1u, 0xfadf5055u, 0x1347b09fu}) {
        const DiplomaticActions action{promiseIndex++};
        ai.ChangePartnerActionClosed(PlayerTypes{2}, action, true);
        ActionValue promiseFrom2(2, 0, 0x7a5c1020u, sub);
        check(ai.ProcessAction(promiseFrom2, PlayerTypes{2}) == ProposalAction{2} &&
              !ai.GetPartnerActionClosed(PlayerTypes{2}, action),
              "mapped promise subtype rejects when not in state lists");
    }
    ActionValue unknownPromise(2, 0, 0x7a5c1020u, 0xdeadbeefu);
    check(ai.ProcessAction(unknownPromise, PlayerTypes{2}) == ProposalAction{1},
          "unknown promise subtype leaves diploAction=-1 and accepts");

    // 3. ProcessActionResult
    ai.EditDiploActionEvaluators()[1].ChangeDesirability(DiplomaticActions{1}, FixedPoint{42});
    ai.EditDiploActionEvaluators()[1].ChangeCost(DiplomaticActions{1}, FixedPoint{-900});
    const auto beforeSavings = economic.savings()[unsigned(Economic::SAVINGS_TYPE::EXPANSION_SAVING)];
    ActionValue delegationTo1(0, 1, 0xc08d3473u);
    ai.ProcessActionResult(delegationTo1, PlayerTypes{1}, ProposalAction{1});
    check(ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{1}, nullptr, nullptr, DealDirection{0}) == FixedPoint{0} &&
          ai.GetDiploActionEvaluators()[1].Cost(DiplomaticActions{1}, nullptr, nullptr, DealDirection{0}) == FixedPoint{0} &&
          economic.savings()[unsigned(Economic::SAVINGS_TYPE::EXPANSION_SAVING)] == beforeSavings &&
          !ai.GetPartnerActionClosed(PlayerTypes{1}, DiplomaticActions{1}),
          "accepted ProcessActionResult clears action without refund or closing");

    // Rejected with result=2: refunds cost 25 into EXPANSION_SAVING, does not close, clears action.
    ai.EditDiploActionEvaluators()[1].ChangeDesirability(DiplomaticActions{1}, FixedPoint{19});
    ai.ProcessActionResult(delegationTo1, PlayerTypes{1}, ProposalAction{2});
    check(economic.savings()[unsigned(Economic::SAVINGS_TYPE::EXPANSION_SAVING)] == beforeSavings + FixedPoint{25} &&
          !ai.GetPartnerActionClosed(PlayerTypes{1}, DiplomaticActions{1}) &&
          ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{1}, nullptr, nullptr, DealDirection{0}) == FixedPoint{0},
          "rejected ProcessActionResult refunds positive cost and clears action without closing");

    // Rejected with result=12 (embassy cost 50): refunds 50, marks partner action closed, clears action.
    ai.EditDiploActionEvaluators()[1].ChangeDesirability(DiplomaticActions{3}, FixedPoint{33});
    ActionValue embassyTo1(0, 1, 0xe7bac8f1u);
    ai.ProcessActionResult(embassyTo1, PlayerTypes{1}, ProposalAction{12});
    check(economic.savings()[unsigned(Economic::SAVINGS_TYPE::EXPANSION_SAVING)] == beforeSavings + FixedPoint{75} &&
          ai.GetPartnerActionClosed(PlayerTypes{1}, DiplomaticActions{3}) &&
          ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{3}, nullptr, nullptr, DealDirection{0}) == FixedPoint{0},
          "result=12 refunds cost, closes partner action, and clears action");

    // Zero-cost action (open borders): result=12 does not touch savings, still closes & clears.
    ai.EditDiploActionEvaluators()[1].ChangeDesirability(DiplomaticActions{0}, FixedPoint{11});
    ActionValue openBordersTo1(0, 1, 0xb4f9542du);
    ai.ProcessActionResult(openBordersTo1, PlayerTypes{1}, ProposalAction{12});
    check(economic.savings()[unsigned(Economic::SAVINGS_TYPE::EXPANSION_SAVING)] == beforeSavings + FixedPoint{75} &&
          ai.GetPartnerActionClosed(PlayerTypes{1}, DiplomaticActions{0}) &&
          ai.GetDiploActionEvaluators()[1].Desirability(DiplomaticActions{0}, nullptr, nullptr, DealDirection{0}) == FixedPoint{0},
          "zero-cost rejected action skips refund while closing and clearing");

    // Unmapped action type: no refund, no close, no crash.
    ActionValue unknownTo1(0, 1, 0x11223344u);
    ai.ProcessActionResult(unknownTo1, PlayerTypes{1}, ProposalAction{12});
    check(economic.savings()[unsigned(Economic::SAVINGS_TYPE::EXPANSION_SAVING)] == beforeSavings + FixedPoint{75},
          "unmapped action result is a safe no-op");

    // 4. OnChangedDiplomaticState reporting (0x20623f0)
    struct RecordedEvent {
        unsigned type = 0, subtype = 0;
        int owner = -1, opponent = -1;
        bool changed = false;
    };
    static std::vector<RecordedEvent> events;
    events.clear();
    Cache::Dispatcher::Register(0xeaa9d373u,
        [](unsigned hEvent, const Events::EventData1* data, const Data::TypedVariantMap* map) {
            RecordedEvent rec;
            rec.type = hEvent;
            rec.subtype = data->hSubType;
            rec.owner = data->iData1;
            rec.opponent = data->iData2;
            if (map) {
                if (auto it = map->find(0x15808e44u); it != map->end()) rec.changed = static_cast<bool>(it->second);
            }
            events.push_back(rec);
        }, nullptr);
    // Keep opponent 1 uninitialized so Execute(0) is a fast no-op while still testing reporting.
    ai.EditDiploActionEvaluators()[1].Uninitialize();
    ai.OnChangedDiplomaticState(PlayerTypes{1}, 2, 2);
    ai.OnChangedDiplomaticState(PlayerTypes{1}, 2, 5);
    ai.OnChangedDiplomaticState(PlayerTypes{-1}, 0, 1);
    ai.OnChangedDiplomaticState(PlayerTypes{1}, 1, -1);
    check(events.size() == 4 &&
          events[0].type == 0xeaa9d373u && events[0].subtype == 0x8654469fu &&
          events[0].owner == 0 && events[0].opponent == 1 && !events[0].changed &&
          events[1].owner == 0 && events[1].opponent == 1 && events[1].changed &&
          events[2].owner == 0 && events[2].opponent == -1 && events[2].changed &&
          events[3].owner == 0 && events[3].opponent == 1 && events[3].changed,
          "OnChangedDiplomaticState always emits event 0xeaa9d373/0x8654469f with oldState != newState");

    game.player_lifecycle.diplomacy = nullptr;
    p0.m_pkCityAIManager = nullptr;
    ai.Uninitialize();
    global.Uninitialize();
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
              city.GetSignals().start_new_turn.GetSubscriptionCount() == 1 && barb.GetDiploActionEvaluators().IsReady() &&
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
    else {
        synthetic(*fixture);
        convertDealAction();
        dealValuesAndActions(*fixture);
    }
    check(!fixture->gameplay.calls && !fixture->map.calls, "diplomatic load and trigger consume no RNG");
    Context::Globals::ms_pkCurrentGame = nullptr;
    Context::Globals::ms_pkCurrentContext = nullptr;
}

// XP2 test 0x20602e0 Diplomatic::LogDiplomaticScores
// XP2 test 0x20605d0 Diplomatic::LogActionScores
// XP2 test 0x2062cb0 Diplomatic::WillUseNukesAgainst
// XP2 test 0x2063350 Diplomatic::GetGreatestThreat
// XP2 test 0x20635a0 Diplomatic::GetOpponentThreatRatingOfMe
// XP2 test 0x2063660 Diplomatic::GetOpponentTrustRatingOfMe
// XP2 test 0x2063e00 Diplomatic::GetBestAction

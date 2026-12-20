#include "Simulation/CityTransfer/Player.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Player/WMDs.hpp"
#include "GameEffects/Effects/Congress.hpp"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameEffects/Effects/AdjustPlayerWMDCount.hpp"
#include "GameEffects/ExternalTypes.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/GameEvents.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/Definition/WMD.hpp"
#include "PlayerAmountEffectFixture.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/CultureRows.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"

#include <stdexcept>

namespace {

using namespace GameEffects::Effects;
using GameCore::MinorCivBonusTypes;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Simulation::Test::PlayerAmountFixture {
    GameCore::Congress::Manager session;
    GameCore::Diplomacy::Manager people;
    Simulation::Components::Context context;
    Simulation::Components::Game components{context, {}};
    GameCore::Player::Congress& council = session.players[0];

    Fixture() {
        game.components = &components;
        game.players[0].game = &game;
        auto& manager = components.CreatePlayerManager();
        manager.congress_index = 0;
        auto binding = std::make_unique<Simulation::Congress::PlayerBinding>(session);
        binding->InitializePlayer(0);
        manager.roster[0].AddComponent(binding.release());
        council.ResetTables(3, 2);
        check(GameCore::Player::Congress::Edit(manager, 0) == &council, "bound Congress component");
    }

    template<class T>
    GameEffects::ModifierEffectReference create(GameEffects::ArgumentList arguments) {
        definition->arguments = std::move(arguments);
        GameEffects::Factories::EffectFactory<T> factory;
        auto product = factory.Create(params);
        definition->arguments.clear();
        check(product && !product->Apply(owner, 0) && !product->Remove(owner, 0), T::GetTypeName());
        return product;
    }
};

void test_victory_effect() {
    using GameCore::FixedPoint;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    GameCore::Player::Stats stats{f.roster.grants.treasury, f.council};
    f.upkeep.stats = &stats;
    const auto& points = stats.GetDiplomaticVictoryPoints();
    const auto& steps = points.Steps();
    auto& archive = stats.m_syncArchive;
    check(archive.variables.size() == 1 && archive.variables[0].value == &points &&
          archive.variables[0].name == "m_iDiplomaticVictoryPoints" && !archive.variables[0].dirty,
          "const query leaves registered tracked value clean");
    auto& changing = stats.ChangeDiplomaticVictoryPoints();
    check(&changing == &points && archive.variables[0].dirty, "edit exposes the same value and marks it dirty");
    const auto first = MakeHash("first"), second = MakeHash("second");
    changing.AddStep(FixedPoint::FromRaw(96), first, 0, "first", 0);
    changing.AddStep(FixedPoint(1), second, 0, "second", 1);
    changing.AddStep(FixedPoint::FromRaw(32), first, 0, "first", 0);

    TooltippedTrackedValue tracked;
    f.definition->arguments = {{"Amount", "-1.00390625"}, {"Divisor", "0.5"},
                               {"Priority", "-0.00390625"}, {"Tooltip", "first"}};
    check(tracked.Initialize(f.params) && tracked.GetChangeAmount() == FixedPoint(-2) &&
          tracked.GetChangeAmount() == FixedPoint(-2), "zero divisor repaired on first read");
    tracked.UpdateTrackedValue(changing, {});
    check(steps.size() == 3, "zero leaves all rows unchanged");
    tracked.UpdateTrackedValue(changing, FixedPoint::FromRaw(64));
    const auto& label = std::get<1>(steps.front());
    check(steps.size() == 2 && std::get<2>(steps.back()) == second && std::get<2>(steps.front()) == first &&
          std::get<0>(steps.front()).Value().raw == 192 && std::get<3>(steps.front()) == -1 &&
          points.Value().raw == 448 && std::string_view(label.base.buffer.get(), label.base.length) == "first" &&
          label.arguments.at(0).kind == 3 && label.arguments.at(0).single == 0.75f,
          "merge duplicate ids, insert by priority and label the merged float");
    std::vector<std::tuple<int, int, bool, int>> events;
    f.council.m_pPlayer = f.game.GetPlayer(0);
    auto release = f.game.GetSignals().diplomatic_vp_changed.Subscribe([&](int owner, int amount, bool resolution) {
        events.emplace_back(owner, amount, resolution, points.Value().raw);
    });
    auto effect = f.create<AdjustPlayerDiplomaticVP>(
        {{"Amount", "5.02734375"}, {"Divisor", "-2"}, {"Priority", "2"},
         {"Tooltip", "first"}, {"VictoryResolution", "true"}});
    check(effect->SupportsRemove() && effect->Apply(f.recipient, 0) &&
          std::get<0>(steps.back()).Value().raw == -320 && std::get<3>(steps.back()) == 2,
          "integer division before Q8 and priority replacement");
    effect = f.create<AdjustPlayerDiplomaticVP>({{"Amount", "bad"}, {"VictoryResolution", "bad"}});
    check(effect->Apply(f.recipient, 0) && !effect->Remove(f.recipient, 0) && steps.size() == 2 &&
          points.Value().raw == -64 && events == decltype(events){{0, -2, true, -64}, {0, 0, false, -64}},
          "invalid arguments use defaults and removal is rejected");
    effect = f.create<AdjustPlayerDiplomaticVP>({{"Amount", "-1"}, {"Tooltip", "second"}});
    check(effect->Apply(f.recipient, 0) && points.Value().raw == -320 && steps.size() == 1 &&
          std::get<2>(steps.front()) == first, "cancellation leaves no zero contribution");
    f.council.DoTurn();
    check(f.council.reported_points == -2, "Congress reads the active player through its parent");
    release();
}

void test_emergency_favor() {
    Fixture f;
    auto& p = f.council;
    const auto& subject = f.recipient;
    p.ChangeEmergencyMemberFavorModifier(10);
    p.ChangeEmergencyTargetFavorModifier(-20);
    auto modifier = f.create<AdjustPlayerEmergencyFavorModifier>({{"Amount", "10"}});
    check(modifier->Apply(subject, 0) && modifier->Remove(subject, 0) &&
          p.GetEmergencyMemberFavorModifier() == 10 && p.GetEmergencyTargetFavorModifier() == -20,
          "both flags default off");
    modifier = f.create<AdjustPlayerEmergencyFavorModifier>(
        {{"Member", "true"}, {"Target", "true"}, {"Amount", "15.99609375"}});
    check(modifier->SupportsRemove() && modifier->Apply(subject, 0) &&
          p.GetEmergencyMemberFavorModifier() == 25 && p.GetEmergencyTargetFavorModifier() == -5,
          "member and target independently enabled");
    const auto references = f.owner.use_count();
    auto grant = f.create<AddFavor>({{"Amount", "10.00390625"}});
    check(f.owner.use_count() == references + 1 && grant->Apply(subject, 0) && p.favor == 10,
          "ordinary grant retains owner and ignores member modifier");
    GameCore::Map::Instance map{f.map, f.world};
    f.params.Owner = std::make_shared<GameEffects::Objects::Emergency>(
        f.objects, f.session.emergencies, GameCore::City::CManager{map}, Simulation::Congress::EmergencyStore::Key{0, 8, 13});
    std::weak_ptr<GameEffects::IModifierObject> owner = f.params.Owner;
    grant = f.create<AddFavor>({{"Amount", "10"}});
    f.params.Owner = f.owner;
    check(!owner.expired() && grant->Apply(subject, 0) && p.favor == 22 && modifier->Remove(subject, 0) &&
          p.GetEmergencyMemberFavorModifier() == 40 && p.GetEmergencyTargetFavorModifier() == 10 &&
          grant->Apply(subject, 0) && p.favor == 36, "same-sign removal and live emergency member percent");
    modifier = f.create<AdjustPlayerEmergencyFavorModifier>({{"Target", "true"}, {"Amount", "-0.00390625"}});
    check(modifier->Apply(subject, 0) && modifier->Remove(subject, 0) &&
          p.GetEmergencyMemberFavorModifier() == 40 && p.GetEmergencyTargetFavorModifier() == 8,
          "target-only removal repeats negative amount");
    check(!grant->SupportsRemove() && !grant->Remove(subject, 0) && p.favor == 36 && p.favor_earned == 36,
          "one-shot grant cannot be reversed");
    grant.reset();
    check(owner.expired() && f.owner.use_count() == references, "last release frees emergency owner");
}

void test_emergency_gold() {
    using Simulation::Congress::Int;
    Fixture f;
    auto& m = f.session;
    m.current_turn = 121;
    f.components.emergency_index = 0;
    f.components.AddComponent(std::make_unique<GameCore::Emergency::Manager>(m, f.people), "Emergencies");
    auto row = std::make_unique<GameCore::Definition::EmergencyAlliance>();
    row->SetEmergencyType("EMERGENCY_TEST");
    row->SetCollectionIndex(1);
    const_cast<GameCore::Definition::EmergencyAllianceCollection&>(
        GameCore::Definitions::GetEmergencyAllianceDefinitions()).push_back(std::move(row));
    Simulation::CityTransfer::Player first{f.transfers, 1}, second{f.transfers, 2};
    Simulation::CityTransfer::Roster one{first}, two{second};
    for (int id : {1, 2}) {
        f.processor.players[id].valid = true;
        f.game.player_to_index[id] = f.game.player_to_id[id] = id;
        f.game.players[id].id = id;
        f.game.players[id].game = &f.game;
    }
    auto& rows = m.emergencies.entries;
    auto add = [&](Int target, Int type, Int end, bool complete = false) -> GameCore::Emergency::Instance& {
        auto& e = rows.emplace_back();
        e.target = target;
        e.type = type;
        e.members = {0};
        e.start = 109;
        e.end = end;
        e.complete = complete;
        return e;
    };
    add(-1, 1, 127);
    add(0, 1, 127);
    add(1, 2, 127);
    add(1, 1, 127).members.clear();
    add(2, 1, -1);
    add(2, 1, 119, true);
    add(2, 1, 127);
    add(1, 1, 120, true);
    const auto& player = f.recipient;
    auto& first_gold = one.grants.treasury;
    auto& second_gold = two.grants.treasury;
    auto effect = f.create<PlayerSendOutGoldToEmergenciesOfType>({{"Amount", "1"}});
    check(effect->Apply(player, 0) && !first_gold.GetGoldBalance() && !second_gold.GetGoldBalance(),
          "missing definition does nothing");
    effect = f.create<PlayerSendOutGoldToEmergenciesOfType>(
        {{"Amount", "1.25390625"}, {"EmergencyType", "EMERGENCY_TEST"}});
    check(effect->Apply(player, 0) && !f.roster.grants.treasury.GetGoldBalance() &&
          first_gold.GetGoldBalance() == 321 && second_gold.GetGoldBalance() == 321,
          "credit every current eligible target without debiting the member");
    check(effect->Remove(player, 0) && first_gold.GetGoldBalance() == 321 && second_gold.GetGoldBalance() == 321,
          "removal succeeds without reversing grants");
    ++m.current_turn;
    effect = f.create<PlayerSendOutGoldToEmergenciesOfType>(
        {{"Amount", "-0.22265625"}, {"EmergencyType", "EMERGENCY_TEST"}});
    check(effect->Apply(player, 0) && second_gold.GetGoldBalance() == 264 && first_gold.GetGoldBalance() == 321,
          "negative Q8 change and completed emergency visibility");
}

void test_favor_effects() {
    Fixture f;
    auto& p = f.council;
    auto& m = f.session;
    const auto& subject = f.recipient;
    const auto references = f.owner.use_count();
    p.ChangeExtraFavorPerTurn(1);
    auto extra = f.create<AdjustPlayerExtraFavorPerTurn>({{"Amount", "-1.00390625"}});
    check(extra->SupportsRemove() && extra->Apply(subject, 0) && p.GetExtraFavorPerTurn() == -1 &&
          p.GetDiplomaticFavorPerTurn(m, false).value_q8 == -256 && extra->Remove(subject, 0) &&
          p.GetExtraFavorPerTurn() == 1, "arithmetic shift of a negative favor amount");
    p.extra_favor = INT32_MAX;
    extra = f.create<AdjustPlayerExtraFavorPerTurn>({{"Amount", "1"}});
    check(extra->Apply(subject, 0) && p.GetExtraFavorPerTurn() == INT32_MIN &&
          extra->Remove(subject, 0) && p.GetExtraFavorPerTurn() == INT32_MAX, "wrapped addition and removal");
    p.extra_favor = 0;
    auto alliance = f.create<AdjustPlayerAllianceFavorMultiplier>({{"Amount", "40.390625"}});
    check(alliance->SupportsRemove() && alliance->Apply(subject, 0) && p.GetAllianceFavorMultiplier() == 40 &&
          alliance->Remove(subject, 0) && !p.GetAllianceFavorMultiplier(), "alliance multiplier");
    auto bid = f.create<AdjustPlayerBidCostModifier>({{"Amount", "-2"}});
    p.ChangeBidCostModifier(7);
    check(bid->SupportsRemove() && bid->Apply(subject, 0) && p.bid_cost_modifier == 5 &&
          bid->Remove(subject, 0) && p.bid_cost_modifier == 7, "bid amount accumulates separately");
    m.rules.suzerain = 2;
    m.alive_influence = {{0, 2}, {0, -1}, {1, 2}};
    p.ChangeSuzerainFavorMultiplier(10);
    p.ChangeSuzerainFavorByBonusType(2, 5);
    auto row = std::make_unique<GameCore::Definition::MinorCivBonus>();
    row->SetMinorCivBonusType("MINOR_CIV_BONUS_TRADE");
    row->SetCollectionIndex(2);
    auto& rows = const_cast<GameCore::Definition::MinorCivBonusCollection&>(
        GameCore::Definitions::GetMinorCivBonusDefinitions());
    rows.push_back(std::move(row));
    auto suzerain = f.create<AdjustPlayerSuzerainFavorMultiplier>({{"Amount", "15.078125"}});
    auto bonus = f.create<AdjustPlayerSuzerainFavorByBonusType>(
        {{"Amount", "20"}, {"MinorCivBonusType", "MINOR_CIV_BONUS_TRADE"}});
    check(suzerain->SupportsRemove() && suzerain->Apply(subject, 0) && p.GetSuzerainFavorMultiplier() == 25 &&
          bonus->SupportsRemove() && bonus->Apply(subject, 0) && p.GetSuzerainFavorByBonusType(2) == 25 &&
          m.CalculateSuzerainFavor(0) == 5, "bonus applied only to matching minor");
    check(suzerain->Remove(subject, 0) && bonus->Remove(subject, 0) && p.GetSuzerainFavorMultiplier() == 10 &&
          p.GetSuzerainFavorByBonusType(2) == 5 && m.CalculateSuzerainFavor(0) == 4, "remove both multipliers");
    const auto type = MinorCivBonusTypes(2);
    p.ChangeSendInfluenceTokenFavorByBonusType(type, 3);
    p.ChangeSendTradeRouteFavorByBonusType(type, 4);
    p.ChangeSendTradeRouteByBonusTypeModifier(2, 17);
    auto token = f.create<AdjustPlayerSendInfluenceTokenFavorByBonusType>(
        {{"Amount", "-0.00390625"}, {"MinorCivBonusType", "MINOR_CIV_BONUS_TRADE"}});
    auto route = f.create<AdjustPlayerSendTradeRouteFavorByBonusType>(
        {{"Amount", "2"}, {"MinorCivBonusType", "MINOR_CIV_BONUS_TRADE"}});
    auto modifier = f.create<AdjustPlayerTradeRouteByBonusTypeModifier>(
        {{"Amount", "10.01171875"}, {"MinorCivBonusType", "MINOR_CIV_BONUS_TRADE"}});
    rows.clear();
    GameCore::Trade::Manager trade{f.map};
    trade.Bind(f.cities);
    auto& destination = f.cities.players[1].cities.try_emplace(
        43, Simulation::WorkerCityID{1, 43}, f.grants.State(1).religion).first->second;
    f.city.EditTrade().plot = 0;
    destination.EditTrade().plot = 1;
    destination.EditTrade().InitializeLists(6);
    destination.EditTrade().ChangeFlatYieldBonusToOthers(GameCore::YieldTypes(2), GameCore::FixedPoint::FromRaw(100));
    trade.players[0].Initialize(0, true, {6, 0, 0});
    auto& minor = trade.players[1];
    minor.Initialize(1, true, {6, 0, 0});
    minor.city_state = true;
    minor.major = false;
    minor.minor_bonus = 2;
    auto yield = [&] { return trade.CalculateOriginYieldFromModifiers({0, 42}, {1, 43}, 2, -1, false); };
    check(yield() == 117, "route reads the initial Congress rate");
    check(token->SupportsRemove() && token->Apply(subject, 0) && route->SupportsRemove() && route->Apply(subject, 0) &&
          modifier->SupportsRemove() && modifier->Apply(subject, 0) &&
          p.GetSendInfluenceTokenFavorByBonusType(type) == 2 && p.GetSendTradeRouteFavorByBonusType(type) == 6 &&
          p.GetSendTradeRouteByBonusTypeModifier(2) == 27 && yield() == 127, "cached definition and three independent tables");
    check(token->Remove(subject, 0) && route->Remove(subject, 0) && modifier->Remove(subject, 0) &&
          p.GetSendInfluenceTokenFavorByBonusType(type) == 3 && p.GetSendTradeRouteFavorByBonusType(type) == 4 &&
          p.GetSendTradeRouteByBonusTypeModifier(2) == 17 && yield() == 117 && f.owner.use_count() == references &&
          !f.gameplay.GetCallCount(), "all tables restored without retaining the modifier owner or drawing RNG");
}

void test_culture_effects() {
    Fixture f;
    using namespace GameCore;
    using Simulation::Test::CultureRows::TourismFavor;
    auto& culture = f.roster.grants.culture;
    auto& policies = f.roster.grants.policies;
    f.upkeep.culture_turn.policies = &policies;
    const auto& subject = f.recipient;
    auto building = f.create<AdjustPlayerBuildingFavor>({{"BuildingType", "MISSING"}, {"Favor", "2"}});
    check(building->Apply(subject, 0) && culture.building_favor.empty(), "unresolved building does nothing");
    auto b = std::make_unique<Definition::Building>();
    b->SetBuildingType("BUILDING_TEST");
    b->SetCollectionIndex(2);
    const_cast<Definition::BuildingCollection&>(Definitions::GetBuildingDefinitions()).push_back(std::move(b));
    culture.SetFavorPerTurnFromBuilding(BuildingTypes(2), 6);
    building = f.create<AdjustPlayerBuildingFavor>({{"BuildingType", "BUILDING_TEST"}, {"Favor", "-0.00390625"}});
    check(building->SupportsRemove() && building->Apply(subject, 0) &&
          culture.GetFavorPerTurnFromBuilding(2) == 5, "building changes existing rate");
    culture.SetFavorPerTurnFromBuilding(BuildingTypes(2), 8);
    check(building->Remove(subject, 0) && culture.GetFavorPerTurnFromBuilding(2) == 9, "read again on removal");
    auto tourism = f.create<AdjustPlayerTourismFavor>({{"Tourism", "4.00390625"}, {"Favor", "-1.00390625"}});
    check(tourism->SupportsRemove() && tourism->Apply(subject, 0) && tourism->Apply(subject, 0) &&
          culture.tourism_into_favor == decltype(culture.tourism_into_favor){TourismFavor(4, -2), TourismFavor(4, -2)} &&
          tourism->Remove(subject, 0) && culture.tourism_into_favor.empty(), "remove matching conversion pairs");
    auto policy_row = std::make_unique<Definition::Policy>();
    policy_row->SetPolicyType("POLICY_TEST");
    policy_row->SetCollectionIndex(3);
    const_cast<Definition::PolicyCollection&>(Definitions::GetPolicyDefinitions()).push_back(std::move(policy_row));
    auto slot_row = std::make_unique<Definition::GovernmentSlot>();
    slot_row->SetGovernmentSlotType("SLOT_TEST");
    slot_row->SetCollectionIndex(1);
    const_cast<Definition::GovernmentSlotCollection&>(Definitions::GetGovernmentSlotDefinitions()).push_back(std::move(slot_row));
    auto& p = f.council;
    p.current_policies = &policies;
    p.government = policies.current = 2;
    p.slot_counts[1] = 99;
    policies.slots = {{1, 3}, {1, -1}, {0, 2}};
    policies.SetFavorPerTurnFromPolicy(PolicyTypes(3), 2);
    auto policy = f.create<AdjustPlayerPolicyFavor>({{"PolicyType", "POLICY_TEST"}, {"Favor", "1.99609375"}});
    check(policy->SupportsRemove() && policy->Apply(subject, 0) && policies.GetFavorPerTurnFromPolicy(3) == 3,
          "add current policy rate");
    auto slot = f.create<AdjustGovernmentSlotTypeGrantFavor>({{"GovernmentSlotType", "SLOT_TEST"}, {"Amount", "2"}});
    p.ChangeFavorFromGovernmentSlots(1, 1);
    check(slot->Apply(subject, 0) && p.GetFavorFromGovernmentSlots(1) == 3 &&
          p.GetDiplomaticFavorPerTurn(f.session, false).value_q8 == 9 * 256, "include empty slots in live government");
    policies.slots.erase(policies.slots.begin());
    check(p.GetDiplomaticFavorPerTurn(f.session, false).value_q8 == 3 * 256 &&
          slot->Remove(subject, 0) && p.GetFavorFromGovernmentSlots(1) == 1 &&
          policy->Remove(subject, 0) && policies.GetFavorPerTurnFromPolicy(3) == 2, "live policy and slot changes");
}

void test_project_counters() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    using Type = GameCore::WMDTypes;
    Fixture f;
    auto& rows = const_cast<GameCore::Definition::WMDCollection&>(GameCore::Definitions::GetWMDDefinitions());
    for (const char* name : {"WMD_NUCLEAR_DEVICE", "WMD_THERMONUCLEAR_DEVICE"}) {
        auto row = std::make_unique<GameCore::Definition::WMD>();
        row->SetWeaponType(name);
        row->SetCollectionIndex(rows.GetCount());
        rows.push_back(std::move(row));
    }
    for (int id : {0, 1, 2}) {
        f.game.player_to_index[id] = f.game.player_to_id[id] = id;
        f.processor.players[id].valid = true;
        auto& player = f.game.players[id];
        player.game = &f.game;
        player.id = id;
        player.owned_wmds.reset(new GameCore::Player::WMDs(&player));
        player.m_pkWMDs = player.owned_wmds.get();
        player.EditWMDs().Initialize(&player);
    }
    f.game.lists.majors = {1, 0};
    auto& first = f.game.players[0].EditWMDs();
    auto& second = f.game.players[1].EditWMDs();
    auto& excluded = f.game.players[2].EditWMDs();
    const Type a{0}, b{1};
    check(first.GetWMDListSize() == 2 && first.GetAllWMDCounts() == 0, "definition-sized counter table");
    auto copy = first.GetWMDs();
    copy[0] = 3;
    using Reports = std::vector<std::pair<int, int>>;
    auto reports = std::make_shared<Reports>();
    GameCore::Cache::Dispatcher::Register(0x23f12549, [reports](unsigned, const auto* data, auto*) {
        reports->emplace_back(data->iData1, data->iData2);
    }, {});
    first.SetWeaponCount(Type{-1}, 7);
    first.ChangeWeaponCount(Type{-1}, 7);
    check(first.GetWeaponCount(a) == 0 && copy[0] == 3, "snapshot is independent and missing index ignored");

    first.SetWeaponCount(a, INT32_MAX);
    first.ChangeWeaponCount(Type(MakeHash("WMD_NUCLEAR_DEVICE")), 1);
    check(first.GetWeaponCount(a) == INT32_MIN && *reports == Reports{{0, 0}, {0, 0}}, "hashed type resolves before wrapping addition");
    first.SetWeaponCount(a, 0);

    GameEffects::Factories::EffectFactory<AdjustPlayerWMDCount> project;
    GameEffects::Factories::EffectFactory<AdjustGlobalWMDStockpile> congress;
    check(project.GetTypeId() == 0x395d47f7u && congress.GetTypeId() == 0x078df455u,
          "stock effect hashes");
    EffectBindings bindings;
    bindings.objects = &f.objects;
    bindings.modifiers.rows = {
        {MakeHash("COLLECTION_OWNER"), project.GetTypeId(), MakeHash("MODIFIER_PLAYER_CREATE_WMD")},
        {MakeHash("COLLECTION_OWNER"), congress.GetTypeId(), MakeHash("MODIFIER_PLAYERS_ADJUST_WMD_STOCKPILE")},
        {MakeHash("COLLECTION_OWNER"), MakeHash("EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE"),
         MakeHash("MODIFIER_CONGRESS_ATTACH_MODIFIER_TO_PLAYERTYPE")}};
    GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
    auto& system = effects.GetModifierSystem();
    const auto define = [&](const char* name, const char* type, GameEffects::ArgumentList args, bool once = false) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = name;
        def->type = MakeHash(type);
        def->arguments = std::move(args);
        def->permanent = def->run_once = once;
        system.AddModifierDefinition(def);
    };
    constexpr auto one = "PROJECT_COMPLETION_MODIFIER_CREATE_NUCLEAR_DEVICE";
    constexpr auto two = "PROJECT_COMPLETION_MODIFIER_CREATE_THERMONUCLEAR_DEVICE";
    define(one, "MODIFIER_PLAYER_CREATE_WMD", {{"Type", "WMD_NUCLEAR_DEVICE"}, {"Amount", "1"}}, true);
    define(two, "MODIFIER_PLAYER_CREATE_WMD", {{"Type", "WMD_THERMONUCLEAR_DEVICE"}, {"Amount", "1"}}, true);
    f.objects.rules[{Events::Source::project, 0}] = {MakeHash("PROJECT_BUILD_NUCLEAR_DEVICE"), {one}};
    f.objects.rules[{Events::Source::project, 1}] = {MakeHash("PROJECT_BUILD_THERMONUCLEAR_DEVICE"), {two}};
    Events::GameplayEvents handler{f.objects, system};
    auto& signals = f.game.GetSignals();
    handler.Listen(signals.project_completed.Subscribe([&](const auto* city, int index) {
        handler.OnProjectCompleted_AttachGameEffects(city, index);
    }));
    std::vector<int> order;
    handler.Listen(signals.wmd_count_changed.Subscribe([&](const auto* player, int index, int delta) {
        check(player == &f.game.players[0] && player->GetWMDs().GetWeaponCount(Type(index)) == delta,
              "count signal observes the write");
        order.push_back(index);
    }));
    handler.Listen(signals.wmd_built.Subscribe([&](auto* player, int delta) {
        check(player == &f.game.players[0], "project subject resolves city owner");
        order.push_back(10 + delta);
    }));
    std::array<Simulation::ProjectDefinition, 2> definitions{};
    Simulation::ProjectStats stats{{0, 0}};
    Simulation::ProjectProduction production{definitions, stats};
    f.city.districts.world = &f.cities;
    f.queue.effects.projects = &production;
    check(f.queue.PostCreateProject(1) && f.queue.PostCreateProject(0) &&
          first.GetWeaponCount(a) == 1 && first.GetWeaponCount(b) == 1 &&
          order == std::vector<int>{1, 11, 0, 11}, "both stock projects apply in count then built order");
    auto missing = f.create<AdjustPlayerWMDCount>({{"Type", "UNKNOWN"}, {"Amount", "2.75"}});
    check(!missing->SupportsRemove() && missing->Apply(f.recipient, 0) && !missing->Remove(f.recipient, 0) &&
          order == std::vector<int>{1, 11, 0, 11, 12} && first.GetAllWMDCounts() == 2,
          "unknown definition still emits the whole built amount");

    define("WC_RES_MEET_WMD_TARGET", "MODIFIER_CONGRESS_ATTACH_MODIFIER_TO_PLAYERTYPE",
           {{"ModifierId", "PLAYERS_EQUALIZE_WMD_COUNTS"}});
    define("WC_RES_WMD_BAN", "MODIFIER_CONGRESS_ATTACH_MODIFIER_TO_PLAYERTYPE",
           {{"ModifierId", "PLAYER_TARGET_WMD_BAN"}});
    define("PLAYERS_EQUALIZE_WMD_COUNTS", "MODIFIER_PLAYERS_ADJUST_WMD_STOCKPILE", {});
    define("PLAYER_TARGET_WMD_BAN", "MODIFIER_PLAYERS_ADJUST_WMD_STOCKPILE",
           {{"TargetOnly", "1"}, {"Amount", "0"}});
    EventRules rules{f.objects, system};
    Events::BindCongressObjects(rules, f.session);
    f.session.definitions = {{8, MakeHash("WC_RES_ARMS_CONTROL")}};
    f.session.definitions.front().effects = {{1, "WC_RES_MEET_WMD_TARGET"}, {2, "WC_RES_WMD_BAN"}};
    GameCore::Congress::Resolution vote(8, Simulation::Congress::TargetKind::player);
    vote.winner = 0;
    vote.options[0] = 1;
    vote.target->SetFinalTarget(1);
    second.SetWeaponCount(a, 4);
    excluded.SetWeaponCount(b, 9);
    struct Notices final : Simulation::NotificationEffects {
        using Notice = GameCore::Reporting::Notification::Instance;
        std::vector<unsigned> types;
        void Added(int player, const Notice& n) override {
            check(player == 1, "resolution target receives all stock notices");
            types.push_back(n.type);
        }
        void Activated(int, const Notice&, bool) override {}
        void Dismissed(int, const Notice&) override {}
        void LocalBlockingChanged(int, int) override {}
    } notices;
    using Simulation::DecisionType;
    Simulation::AutoDecision noticeDefinitions[]{
        {DecisionType(0xacf669bf), 1, false},
        {DecisionType(0x2e06a051), 1, false},
        {DecisionType(0xcbdbd67b), 1, false}};
    GameCore::XP2::Reporting::Notification::Manager manager;
    manager.Initialize(nullptr);
    Simulation::TurnNotifications binding{manager, notices};
    binding.update.automatic = noticeDefinitions;
    binding.update.configured_human = true;
    f.catalog.notifications[1] = &binding;
    reports->clear();
    f.session.ApplyResolution(vote);
    check(*reports == Reports{{1, 0}, {1, 1}, {0, 0}, {0, 1}} &&
          notices.types == std::vector<unsigned>{0x2e06a051, 0xacf669bf},
          "report equal slots too but notify only increases and decreases");
    check(first.GetWeaponCount(a) == 4 && first.GetWeaponCount(b) == 0 &&
          second.GetWeaponCount(a) == 4 && excluded.GetWeaponCount(b) == 9,
          "option one copies each target slot to alive majors only");
    f.session.RemoveEffects();
    vote.options[0] = 2;
    second.SetWeaponCount(b, 3);
    f.session.ApplyResolution(vote);
    f.session.RemoveEffects();
    check(notices.types.size() >= 3 && notices.types.at(2) == 0xcbdbd67b,
          "target-only stock notice");
    f.catalog.notifications[1] = nullptr;
    check(second.GetAllWMDCounts() == 0 && first.GetWeaponCount(a) == 4 &&
          excluded.GetWeaponCount(b) == 9 && order.size() == 5 && !f.gameplay.GetCallCount(),
          "option two clears only the target and neither option emits project signals or consumes RNG");
    auto set = f.create<AdjustGlobalWMDStockpile>({{"TargetOnly", "true"}, {"Amount", "-1.25"}});
    check(set->SupportsRemove() && set->Apply(f.recipient, 0) && !set->Remove(f.recipient, 0) &&
          first.GetWeaponCount(a) == -2 && first.GetWeaponCount(b) == -2,
          "base removal capability, rejected rollback and signed Q8 conversion");
    f.queue.effects.projects = nullptr;
}

void test_registered_modifiers() {
    using namespace Simulation::Modifiers;
    using GameCore::Utilities::MakeHash;
    Fixture f;
    GameCore::Player::Stats stats{f.roster.grants.treasury, f.council};
    f.upkeep.stats = &stats;
    EffectBindings bindings;
    const auto row = [&](const char* type, const char* effect) {
        bindings.modifiers.rows.push_back({MakeHash("COLLECTION_OWNER"), MakeHash(effect), MakeHash(type)});
    };
    row("MODIFIER_PLAYER_ADJUST_DIPLOMATIC_VICTORY_POINTS", AdjustPlayerDiplomaticVP::GetTypeName());
    row("MODIFIER_PLAYER_ADD_FAVOR", "EFFECT_ADD_PLAYER_FAVOR");
    row("MODIFIER_PLAYER_ADJUST_EXTRA_FAVOR_PER_TURN", "EFFECT_ADJUST_PLAYER_EXTRA_FAVOR_PER_TURN");
    row("MODIFIER_PLAYER_ADJUST_SUZERAIN_FAVOR_MULTIPLIER", "EFFECT_ADJUST_PLAYER_SUZERAIN_FAVOR_MULTIPLIER");
    row("MODIFIER_PLAYER_ADJUST_EMERGENCY_FAVOR_MODIFIER", "EFFECT_ADJUST_PLAYER_EMERGENCY_FAVOR_MODIFIER");
    GameEffects::Instance effects{f.objects.pool, std::move(bindings)};
    auto& system = effects.GetModifierSystem();
    auto player = f.objects.MakeObject(f.game.GetPlayer(0));
    const auto attach = [&](const char* id, const char* type, GameEffects::ArgumentList args) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = id;
        def->type = MakeHash(type);
        def->arguments = std::move(args);
        system.AddModifierDefinition(def);
        auto result = system.AttachModifier(player, id, true);
        check(!result.code && result.modifier && result.modifier->GetSubjects() == Objects{player}, id);
    };
    f.session.rules.suzerain = 1;
    f.session.alive_influence = {{0, -1}, {0, -1}};
    attach("DIPLO_POINTS", "MODIFIER_PLAYER_ADJUST_DIPLOMATIC_VICTORY_POINTS",
           {{"Amount", "3"}, {"Tooltip", "registered"}});
    check(stats.GetDiplomaticVictoryPoints().Value().AsInt() == 3, "registered product reaches active stats");
    attach("CIVIC_GRANT_FAVOR", "MODIFIER_PLAYER_ADD_FAVOR", {{"Amount", "50"}});
    attach("GOVCITYSTATES_ADJUST_FAVOR", "MODIFIER_PLAYER_ADJUST_EXTRA_FAVOR_PER_TURN", {{"Amount", "3"}});
    attach("ORSZAGHAZ_DOUBLE_FAVOR_SUZERAIN", "MODIFIER_PLAYER_ADJUST_SUZERAIN_FAVOR_MULTIPLIER", {{"Amount", "100"}});
    attach("TRAIT_EMERGENCY_FAVOR_MODIFIER", "MODIFIER_PLAYER_ADJUST_EMERGENCY_FAVOR_MODIFIER",
           {{"Amount", "100"}, {"Member", "1"}});
    check(f.council.favor == 50 && f.council.GetEmergencyMemberFavorModifier() == 100 &&
          f.council.GetDiplomaticFavorPerTurn(f.session, false).value_q8 == 7 * 256,
          "stock civic, building, wonder and trait rows share Congress state");
    system.ClearModifiers(player);
    check(stats.GetDiplomaticVictoryPoints().Value().AsInt() == 3 &&
          f.council.favor == 50 && f.council.GetEmergencyMemberFavorModifier() == 200 &&
          f.council.GetDiplomaticFavorPerTurn(f.session, false).value_q8 == 2 * 256 &&
          !f.gameplay.GetCallCount(), "teardown retains the grant and repeats the emergency amount");
}

void test_refund() {
    Fixture f;
    const auto& subject = f.recipient;
    auto& p = f.council;
    auto refund = f.create<AdjustPlayerFavorRefundForSuccessfulResolution>({{"Percent", "9"}});
    check(refund->Apply(subject, 0) && p.GetResolutionEffectRefundPercent(-1, 0) == 9 &&
          refund->Remove(subject, 0), "missing resolution still initializes");
    auto row = std::make_unique<GameCore::Definition::Resolution>();
    row->id = 0;
    row->type = "RESOLUTION_TEST";
    row->effects = {{1, "first"}, {2, "second"}};
    const_cast<GameCore::Definition::ResolutionCollection&>(
        GameCore::Definitions::GetResolutionDefinitions()).push_back(std::move(row));
    for (const auto& [option, text] : {std::pair{3, "3"}, {2, "2.00390625"}}) {
        refund = f.create<AdjustPlayerFavorRefundForSuccessfulResolution>(
            {{"ResolutionType", "RESOLUTION_TEST"}, {"WhichEffect", text}, {"Percent", "25.015625"}});
        check(refund->SupportsRemove() && refund->Apply(subject, 0) &&
              p.GetResolutionEffectRefundPercent(0, option) == 25 && refund->Remove(subject, 0) &&
              !p.GetResolutionEffectRefundPercent(0, option), "matching and unmatched resolution effects read Percent");
    }
}

} // namespace

int main() {
    test_victory_effect();
    test_emergency_favor();
    test_emergency_gold();
    test_favor_effects();
    test_culture_effects();
    test_refund();
    test_registered_modifiers();
    test_project_counters();
}

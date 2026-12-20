#include "GameCore/Exports/Player.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "Serialization/Stream.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "CostGroupFixture.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Economic/Shared/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <type_traits>

namespace {
using namespace Simulation::Components;
using RuleEntry = GameCore::Rules::Manager::Entry;
using GameCore::Utilities::MakeHash;
using Log = std::vector<std::string>;

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

struct Recorder final : GameCore::Player::Component::IInstance {
    Log& log;
    std::string name;
    Recorder(Log& log, std::string name) : log(log), name(name) { log.push_back("+" + name); }
    ~Recorder() override { log.push_back("-" + name); }
    void Initialize(GameCore::Player::IInstance* owner) override { parent = owner; Initialize(); }
    void Reset() override { log.push_back("reset " + name); }
    void Initialize() override { log.push_back("init " + name); }
    void InitializePostLoad() override { log.push_back("load " + name); }
    void Uninitialize() override { log.push_back("end " + name); }
};

struct GameRecorder final : GameCore::Game::Component::IInstance {
    Recorder record;
    GameRecorder(Log& log, std::string name) : record(log, std::move(name)) {}
    void Initialize(GameCore::Game::IInstance* game) override {
        parent = game;
        record.Initialize();
    }
    void Uninitialize() override { record.Uninitialize(); }
};

struct MapRecorder final : GameCore::Map::Component::IInstance {
    Recorder record;
    MapRecorder(GameCore::Map::IInstance* map, Log& log, std::string name)
        : IInstance(map), record(log, std::move(name)) {}
};

struct Parent : GameCore::XP2::Context::Instance {
    std::vector<Hash> groups;
    void RegisterComponents(Hash type) override {
        Context::RegisterComponents(type);
        GameCore::XP2::Context::Instance::RegisterComponents(type);
        groups.push_back(type);
    }
};

struct Fixture {
    Log log;
    std::vector<Group> groups;
    Parent parent;
    std::size_t game_requests = 0;
    GameCore::Game::CreateComponentFunc game_factory(std::string_view name) {
        ++game_requests;
        return [this, text = std::string(name)] { return new GameRecorder(log, text); };
    }
    Resolve resolve = [&](Group kind, std::string_view name) -> Factory {
        groups.push_back(kind);
        return [&, text = std::string(name)] { return std::make_unique<Recorder>(log,text); };
    };
};

void economic_rules() {
    namespace defs = GameCore::Definitions;
    namespace rows = GameCore::Definition;
    using Shared = GameCore::Rules::Economic::Shared::Instance;
    using GameCore::DistrictTypes;
    using GameCore::UnitTypes;
    using GameCore::BuildingTypes;
    using GameCore::Utilities::ScaleByPercentageInvertedClamped;
    Simulation::Test::DefinitionContext fixture;
    fixture.context.Initialize({}, {});
    fixture.context.m_pkDefinitions = std::make_unique<rows::Repository>();
    GameCore::Rules::Economic::Instance rules;
    auto& districts = const_cast<rows::DistrictCollection&>(defs::GetDistrictDefinitions());
    auto& buildings = const_cast<rows::BuildingCollection&>(defs::GetBuildingDefinitions());
    auto& units = const_cast<rows::UnitCollection&>(defs::GetUnitDefinitions());
    auto& speeds = const_cast<rows::GameSpeedCollection&>(defs::GetGameSpeedDefinitions());
    auto district_row = std::make_unique<rows::District>();
    auto building_row = std::make_unique<rows::Building>();
    auto unit_row = std::make_unique<rows::Unit>();
    auto& district = *district_row;
    auto& building = *building_row;
    auto& unit = *unit_row;
    district.SetDistrictType("DISTRICT_TEST");
    building.SetBuildingType("BUILDING_TEST");
    unit.SetUnitType("UNIT_TEST");
    districts.push_back(std::move(district_row));
    buildings.push_back(std::move(building_row));
    units.push_back(std::move(unit_row));
    const auto type = DistrictTypes(0);
    check(!Shared::GetDistrictCostGroup(type) && !Shared::GetBuildingCostGroup(BuildingTypes(0)) &&
          !Shared::GetUnitCostGroup(UnitTypes(0)), "absent cost properties");
    Simulation::Test::ResolveCostGroup(district, "Alpha");
    Simulation::Test::ResolveCostGroup(building, "Beta");
    Simulation::Test::ResolveCostGroup(unit, "COST_GROUP_HERO_CLAIM_PROJECTS");
    check(Shared::GetDistrictCostGroup(type) == 0xeedee991 &&
          Shared::GetBuildingCostGroup(BuildingTypes(0)) == 0xd05c54a2 &&
          Shared::GetUnitCostGroup(UnitTypes(0)) == 0xe044c835, "independent property lookups by collection");

    district.SetIsRequiresPopulation(true);
    check(!rules.IsPopulationDistrict(type) && !rules.IsPopulationDistrict(DistrictTypes(-1)) &&
          !rules.IsPopulationDistrict(DistrictTypes(1)), "population requirement and missing rows");
    district.SetHousing(1);
    check(rules.IsPopulationDistrict(type), "positive housing");
    district.SetHousing(-1);
    check(!rules.IsPopulationDistrict(type), "negative housing");
    district.SetIsAqueduct(true);
    check(rules.IsPopulationDistrict(type), "aqueduct");
    district.SetIsAqueduct(false);
    district.SetIsCityCenter(true);
    check(rules.IsPopulationDistrict(type), "city center");

    speeds.push_back(std::make_unique<rows::GameSpeed>());
    auto fast = std::make_unique<rows::GameSpeed>();
    fast->SetGameSpeedType("GAMESPEED_TEST");
    fast->SetCollectionIndex(1);
    fast->cost_multiplier = 150;
    fixture.config.EditGameValues().speed = fast->GetTypeHash();
    speeds.push_back(std::move(fast));
    check(rules.AdjustForGameSpeedInverted(-257) == -171 && rules.AdjustForGameSpeedInverted(257) == 171,
          "configured speed hash resolves to index before signed truncation");
    fixture.config.EditGameValues().speed = 1;
    auto& multiplier = speeds.m_Definitions[1]->cost_multiplier;
    multiplier = 1;
    check(rules.AdjustForGameSpeedInverted(INT32_MIN) == -INT32_MAX &&
          rules.AdjustForGameSpeedInverted(INT32_MAX) == INT32_MAX, "64-bit numerator and symmetric clamp");
    multiplier = 0;
    check(rules.AdjustForGameSpeedInverted(INT32_MIN) == INT32_MIN, "zero multiplier bypasses clamp");
    multiplier = -50;
    check(rules.AdjustForGameSpeedInverted(9) == 9 && ScaleByPercentageInvertedClamped(9,-50) == -18 &&
          ScaleByPercentageInvertedClamped(INT32_MIN,0) == -INT32_MAX, "rule guard versus direct helper");
}

void emergency_favor() {
    using GameCore::Context::Globals;
    using GameCore::PlayerTypes;
    constexpr auto player = PlayerTypes(3);
    GameCore::Rules::Economic::Instance rules;
    check(!Globals::GetParameters() && rules.GetPlayerFavorForTargetSucceedEmergency(PlayerTypes(-1)) == 0,
          "absent target exits before reading global parameters");
    Simulation::Test::DefinitionContext context;
    GameCore::Game::GlobalParameters parameters;
    Globals::ms_pkParameters = &parameters;
    Context parent;
    Game game(parent, {});
    context.game.components = &game;
    context.gameplay.Initialize(77);
    check(rules.GetFavorForEmergency() == 50 &&
          rules.GetPlayerFavorForMemberSucceedEmergency(PlayerTypes(-1)) == 50 &&
          rules.GetPlayerFavorForTargetSucceedEmergency(player) == 50, "base favor without player manager");

    GameCore::Congress::Manager session;
    game.players.SetInstance(new PlayerManager);
    auto& roster = *game.players.Edit();
    GameCore::Player::Congress::Register(roster, "Congress", [&] {
        return new Simulation::Congress::PlayerBinding(session);
    });
    auto& owner = roster.roster[3];
    owner.AddComponent(roster.entries.at(roster.congress_index).m_kCreator());
    owner.EditComponentByIndex(roster.congress_index)->InitializePlayer(3);
    auto& ballot = session.players.at(3);
    ballot.ChangeEmergencyMemberFavorModifier(15);
    ballot.ChangeEmergencyTargetFavorModifier(-125);
    check(rules.GetPlayerFavorForMemberSucceedEmergency(player) == 57 &&
          rules.GetPlayerFavorForTargetSucceedEmergency(player) == -12,
          "separate live modifiers truncate toward zero");
    ballot.ChangeEmergencyMemberFavorModifier(0x40000000 - 115);
    check(rules.GetPlayerFavorForMemberSucceedEmergency(player) == -21474836 &&
          rules.GetPlayerFavorForTargetSucceedEmergency(PlayerTypes(-1)) == 0 &&
          !ballot.favor && context.gameplay.seed == 77 && !context.gameplay.calls,
          "32-bit product wraps before signed division, queries do not pay favor or draw");
    Globals::ms_pkParameters = nullptr;
    context.game.components = nullptr;
}

void player_registry_entries() {
    using Manager = GameCore::Player::Manager;
    auto verify = []<class Entry>() {
        Entry entry;
        check(entry.m_szID.IsEmpty() && !entry.m_kCreator, "empty name and factory before registration");
        entry.m_uiID = MakeHash("original");
        entry.m_szID = "original";
        int calls = 0;
        std::weak_ptr<int> capture;
        {
            auto held = std::make_shared<int>(1);
            capture = held;
            entry.m_kCreator = [held, &calls] { calls += *held; return nullptr; };
        }
        {
            const Entry copy(entry);
            const auto* buffer = entry.m_szID.c_str();
            Entry moved(std::move(entry));
            check(!calls && moved.m_uiID == MakeHash("original") && moved.m_szID.c_str() == buffer &&
                  entry.m_szID.IsEmpty() && copy.m_szID.c_str() != buffer && copy.m_szID == "original",
                  "move transfers the name buffer and copy owns separate storage");
            check(!copy.m_kCreator() && !moved.m_kCreator() && calls == 2,
                  "copy and move preserve callable state and null products");
        }
        check(capture.expired(), "registration destruction releases the last capture");
    };
    verify.operator()<Manager::PlayerComponentEntry>();
    verify.operator()<Manager::AIPlayerComponentEntry>();

    PlayerManager manager;
    std::weak_ptr<int> old;
    {
        auto held = std::make_shared<int>();
        old = held;
        manager.RegisterComponent("ordinary", [held] { return nullptr; });
        manager.RegisterAIComponent("ai", [held] { return nullptr; });
    }
    check(manager.RegisterComponent(nullptr, {}) == UINT32_MAX &&
          manager.RegisterAIComponent(nullptr, {}) == UINT32_MAX &&
          manager.RegisterComponent("ordinary", {}) == 0 && !old.expired() &&
          manager.RegisterAIComponent("ai", {}) == 0 && old.expired() &&
          manager.entries.size() == 1 && manager.ai_entries.size() == 1,
          "null IDs leave both registries alone and replacements release captures independently");
}

void player_default_factories() {
    Simulation::Test::DefinitionContext fixture;
    fixture.context.Initialize({}, {});
    fixture.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& rows = const_cast<GameCore::Definition::GovernmentBonusNameCollection&>(
        GameCore::Definitions::GetGovernmentBonusNameDefinitions());
    for (auto* name : {"BONUS_B", "BONUS_A"}) {
        auto row = std::make_unique<GameCore::Definition::GovernmentBonusName>();
        row->SetGovernmentBonusType(name);
        row->SetCollectionIndex(rows.GetCount());
        rows.push_back(std::move(row));
    }
    Context parent;
    GameCore::XP2::Game::Instance game(parent, {});
    auto& manager = game.CreatePlayerManager();
    auto& init = fixture.game;
    init.components = &game;
    init.InitializePlayerManager();
    auto* first = init.AllocateInstance(3);
    const auto& slot = manager.roster[3];
    auto* bonuses = GameCore::Player::Bonuses::Get(manager, slot);
    check(bonuses && !bonuses->m_pPlayer && bonuses->FlatBonuses().size() == 2 &&
          bonuses->GetTypeHash(0) == MakeHash("BONUS_B") &&
          bonuses->GetTypeHash(1) == MakeHash("BONUS_A") &&
          bonuses->GetTypeIndex(MakeHash("BONUS_A")) == 1 &&
          GameCore::Player::Governors::Get(manager, slot) && GameCore::Player::Congress::Get(manager, slot) &&
          &GameCore::AI::Governors::Get(slot) == slot.GetAIComponentByIndex(0),
          "XP2 defaults create all four products before initialization and preserve bonus definition order");
    auto* previous = std::exchange(GameCore::Context::Globals::ms_pkCurrentGame, &game);
    const auto id = GameCore::PlayerTypes{3};
    const auto* byId = &GameCore::AI::Governors::Get(id);
    auto* edit = &GameCore::AI::Governors::Edit(id);
    GameCore::Context::Globals::ms_pkCurrentGame = previous;
    check(byId == edit && edit == slot.GetAIComponentByIndex(0), "active game resolves both player ID overloads");
    init.DeallocateInstance(3, first);
    check(!slot.GetComponentCount() && !slot.GetAIComponentCount(), "default products released on removal");
    init.AllocateInstance(3);
    check(slot.GetComponentCount() == 3 && slot.GetAIComponentCount() == 1 &&
          GameCore::Player::Bonuses::Get(manager, slot)->FlatBonuses().size() == 2,
          "all default products recreated from retained factories");
    init.UninitializePlayerManager();
    init.components = nullptr;
}

void game_registry_entries() {
    using Instance = GameCore::Game::Instance;
    using Pairing = GameCore::ObjectPairing::Manager;
    using Product = GameCore::Game::Component::IInstance;
    static_assert(std::is_same_v<decltype(&Instance::RegisterComponent),
                  unsigned int (Instance::*)(const char*, GameCore::Game::CreateComponentFunc)>);
    static_assert(std::is_same_v<decltype(Instance::ComponentEntry::m_kCreator), std::function<Product*()>>);

    Fixture f;
    Game game(f.parent, f.resolve);
    check(game.RegisterComponent(nullptr, {}) == UINT32_MAX && game.m_kComponentRegistry.empty(),
          "a missing identifier leaves the game registry empty");
    Instance::ComponentEntry fresh;
    check(fresh.m_szID.IsEmpty() && !fresh.m_kCreator, "entry starts with empty name and creator");

    int calls = 0;
    std::weak_ptr<int> lifetime;
    {
        auto held = std::make_shared<int>(1);
        lifetime = held;
        Pairing::RegisterComponent(game, "ObjectPairing", [held, &calls] {
            calls += *held;
            return Pairing::CreateComponent().release();
        });
    }
    {
        const auto& row = game.m_kComponentRegistry.front();
        Instance::ComponentEntry copy(row);
        const auto* text = copy.m_szID.c_str();
        Instance::ComponentEntry moved(std::move(copy));
        check(row.m_uiID == MakeHash("ObjectPairing") && moved.m_uiID == row.m_uiID &&
              row.m_szID.c_str() != text && moved.m_szID.c_str() == text && copy.m_szID.IsEmpty() &&
              moved.m_szID == row.m_szID && !calls, "copy owns a distinct string and move transfers it");
        std::unique_ptr<Product> probe(moved.m_kCreator());
        check(dynamic_cast<Pairing*>(probe.get()) && calls == 1, "moved creator constructs a real pairing manager");
    }
    game.resolve_map = [&](std::string_view name) {
        return [&, text = std::string(name)](auto* parent) { return std::make_unique<MapRecorder>(parent, f.log, text); };
    };
    game.CreateComponents();
    auto* pairs = Pairing::Edit(game);
    check(calls == 2 && pairs && !pairs->parent && game.GetComponentByName("ObjectPairing") == pairs,
          "registered creator remains independent of the moved copy");
    game.InitializeComponents();
    const Pairing::Key parent{GameCore::PlayerTypes(2), 36, Pairing::Key::UNIT};
    const Pairing::Key child{GameCore::PlayerTypes(2), 8, Pairing::Key::CITY};
    check(pairs->parent == &game && pairs->AddChild(parent, child) && !pairs->AddChild(parent, child) &&
          pairs->GetParent(child) == parent, "typed initialization and live pairing");
    check(game.RegisterComponent("ObjectPairing", {}) == 0 && lifetime.expired() &&
          game.m_kComponentRegistry.size() == 1 && !game.m_kComponentRegistry.front().m_kCreator &&
          Pairing::Get(game) == pairs && pairs->GetNumChildren(parent) == 1,
          "replacing the creator releases its capture without touching the existing pair");
    game.UninitializeComponents();
    check(!pairs->GetNumChildren(parent) && pairs->GetParent(child) == Pairing::invalid &&
          !game.gameplay.calls, "shutdown resets live pairs without drawing gameplay RNG");
}

void game_registry_replacement() {
    using Instance = GameCore::Game::Instance;
    using Product = GameCore::Game::Component::IInstance;
    // Distinct names with the same XP2 CRC.
    const char* first = "Gamef80df1102775edc2";
    const char* second = "Game1f9e8162634104d8";
    check(MakeHash(first) == 0x9f890f15 && MakeHash(second) == MakeHash(first), "collision fixture");
    Fixture f;
    Instance game;
    check(game.RegisterComponent(first, f.game_factory("original")) == 0, "first registration");
    struct Rejected {};
    struct ThrowOnCopy {
        ThrowOnCopy() = default;
        ThrowOnCopy(const ThrowOnCopy&) { throw Rejected{}; }
        ThrowOnCopy(ThrowOnCopy&&) = default;
        Product* operator()() const { return nullptr; }
    };
    for (const auto* name : {second, "another"}) {
        try {
            game.RegisterComponent(name, ThrowOnCopy{});
            throw std::runtime_error("registration moved the supplied creator instead of copying it");
        } catch (Rejected) {}
    }
    const auto& row = game.m_kComponentRegistry.front();
    check(game.m_kComponentRegistry.size() == 1 && row.m_szID == second && row.m_uiID == MakeHash(first),
          "failed replacement writes the name first and failed insertion leaves no new slot");
    std::unique_ptr<Product> product(row.m_kCreator());
    product->DoTurn();
    product->Update();
    check(f.log == Log{"+original"}, "original creator survives failed copy and default callbacks are empty");
    check(game.RegisterComponent(first, f.game_factory("new")) == 0 && row.m_szID == first,
          "a collision reuses the slot and restores the full registration name");
    std::unique_ptr<Product> replacement(row.m_kCreator());
    check(f.log == Log{"+original", "+new"}, "replacement keeps the prior product alive");
}

void registry_copies() {
    Fixture f;
    Game game(f.parent, f.resolve);
    const auto make = f.resolve(Group::rule, "copy");
    auto& rules = GameCore::Rules::Manager::Get(game);
    rules.Register("original", make);
    rules.CreateRules();
    auto& source = rules.entries.front();
    const RuleEntry copy = source;
    source.name.clear();
    source.hash = 0;
    source.create = {};
    check(copy.GetInstance() && copy.GetInstance() == source.GetInstance() &&
          copy.name == "original" && copy.hash == MakeHash("original") && copy.create,
          "rule copies share the instance and copy registration metadata");
    auto slot = std::make_shared<RuleSlot>();
    auto* product = copy.create(slot);
    check(product && product == slot->instance.get() && f.log.back() == "+copy",
          "copied supplied creator remains callable");
    f.log.clear();
    GameCore::Rules::Manager::Set(game, &rules);
    check(&GameCore::Rules::Manager::Get(game) == &rules && f.log.empty(), "same rules remain installed");
    auto* replacement = new GameCore::Rules::Manager;
    GameCore::Rules::Manager::Set(game, replacement);
    check(f.log == Log{"end copy", "-copy"} && !copy.GetInstance() &&
          &GameCore::Rules::Manager::Get(game) == replacement, "replacement shuts down and deletes old rules");
    GameCore::Rules::Manager::Set(game, nullptr);
    GameCore::Rules::Manager::Set(game, nullptr);
    check(!game.rules, "detached rule manager");
    GameCore::Rules::Manager::Create(game);
    check(game.rules && game.rules->entries.empty(), "manager can be recreated after detach");
}

void rules() {
    GameCore::Rules::Units::Instance units;
    units.last_read_version = UINT32_MAX;
    units.Initialize();
    check(!units.last_read_version, "fresh unit rules clear the version");
    const auto version = [](auto rule, Hash id) {
        check(!rule.last_read_version && rule.GetID() == id && rule.IsKindOf(0) && !rule.IsFinalKindOf(0) &&
              rule.IsKindOf(id) && rule.IsFinalKindOf(id) && !rule.IsKindOf(id + 1) &&
              !rule.IsFinalKindOf(id + 1), "new rule identity and version");
        rule.last_read_version = 42;
        rule.InitializePostLoad();
        check(rule.last_read_version == 42, "post-load preserves the version");
        rule.Initialize();
        check(!rule.last_read_version, "fresh rules clear the last read version");
    };
    version(GameCore::Rules::Units::Instance{}, 0xe11b4906);
    version(GameCore::Rules::Economic::Instance{}, 0xe2d56ff4);
    GameCore::Rules::Districts::Instance districts;
    check(districts.replaces.empty() && districts.capture.empty() && districts.yields.empty(),
          "fresh shared district bindings are empty");
    version(districts, 0xd3def9cc);
    version(GameCore::Rules::Improvements::Instance{}, 0xd23c514a);
    version(GameCore::Rules::Yields::Instance{}, 0x83626bbf);

    Fixture f;
    Game game(f.parent, f.resolve);
    auto& builtin = GameCore::Rules::Manager::Get(game);
    check(&builtin == game.rules.get() && !GameCore::Rules::Units::Instance::Get(builtin), "rule services belong to their game");
    using GameCore::Rules::IInstance;
    using GameCore::Rules::Manager;
    static_assert(std::is_abstract_v<IInstance>);
    RuleEntry empty;
    check(!empty.GetInstance() && !empty.hash && empty.name.empty() && !empty.create,
          "empty registration defaults");
    struct Builtin {
        const char* name;
        IInstance* (*create)(const std::shared_ptr<RuleSlot>&);
        Hash id;
    };
    const Builtin services[] = {
        {"BUILDINGS", GameCore::Rules::Buildings::Create, 0x216c57b7},
        {"CIVICS", GameCore::Rules::Civics::Create, 0x2a09e61f},
        {"CIVILIZATIONS", GameCore::Rules::Civilizations::Create, 0x2ea66215},
        {"ERA", GameCore::Rules::Era::Create, 0xffb92716},
        {"GOVERNMENTS", GameCore::Rules::Governments::Create, 0xbf8f7586},
        {"RELIGIONS", GameCore::Rules::Religions::Create, 0x64423157},
        {"TECHS", GameCore::Rules::Techs::Create, 0xe09a3f3c},
        {"DISTRICTS", GameCore::Rules::Districts::Create, 0xd3def9cc},
        {"ECONOMIC", GameCore::Rules::Economic::Create, 0xe2d56ff4},
        {"IMPROVEMENT", GameCore::Rules::Improvements::Create, 0xd23c514a},
        {"UNITS", GameCore::Rules::Units::Create, 0xe11b4906},
        {"YIELDS", GameCore::Rules::Yields::Create, 0x83626bbf},
        {"DIPLOMACY", GameCore::Rules::Diplomacy::Create, 0xfc731e25},
        {"PLAYERS", GameCore::Rules::Players::Create, 0xe6f44243},
        {"COMBAT", GameCore::Rules::Combat::Create, 0x8256dbe1},
        {"MOVEMENT", GameCore::Rules::Movement::Create, 0xcd11f644},
        {"ESPIONAGE", GameCore::Rules::Espionage::Create, 0x34668093},
    };
    Game second(f.parent, f.resolve);
    auto& other = Manager::Get(second);
    for (const auto& service : services) {
        builtin.Register(service.name, {});
        other.Register(service.name, {});
    }
    Manager::Create(game);
    check(game.rules.get() == &builtin && builtin.entries.size() == std::size(services),
          "repeated manager creation preserves registrations");
    builtin.CreateRules();
    other.Initialize();
    std::vector<Component*> first;
    for (std::size_t i = 0; i < std::size(services); ++i) {
        auto& entry = builtin.entries[i];
        const auto& service = services[i];
        auto* instance = service.create(entry.slot);
        check(instance && instance == entry.GetInstance() && instance->GetID() == service.id &&
              instance != other.GetRules(entry.hash), "factory returns this game's live rule");
        first.push_back(instance);
        auto fresh = std::make_shared<RuleSlot>();
        auto* direct = service.create(fresh);
        check(direct != instance && direct == fresh->instance.get() && service.create(fresh) == direct,
              "factory publishes once into a vacant slot");
        direct->Uninitialize();
        check(!fresh->instance && service.create(fresh)->GetID() == service.id,
              "direct release permits reconstruction");
    }
    auto* live = GameCore::Rules::Units::Instance::Get(builtin);
    check(live, "unit rule is available before initialization");
    live->last_read_version = 17;
    const RuleEntry copy = builtin.entries.front();
    RuleEntry moved = copy;
    RuleEntry destination(std::move(moved));
    check(destination.GetInstance() == copy.GetInstance() && destination.hash == copy.hash &&
          destination.name == copy.name && destination.create, "moving a live registration preserves its fields");
    builtin.Register("UNITS", {});
    builtin.CreateRules();
    for (std::size_t i = 0; i < first.size(); ++i)
        check(first[i] == builtin.entries[i].GetInstance(), "repeat creation preserves all identities");
    check(live->last_read_version == 17, "repeat creation skips initialization");
    check(GameCore::Rules::Districts::Instance::Get(builtin) && GameCore::Rules::Districts::Instance::Get(builtin) == builtin.GetRules(MakeHash("DISTRICTS")),
          "DISTRICTS rule instance");
    check(GameCore::Rules::Economic::Instance::Get(builtin) && GameCore::Rules::Economic::Instance::Get(builtin) == builtin.GetRules(MakeHash("ECONOMIC")),
          "ECONOMIC rule instance");
    check(GameCore::Rules::Improvements::Instance::Get(builtin) && GameCore::Rules::Improvements::Instance::Get(builtin) == builtin.GetRules(MakeHash("IMPROVEMENT")),
          "IMPROVEMENT rule instance");
    check(GameCore::Rules::Units::Instance::Get(builtin) && GameCore::Rules::Units::Instance::Get(builtin) == builtin.GetRules(MakeHash("UNITS")),
          "UNITS rule instance");
    check(GameCore::Rules::Yields::Instance::Get(builtin) && GameCore::Rules::Yields::Instance::Get(builtin) == builtin.GetRules(MakeHash("YIELDS")),
          "YIELDS rule instance");
    const auto* other_units = GameCore::Rules::Units::Instance::Get(other);
    for (const auto& entry : builtin.entries) {
        const RuleEntry copy = entry;
        entry.GetInstance()->Uninitialize();
        check(!copy.GetInstance() && !builtin.GetRules(entry.hash),
              "rule shutdown clears the game slot and copied registration");
    }
    units.Uninitialize();
    check(other_units && GameCore::Rules::Units::Instance::Get(other) == other_units,
          "unbound and foreign rules leave this game alone");
    builtin.CreateRules();
    const RuleEntry restored = builtin.entries.front();
    check(restored.GetInstance() && copy.GetInstance() == restored.GetInstance() &&
          !GameCore::Rules::Units::Instance::Get(builtin)->last_read_version,
          "reconstruction uses the same slot and a fresh version");
    builtin.UninitializeRules();
    check(!restored.GetInstance() && !GameCore::Rules::Units::Instance::Get(builtin),
          "manager shutdown releases live rules even with a registration copy");

    struct Failing final : Component {
        explicit Failing(bool fail) {
            if (fail) throw std::runtime_error("construction failed");
        }
    };
    int calls = 0;
    Manager retry;
    retry.Register("CIVICS", {});
    retry.Register("UNITS", [&] { return std::make_unique<Failing>(++calls != 2); });
    retry.Register("YIELDS", {});
    const auto attempt = [&] {
        try {
            retry.CreateRules();
        } catch (const std::runtime_error&) {
            return;
        }
        throw std::runtime_error("failed constructor did not propagate");
    };
    attempt();
    auto* prior = retry.GetRules(MakeHash("CIVICS"));
    check(prior && calls == 1 && !retry.GetRules(MakeHash("UNITS")) && !retry.GetRules(MakeHash("YIELDS")),
          "failed construction publishes nothing and stops later calls");
    retry.CreateRules();
    auto* supplied = retry.GetRules(MakeHash("UNITS"));
    check(calls == 2 && dynamic_cast<Failing*>(supplied) && retry.GetRules(MakeHash("YIELDS")),
          "supplied creator overrides the built-in and can retry");
    attempt();
    check(calls == 3 && retry.GetRules(MakeHash("CIVICS")) == prior && retry.GetRules(MakeHash("UNITS")) == supplied,
          "supplied creator runs on every pass and throws before replacing the live product");

    retry.Register("UNITS", {});
    retry.CreateRules();
    check(GameCore::Rules::Units::Instance::Get(retry) && calls == 3,
          "restoring a built-in replaces an unrelated supplied component");

    GameCore::Rules::Manager rules;
    const auto make = [&](const char* name) { return f.resolve(Group::rule,name); };
    rules.Register(nullptr, {});
    rules.Register("A", make("old"));
    rules.Register("B", [] { return std::unique_ptr<Component>{}; });
    rules.Register("C", make("C"));
    rules.Register("A", make("A"));
    check(rules.entries.size() == 3 && !rules.GetRules(MakeHash("A")) &&
          !rules.GetRules(MakeHash("none")), "uncreated and unknown rules");
    rules.CreateRules();
    check(f.log == Log{"+A","+C"} && rules.GetRules(MakeHash("A")) == rules.entries[0].GetInstance() &&
          !rules.GetRules(MakeHash("B")), "create in registration order including empty return");
    rules.InitializeRules();
    rules.InitializePostLoad();
    rules.UninitializeRules();
    check(f.log == Log{"+A","+C","init A","init C","load A","load C","end A","end C","-C","-A"} &&
          rules.entries.empty(), "forward callbacks and reverse destruction");
    f.log.clear();
    rules.Register("X", make("X"));
    rules.Register("Y", make("Y"));
    rules.Initialize();
    rules.Uninitialize();
    check(f.log == Log{"+X","+Y","init X","init Y","end X","end Y","-Y","-X"},
          "all factories before initialization");
}

void core_lifetime() {
    using GameCore::Interfaces::ICore;
    static_assert(std::is_abstract_v<ICore>);
    struct Derived final : ICore {
        explicit Derived(int& count) : count(count) {}
        ~Derived() override { ++count; }
        bool IsKindOf(unsigned type) const override { return type == 0; }
        bool IsFinalKindOf(unsigned type) const override { return type == 0; }
        int& count;
    };
    int count = 0;
    std::unique_ptr<ICore> core = std::make_unique<Derived>(count);
    core.reset();
    check(count == 1, "virtual destruction through the core interface");
}

void game_container() {
    static_assert(std::is_abstract_v<GameCore::Game::IInstance>);
    Log log;
    {
        Context context;
        std::unique_ptr<GameCore::Game::IInstance> game = std::make_unique<Game>(context, Resolve{});
        check(game->live.empty(), "game interface starts with an empty component array");
        game->AddComponent(std::make_unique<GameRecorder>(log, "one"), "First");
        game->AddComponent(std::make_unique<GameRecorder>(log, "two"), "Second");
        log.clear();
        std::unique_ptr<GameCore::Interfaces::ICore> core = std::move(game);
        core.reset();
        check(log == Log{"-two", "-one"}, "game interface owns components through core destruction");
        log.clear();
    }
    {
        CoreComponentContainer<GameCore::Game::Component::IInstance> components;
        check(components.live.empty() && !components.GetComponentByName("missing"), "empty container");
        auto add = [&](const char* name, const char* tag) {
            components.AddComponent(std::make_unique<GameRecorder>(log, tag), name);
        };
        add(nullptr, "anonymous");
        add("A", "first");
        add("A", "second");
        const std::string prefix(255, 'x'), full = prefix + 'y';
        add(full.c_str(), "long");
        components.AddComponent(nullptr, "absent");
        add("absent", "shadowed");
        const auto& live = components.live;
        check(live.size() == 6 && !live[0].hash && std::string_view(live[0].name.data()) == "Unknown" &&
              components.GetComponentByName("Unknown") == live[0].instance.get() &&
              components.GetComponentByName("A") == live[1].instance.get() &&
              live[2].hash == MakeHash("A"), "append duplicates and find the first");
        check(!components.GetComponentByName(nullptr) && !components.GetComponentByName("a") &&
              !components.GetComponentByName("absent") && !components.GetComponentByName(full.c_str()) &&
              components.GetComponentByName(prefix.c_str()) == live[3].instance.get() &&
              live[3].hash == MakeHash(full.c_str()), "nulls, exact name and untruncated hash");
        components.live[1].name[2] = 'x';
        check(components.GetComponentByName("A") == live[1].instance.get(),
              "native component name stops at the first NUL");
        log.clear();
    }
    check(log == Log{"-shadowed", "-long", "-second", "-first", "-anonymous"},
          "container releases owned components in reverse");
}

struct SyncTrace : Simulation::ArchiveSync {
    Log trace;
    std::size_t reject = 0;
    struct Rejected {};

    void Attach(FAutoArchive& archive) override {
        check(archive.owner && archive.variables.empty(), "empty game archive at registration");
        trace.emplace_back(archive.getHeader().m_typeName.c_str());
    }
    void Register(FAutoArchive& archive, const FAutoArchive::Variable& field) override {
        if (archive.variables.size() == reject) throw Rejected{};
        check(field.value && !field.dirty, "archive field bound before edits");
        trace.emplace_back(field.name);
    }
    void SetID(FAutoArchive& archive) override {
        check(archive.GetID() == 0x4ffff && archive.variables.size() == 6 &&
              archive.variables[2].dirty, "archive identity follows RNG edit");
        trace.emplace_back("ID");
        if (reject == 7) throw Rejected{};
    }
    void Release(FAutoArchive&, const FAutoArchive::Variable& field) noexcept override {
        trace.push_back("-" + std::string(field.name));
    }
    void Detach(FAutoArchive& archive) noexcept override {
        trace.emplace_back(archive.variables.empty() ? "detach" : "still registered");
    }
};

void archive_lifetime() {
    Simulation::Test::ConstructionFixture host;
    SyncTrace sync;
    Context parent;
    parent.sync = &sync;
    host.map_rng.Initialize(143);
    const Log names{"m_iCurrentTurn", "m_iMaxTurns", "m_kSyncRandom", "m_kKeyedParameters",
                    "m_kProperties", "m_gamePaused"};
    {
        Game owner(parent, {}, host.config, host.map_rng, host);
        auto& state = *owner.state;
        const auto& fields = state.archive.variables;
        check(state.archive.owner == &owner && state.archive.header.m_typeName == "Game::Instance" &&
              fields[0].value == &state.processor.turn && fields[1].value == &state.game.max_turns &&
              fields[2].value == &state.gameplay && fields[3].value == &state.keyed_parameters &&
              fields[4].value == &state.game.properties && fields[5].value == &state.pause.paused &&
              state.processor.turn == 1 && state.game.max_turns == 0 && state.keyed_parameters.empty() &&
              state.game.properties.empty() && !state.pause.paused && state.gameplay.sync &&
              !state.gameplay.calls, "ordered archive binds live game fields without a draw");
        state.gameplay_changed = false;
        check(!fields[2].dirty && &owner.EditSyncRandom() == &state.gameplay && fields[2].dirty,
              "native game edits the archived gameplay stream");
        state.gameplay_changed = false;
        Simulation::Initialization::EditGameplay(state.game);
        check(fields[2].dirty && !fields[3].dirty && !state.gameplay.calls, "editing marks only RNG");
        auto payload = [&](std::string label) {
            return std::shared_ptr<Simulation::PlotYield::PropertyMap>(new Simulation::PlotYield::PropertyMap,
                [&, label](auto* map) { delete map; sync.trace.push_back(label); });
        };
        state.keyed_parameters.scalars[7].Set(123);
        state.keyed_parameters.arrays[7].entries = payload("keyed");
        check(&state.keyed_parameters.manager == &state.default_variants &&
              state.keyed_parameters.scalars[7].bits == 123 && state.keyed_parameters.arrays[7].entries,
              "ordinary scalar and array values can share the same key");
        state.game.properties[1].entries = payload("typed");
        owner.AddComponent(std::make_unique<GameRecorder>(sync.trace, "component"), "live");
    }
    check(sync.trace == Log{"Game::Instance", "m_iCurrentTurn", "m_iMaxTurns", "m_kSyncRandom",
          "m_kKeyedParameters", "m_kProperties", "m_gamePaused", "ID", "+component",
          "-m_gamePaused", "-m_kProperties", "typed", "-m_kKeyedParameters", "keyed",
          "-m_kSyncRandom", "-m_iMaxTurns", "-m_iCurrentTurn", "detach", "-component"},
          "release each registration before its payload and detach before base components");
    for (std::size_t fail = 1; fail <= 7; ++fail) {
        sync.trace.clear();
        sync.reject = fail;
        try {
            Game owner(parent, {}, host.config, host.map_rng, host);
            throw std::runtime_error("constructor ignored registration rejection");
        } catch (SyncTrace::Rejected) {}
        Log expected{"Game::Instance"};
        for (std::size_t i = 0; i < fail - 1; ++i) expected.push_back(names[i]);
        if (fail == 7) expected.push_back("ID");
        for (std::size_t i = fail - 1; i; --i) expected.push_back("-" + names[i - 1]);
        expected.push_back("detach");
        check(sync.trace == expected, "failed construction unwinds only completed registrations");
    }
    check(host.map_rng.seed == 143 && !host.map_rng.calls, "map RNG remains external");
}

void manager_storage() {
    Simulation::Test::ConstructionFixture host;
    Context parent;
    Log log;
    Game owner(parent, {}, host.config, host.map_rng, host);
    auto& game = owner.state->game;
    auto* manager = new PlayerManager;
    const auto& data = *manager->storage;
    check(!data.initialized && data.allocation.empty() && data.defaults.empty() &&
          data.lists.alive.empty() && data.lists.ever_alive.empty() && data.lists.majors.empty() &&
          data.lists.ever_majors.empty() && data.lists.minors.empty() && data.lists.ever_minors.empty() &&
          data.lists.barbarians.empty() && data.lists.free.empty() && data.lists.teams.empty(),
          "player manager starts with empty allocation, membership and default properties");
    manager->storage->defaults[9].Set(13);
    owner.players.SetInstance(manager);
    game.InitializePlayerManager();
    check(manager->storage->defaults.at(9).bits == 13 &&
          &manager->storage->players == &game.players && &manager->storage->scratch == &game.scratch_player &&
          &manager->storage->lists == &game.lists && &manager->storage->allocation == &game.allocation &&
          manager->storage->to_index.data() == game.GetPlayerToIndex() &&
          manager->storage->to_id.data() == game.GetPlayerToID(), "initializer views manager storage");
    for (Id id : {5, 6, 64, 2}) {
        game.AllocateInstance(id);
        manager->roster[id].AddComponent(new Recorder(log, std::to_string(id)));
    }
    game.DeallocateInstance(6, game.GetPlayer(6));
    auto* governors = GameCore::AI::Governors::Create();
    manager->roster[2].AddComponent(governors);
    governors->Initialize(&manager->roster[2]);
    check(governors->boundTo(game.players[2]), "registered AI listens before manager detachment");
    game.lists.alive = game.processor.alive_order = {5, 2};
    game.EditTeamPlayers(GameCore::TeamTypes(1)) = {&game.players[2]};
    game.player_lifecycle.destroy = [&](auto kind, auto& player) {
        if (kind == Simulation::Initialization::PlayerManagerKind::trade && player.id == 2 &&
            governors->boundTo(player)) log.push_back("still listening");
        if (kind == Simulation::Initialization::PlayerManagerKind::trade)
            log.push_back(game.lists.alive.empty() && game.lists.teams.empty() &&
                          game.GetPlayerToIndex()[player.id] == -1
                          ? "destroy " + std::to_string(player.id) : "stale membership");
    };
    manager->storage->defaults[5].entries = std::shared_ptr<Simulation::PlotYield::PropertyMap>(
        new Simulation::PlotYield::PropertyMap, [&](auto* map) {
            delete map;
            log.push_back(owner.players.HasInstance() ? "installed" : "defaults");
        });
    manager->RegisterComponent("A", [hold = std::make_shared<Recorder>(log, "factory")] {
        return nullptr;
    });
    log.clear();
    delete manager;
    check(!owner.players.HasInstance() && log == Log{"defaults", "-factory", "destroy 2", "-2",
          "destroy 64", "-64", "destroy 5", "-5"}, "detach, properties, factories, reverse player slots");
    check(!game.manager_initialized && game.allocation.empty() && game.processor.alive_order.empty() &&
          !game.GetPlayer(5) && !game.GetPlayer(64) && !game.GetPlayer(2) && !game.gameplay.calls,
          "manager destruction leaves no players in the live view and consumes no RNG");

    owner.players.SetInstance(new PlayerManager);
    auto* replacement = owner.players.GetInstance();
    { PlayerManager other; }
    check(owner.players.GetInstance() == replacement, "uninstalled manager preserves the current instance");

    using Simulation::Initialization::Initializer;
    static_assert(!std::is_copy_constructible_v<Initializer> && !std::is_move_constructible_v<Initializer>);
    Game registry(parent, {});
    auto& external = registry.CreatePlayerManager();
    std::weak_ptr<Simulation::Initialization::EventManager> events;
    std::shared_ptr<GameCore::Game::Signals> signals;
    {
        Initializer temporary{host.config, host.processor, host.gameplay, host.map_rng, host};
        temporary.components = &registry;
        temporary.InitializePlayerManager();
        auto* player = temporary.AllocateInstance(4);
        events = player->events;
        player->InitializeListeners(host);
        signals = temporary.signals;
        check(!signals->players_met.Empty(), "temporary game owns live player listeners");
    }
    check(!external.storage->view && !external.storage->players[4].game && !events.expired() &&
          signals->players_met.Empty(), "registry retains players but releases expired view and listeners");
    signals->players_met.Emit(4, 5);
    registry.base_player_manager.reset();
    check(events.expired(), "detached teardown releases players without entering an expired view");
}

void core_lifetimes() {
    using GameCoreBase = CoreComponent<GameCore::Game::IInstance>;
    using MapCoreBase = CoreComponent<GameCore::Map::IInstance>;
    using PlayerCoreBase = CoreComponent<GameCore::Player::IInstance>;
    static_assert(std::is_abstract_v<GameCoreBase> && std::is_abstract_v<MapCoreBase> &&
                  std::is_abstract_v<PlayerCoreBase> &&
                  std::is_abstract_v<GameCore::Player::Component::IInstance>);
    static_assert(sizeof(GameCoreBase) == 24 && sizeof(MapCoreBase) == 24 && sizeof(PlayerCoreBase) == 24);

    Fixture f;
    Game game(f.parent, f.resolve);
    Map map(game);
    auto stats = GameCore::Game::Stats::CreateComponent();
    auto* state = stats.get();
    std::unique_ptr<GameCoreBase> game_component = std::move(stats);
    check(!game_component->parent && game_component->active, "game core starts active and unbound");
    game_component->Initialize(&game);
    state->killed = 5;
    game_component->Reset();
    check(!state->killed && game_component->parent == &game, "game reset retains parent");
    game_component->Uninitialize();
    game_component.reset();

    std::unique_ptr<MapCoreBase> feature = std::make_unique<GameCore::Map::Feature::Manager>(&map);
    check(feature->parent == &map && feature->active, "map core borrows its constructor argument");
    feature.reset();
    check(&map.parent == &game, "map outlives its component");

    GameCore::Player::Instance owner;
    owner.id = 7;
    auto governors = std::make_unique<GameCore::Player::Governors>();
    auto* g = governors.get();
    std::unique_ptr<PlayerCoreBase> core = std::move(governors);
    check(!core->parent && core->active, "player core starts active and unbound");
    g->SetTargetGovernor(3);
    core->Initialize(&owner);
    check(g->m_pPlayer.get() == &owner && g->GetTargetGovernor() == -1, "native initialize dispatches reset");
    g->SetTargetGovernor(2);
    core->Uninitialize();
    check(g->GetTargetGovernor() == 2, "governor uninitialize is empty");
    core->Reset();
    check(g->GetTargetGovernor() == -1, "virtual reset clears target");
    core.reset();
    check(owner.GetID() == 7, "component destruction leaves its borrowed player alive");
}

void exported_player() {
    using namespace GameCore;
    static_assert(std::is_abstract_v<Interfaces::IPlayer1> && sizeof(Interfaces::IPlayer1) == 8);
    Player::Instance live;
    live.id = 4;
    Cache::Player::Instance cached(PlayerTypes{6});
    {
        Exports::Player current(&live), snapshot(&cached);
        Interfaces::ICvUnknown* unknown = &snapshot;
        auto* view = dynamic_cast<Interfaces::IPlayer1*>(unknown);
        check(view && dynamic_cast<Exports::Player*>(view) == &snapshot &&
              view->GetID() == PlayerTypes{6} && current.GetID() == PlayerTypes{4},
              "player interface connects the exported object to its borrowed source");
        live.id = 9;
        check(current.GetID() == PlayerTypes{9}, "live export follows current player identity");
    }
    check(cached.GetID() == PlayerTypes{6} && live.GetID() == 9, "exports release neither player");
}

void player_lifetime() {
    Log released;
    std::unique_ptr<GameCore::Player::IInstance> player = std::make_unique<GameCore::Player::Instance>();
    player->AddComponent(new Recorder(released, "one"));
    player->AddComponent(new Recorder(released, "two"));
    released.clear();
    player.reset();
    check(released == Log{"-two", "-one"}, "deleting player through its interface releases components in reverse");

    Simulation::Test::ConstructionFixture host;
    auto& game = host.game;
    using Kind = Simulation::Initialization::PlayerManagerKind;
    auto linked = std::make_unique<GameCore::Player::Instance>();
    linked->Construct(game, 3);
    auto events = linked->events;
    linked->InitializeListeners(host);
    std::weak_ptr<void> city = linked->GetCityManager()->receiver_lifetime;
    check(!game.GetSignals().players_met.Empty() && !city.expired(), "linked player listens before deletion");
    linked->AddComponent(new Recorder(released, "base"));
    released.clear();
    game.player_lifecycle.destroy = [&](Kind kind, auto& instance) {
        if (kind == Kind::trade) released.push_back(instance.m_pkWMDs ? "trade" : "missing WMDs");
        if (kind == Kind::turns) released.push_back(!instance.m_pkWMDs && !city.expired() &&
            instance.events == events ? "turns" : "wrong order");
    };
    player = std::move(linked);
    player.reset();
    check(released == Log{"trade", "turns", "-base"} && city.expired() && !events->owner &&
          game.GetSignals().players_met.Empty(), "virtual deletion disconnects retained events before base cleanup");
    game.GetSignals().players_met.Emit(3, 4);
    GameCore::Player::Instance reusable;
    reusable.Construct(game, 3);
    events = reusable.events;
    city = reusable.GetCityManager()->receiver_lifetime;
    released.clear();
    reusable.Destroy();
    reusable.Destroy();
    check(released == Log{"trade", "turns"} && !events->owner && city.expired() && !reusable.game,
          "explicit disposal leaves a vacant slot with no second manager release");
    game.player_lifecycle.destroy = {};

    PlayerSlot slot;
    check(!slot.Get() && !slot.EditInstance() && !slot.Edit(), "no manager installed");
    Log log;
    auto* manager = new PlayerManager;
    check(!manager->allocated && manager->entries.empty() && manager->ai_entries.empty() &&
          !manager->roster.at(64).GetComponentCount(), "empty manager before initialization");
    slot.SetInstance(manager);
    check(slot.Get() == manager && slot.EditInstance() == manager && slot.Edit() == manager,
          "read and edit views share the installed manager");
    auto bind = [&](const char* name) {
        auto record = std::make_shared<Recorder>(log, name);
        return [record] { return nullptr; };
    };
    manager->RegisterComponent("A", bind("A"));
    manager->RegisterComponent("B", bind("B"));
    manager->RegisterAIComponent("C", bind("C"));
    manager->roster[0].AddComponent(new Recorder(log, "live"));
    log.clear();
    slot.SetInstance(nullptr);
    check(!slot.Get() && log == Log{"-C", "-B", "-A", "-live"},
          "factory registries release in reverse order before owned player components");
}

void map_storage() {
    using Base = GameCore::Map::Component::IInstance;
    using Container = CoreComponentContainer<Base>;
    using Interface = GameCore::Map::IInstance;
    static_assert(std::is_abstract_v<Interface> && std::has_virtual_destructor_v<Interface>);
    static_assert(std::is_base_of_v<Container, Interface>);
    static_assert(std::is_abstract_v<Base>);
    static_assert(!std::is_copy_constructible_v<Container::ComponentEntry>);
    static_assert(std::is_copy_constructible_v<Map::ComponentEntry>);
    Fixture f;
    Game game(f.parent, f.resolve);
    {
        auto owner = std::make_unique<GameCore::XP2::Map::Instance>(game);
        Map& map = *owner;
        Container::ComponentEntry source;
        check(!source.instance && !source.name[0], "fresh map live entry");
        source.instance = std::make_unique<MapRecorder>(&map, f.log, "direct");
        source.name[0] = 'a';
        source.hash = 9;
        auto* direct = source.instance.get();
        Container::ComponentEntry moved(std::move(source));
        check(!source.instance && moved.instance.get() == direct && source.name == moved.name &&
              moved.hash == 9 && direct->active && direct->parent == &map, "move transfers only ownership");
        map.AddComponent(std::move(moved.instance), nullptr);
        check(!map.live.front().hash && std::string_view(map.live.front().name.data()) == "Unknown",
              "unnamed map component");
        const std::string long_name(300, 'x');
        auto held = std::make_shared<Recorder>(f.log, "first factory");
        map.RegisterComponent(long_name.c_str(), [&, held](auto* parent) {
            return std::make_unique<MapRecorder>(parent, f.log, "first");
        });
        held.reset();
        map.RegisterComponent("empty", [](auto*) -> std::unique_ptr<Base> { return {}; });
        map.RegisterComponent("fail", {});
        try {
            map.CreateComponents();
            throw std::runtime_error("missing map factory accepted");
        } catch (const std::bad_function_call&) {}
        auto* first = map.EditComponentByIndex(1);
        check(map.GetComponentCount() == 3 && map.GetComponentByIndex(0) == direct && first &&
              !map.GetComponentByIndex(2) && map.live[1].hash == MakeHash(long_name.c_str()) &&
              std::string_view(map.live[1].name.data()) == long_name.substr(0, 255),
              "failure preserves completed slots, full hash and bounded name");
        f.log.clear();
        check(map.RegisterComponent(long_name.c_str(), [&](auto* parent) {
                  return std::make_unique<MapRecorder>(parent, f.log, "replacement");
              }) == 0 && f.log == Log{"-first factory"} && map.GetComponentByIndex(1) == first,
              "replacing a factory releases its capture independently");
        map.RegisterComponent("fail", [&](auto* parent) {
            return std::make_unique<MapRecorder>(parent, f.log, "last");
        });
        map.CreateComponents();
        check(map.GetComponentCount() == 6 && map.m_kComponentRegistry.size() == 3 && map.GetComponentByIndex(1) == first &&
              map.GetComponentByIndex(3) && !map.GetComponentByIndex(4) && map.GetComponentByIndex(5),
              "a second creation pass appends to existing live entries");
        for (auto name : {"alpha", "beta"}) {
            auto capture = std::make_shared<Recorder>(f.log, name);
            map.RegisterComponent(name, [capture](auto*) -> std::unique_ptr<Base> { return {}; });
        }
        f.log.clear();
        std::unique_ptr<GameCore::Map::IInstance> base = std::move(owner);
        base.reset();
    }
    check(f.log == Log{"-beta", "-alpha", "-last", "-replacement", "-first", "-direct"},
          "reverse factories before reverse live destruction");

    Simulation::Map::LiveCityMap grid(3, 2, true, false);
    grid.RegisterComponent("owned", [&](auto* parent) {
        return std::make_unique<MapRecorder>(parent, f.log, "owned");
    });
    grid.CreateComponents();
    auto snapshot = grid;
    check(snapshot.GetPlot(5) && snapshot.GetPlot(5) != grid.GetPlot(5) &&
          &snapshot.GetCities() != &grid.GetCities() && !snapshot.GetComponentCount() &&
          snapshot.m_kComponentRegistry.empty(), "independent geometry copy without factories or components");
    auto* owned = grid.GetComponentByIndex(0);
    grid = Simulation::Map::LiveCityMap(2, 1, false, false);
    check(grid.GetComponentByIndex(0) == owned && grid.m_kComponentRegistry.size() == 1 &&
          !grid.GetPlot(5) && snapshot.GetPlot(5), "geometry replacement preserves destination ownership");
}

void base() {
    Fixture f;
    Game game(f.parent,f.resolve);
    check(&game.EditParent() == &f.parent && &game.GetParent() == &f.parent, "parent views");
    game.RegisterComponents();
    auto& manager = game.CreatePlayerManager();
    check(manager.entries.empty() && manager.ai_entries.empty(), "base player manager");
    check(manager.RegisterComponent("a",{}) == 0 && manager.RegisterComponent("b",{}) == 1 &&
          manager.RegisterComponent("b",{}) == 1 && manager.RegisterAIComponent("a",{}) == 0 &&
          manager.RegisterAIComponent(nullptr,{}) == UINT32_MAX, "independent player tables");
    manager.CreateComponents();
    check(!manager.roster[0].GetComponentCount(), "player creation deferred");
    check(!game.players.HasInstance() && !game.players.GetInstance(), "base factory does not set the singleton");
    auto* installed = new PlayerManager;
    installed->RegisterComponent("one",{});
    game.players.SetInstance(installed);
    game.players.SetInstance(installed);
    check(game.players.HasInstance() && game.players.GetInstance() == installed && installed->entries.size() == 1,
          "setting same manager preserves storage");
    game.players.SetInstance(new PlayerManager);
    check(game.players.GetInstance()->entries.empty(), "new manager replaces old");
    game.players.SetInstance(nullptr);
    check(!game.players.HasInstance() && !game.players.GetInstance(), "player teardown");
    {
        Map registry(game);
        const auto& grid = registry.Geometry();
        check(!grid.GetGridWidth() && !grid.GetGridHeight() && !grid.GetPlotCount() &&
              !grid.IsWrapX() && !grid.IsWrapY() && grid.GetTopLatitude() == 90 &&
              grid.GetBottomLatitude() == -90 && grid.GetMapSize() == UINT32_MAX &&
              !grid.IsPlot(0u), "interface defaults before a grid exists");
        registry.GameCore::Map::IInstance::RegisterComponents();
        check(&registry.parent == &game && registry.m_kComponentRegistry.empty(), "interface has no stock bindings");
        registry.RegisterComponent("test", [&](auto* map) { return std::make_unique<MapRecorder>(map, f.log, "test"); });
        registry.CreateComponents();
        std::stringstream buffer;
        GameCore::AI::ValueManager defs{};
        Serialization::OStream output{buffer, defs, {}};
        Serialization::IStream input{buffer, defs, {}};
        check(registry.WriteComponents(output) && buffer.str().size() == 20 &&
              buffer.str().substr(12, 4) == "test", "live registry writes the named empty component");
        check(registry.ReadComponents(input) && buffer.get() == EOF, "registry consumes component block");
        check(registry.EditComponentByName("test") == registry.EditComponentByIndex(0) &&
              !registry.EditComponentByName(nullptr) && !registry.EditComponentByName("Test") &&
              !registry.GetComponentNameByIndex(1), "component lookup and bounds");
    }
    check(f.log == Log{"+test","-test"}, "registry owns and releases components");
    {
        Map registry(game);
        for (const auto* name : {"X", "Y"}) {
            auto held = std::make_shared<Recorder>(f.log, std::string("factory ") + name);
            registry.RegisterComponent(name, [&, held, name](auto* map) {
                return std::make_unique<MapRecorder>(map, f.log, name);
            });
        }
        registry.CreateComponents();
        f.log.clear();
    }
    check(f.log == Log{"-factory Y", "-factory X", "-Y", "-X"}, "map factories precede live entries");
    f.log.clear();
    game.resolve_map = [&](std::string_view name) {
        return [&, name = std::string(name)](auto* parent) {
            return std::make_unique<MapRecorder>(parent, f.log, name);
        };
    };
    auto map = game.CreateMap();
    map->RegisterComponents();
    check(&map->parent == &game && f.parent.groups == std::vector<Hash>{0xbd0269dd,0x9946ba81} &&
          map->m_kComponentRegistry.size() == 1 && map->m_kComponentRegistry[0].name == "Route", "base map registration");
    check(map->RegisterComponent("Route",[&](auto* receiver) {
              check(receiver == map.get(), "map factory receiver");
              return std::make_unique<MapRecorder>(receiver, f.log, "new route");
          }) == 0 &&
          map->RegisterComponent(nullptr,{}) == -1, "replace map binding");
    map->CreateComponents();
    check(f.log == Log{"+new route"}, "map creation");
    game.UninitializeComponents();
    check(game.RegisterComponent(nullptr,{}) == UINT32_MAX &&
          game.RegisterComponent("x",f.game_factory("old")) == 0 &&
          game.RegisterComponent("y",f.game_factory("y")) == 1 &&
          game.RegisterComponent("x",f.game_factory("x")) == 0, "stable component indices");
    f.log.clear();
    game.CreateComponents();
    check(f.log == Log{"+GlobalParameters","+x","+y","+Route","+GlobalAi","+VictoryManager",
                       "+GameSummary"}, "startup order");
    check(game.GetComponentCount() == 2 && game.EditComponentByIndex(0) == game.live.front().instance.get() &&
          !game.EditComponentByIndex(2) && !game.EditComponentByIndex(UINT32_MAX), "live bounds");
    f.log.clear();
    game.UninitializeComponents();
    check(f.log == Log{"end y","end x"}, "reverse game shutdown");
}

void expansion() {
    Fixture f;
    GameCore::XP2::Game::Instance game(f.parent,f.resolve);
    game.resolve_game = [&](std::string_view name) {
        check(f.groups.size() == (f.game_requests < 34 ? 0 : 20), "register game slots before rules");
        return f.game_factory(name);
    };
    game.RegisterComponents();
    game.RegisterComponents();
    check(game.m_kComponentRegistry.size() == 34 && game.m_kComponentRegistry[0].m_szID == "UnitManager" &&
          game.m_kComponentRegistry[9].m_szID == "Culture" && game.m_kComponentRegistry[25].m_szID == "Techs" &&
          game.free_cities_index == 19 && game.m_kComponentRegistry[19].m_szID == "FreeCitiesManager" &&
          game.free_cities_hash == game.m_kComponentRegistry[19].m_uiID &&
          game.m_kComponentRegistry.back().m_szID == "BoostManager" && game.rules->entries.size() == 20 &&
          game.rules->entries[7].name == "DISTRICTS" && game.rules->entries.back().name == "YIELDS" &&
          f.log.empty(), "XP2 registrations retain indices without construction");
    check(f.game_requests == 68 && f.groups.size() == 40 && f.groups.front() == Group::rule,
          "game registrations precede rules");
    auto& players = game.CreatePlayerManager();
    check(game.players.GetInstance() == &players && players.entries.size() == 3 &&
          players.entries[0].m_szID == "Bonuses" && players.entries[1].m_szID == "Governors" &&
          players.entries[2].m_szID == "Congress" && players.ai_entries.size() == 1 &&
          players.ai_entries[0].m_szID == "AIGovernors", "player registrations");
    game.resolve_map = [&](std::string_view name) {
        return [&, text = std::string(name)](auto* receiver) {
            check(&static_cast<Map*>(receiver)->parent == &game, "map factory bound to game");
            return std::make_unique<MapRecorder>(receiver, f.log, text);
        };
    };
    auto map = game.CreateMap();
    check(dynamic_cast<GameCore::XP2::Map::Instance*>(map.get()) && &map->parent == &game, "XP2 map constructor");
    map->RegisterComponents();
    map->RegisterComponents();
    check(map->m_kComponentRegistry.size() == 6 && map->route_index == 0 && map->feature_index == 1 &&
          map->river_index == 2 && map->terrain_index == 3 && map->territories_index == 4 &&
          map->territory_builder_index == 5 && !map->GetComponentCount(),
          "all six map registrations retain their slots before creation");
    map->CreateComponents();
    check(f.log == Log{"+Route","+Feature","+River","+Terrain","+Territories","+TerritoryBuilder"},
          "XP2 map factories");
    f.log.clear();
    game.CreateComponents();
    check(game.GetComponentCount() == 34 && f.log[1] == "+UnitManager" &&
          f.log[34] == "+BoostManager" && f.log[35] == "+Route" && f.log[40] == "+TerritoryBuilder" &&
          f.log.back() == "+GameSummary", "XP2 creation through base game");
}
} // namespace

int main() {
    try {
        economic_rules();
        emergency_favor();
        game_registry_entries();
        game_registry_replacement();
        registry_copies();
        player_registry_entries();
        player_default_factories();
        rules();
        core_lifetime();
        game_container();
        map_storage();
        archive_lifetime();
        manager_storage();
        core_lifetimes();
        exported_player();
        player_lifetime();
        base();
        expansion();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

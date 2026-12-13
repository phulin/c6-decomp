#include "c6/game_components.hpp"
#include "c6/game_instance.hpp"
#include <cstring>
#include "c6/elimination.hpp"
#include "c6/game_stats.hpp"
#include "c6/combat_strength.hpp"
#include "c6/placement_rules.hpp"
#include "c6/spy_operations.hpp"
#include "c6/blocking.hpp"
#include "c6/research_init.hpp"
#include "c6/congress.hpp"
#include "c6/governors.hpp"
#include "c6/fallout.hpp"
#include "c6/city_commands.hpp"
#include "c6/world_turn.hpp"
#include "c6/routes.hpp"
#include "c6/religion.hpp"
#include "c6/culture_components.hpp"
#include "c6/monopolies.hpp"
#include "c6/secret_societies.hpp"
#include "c6/climate.hpp"
#include "c6/relations.hpp"
#include "c6/npc.hpp"
#include "c6/player_bonuses.hpp"
#include "c6/starting_grants.hpp"
#include "c6/random_events.hpp"
#include "c6/eras.hpp"
#include "c6/history.hpp"
#include "c6/unit_lifetime.hpp"
#include "c6/rules_buildings.hpp"
#include "c6/rules_civics.hpp"
#include "c6/rules_civilizations.hpp"
#include "c6/rules_era.hpp"
#include "c6/rules_governments.hpp"
#include "c6/rules_religions.hpp"
#include "c6/rules_techs.hpp"

namespace c6::components {
namespace {
template<class T>
struct RuleService final : Component {
    std::unique_ptr<T> rule = std::make_unique<T>();
    void Initialize() override { rule->Initialize(); }
    void InitializePostLoad() override { rule->InitializePostLoad(); }
    void Uninitialize() override { if (rule) rule->Uninitialize(rule); }
};

Factory builtin_rule(std::string_view name) {
    if (name == "PLAYERS") return [] { return std::make_unique<elimination::PlayerRules>(); };
    if (name == "COMBAT") return [] { return std::make_unique<combat::StrengthRules>(); };
    if (name == "DISTRICTS") return [] { return std::make_unique<DistrictRules>(); };
    if (name == "MOVEMENT") return [] { return std::make_unique<MovementRules>(); };
    if (name == "ESPIONAGE") return [] { return std::make_unique<spy_operations::EspionageRules>(); };
    if (name == "ECONOMIC") return [] { return std::make_unique<EconomicRules>(); };
    if (name == "IMPROVEMENT") return [] { return std::make_unique<ImprovementRules>(); };
    if (name == "UNITS") return [] { return std::make_unique<UnitRules>(); };
    if (name == "YIELDS") return [] { return std::make_unique<YieldRules>(); };
    if (name == "BUILDINGS") return [] { return std::make_unique<RuleService<rules::buildings::Instance>>(); };
    if (name == "CIVICS") return [] { return std::make_unique<RuleService<rules::civics::Instance>>(); };
    if (name == "CIVILIZATIONS") return [] { return std::make_unique<RuleService<rules::civilizations::Instance>>(); };
    if (name == "ERA") return [] { return std::make_unique<RuleService<rules::era::Instance>>(); };
    if (name == "GOVERNMENTS") return [] { return std::make_unique<RuleService<rules::governments::Instance>>(); };
    if (name == "RELIGIONS") return [] { return std::make_unique<RuleService<rules::religions::Instance>>(); };
    if (name == "TECHS") return [] { return std::make_unique<RuleService<rules::techs::Instance>>(); };
    return {};
}

template<class Row, class Creator>
Id Install(std::vector<Row>& entries, const char* name, Creator create) {
    if (!name) return -1;
    const auto hash = initialization::MakeHash(name);
    for (std::size_t i = 0; i < entries.size(); ++i) {
        auto& entry = entries[i];
        if (entry.hash != hash) continue;
        entry.name = name;
        entry.create = std::move(create);
        return static_cast<Id>(i);
    }
    entries.push_back({hash, name, std::move(create)});
    return static_cast<Id>(entries.size() - 1);
}
} // namespace

// Linux XP2 RVA 0x2bec6a0
RuleManager& RuleManager::Get(Game& game) { return *game.rules; }

// Linux XP2 RVA 0x2bec6b0
void RuleManager::Set(Game& game, RuleManager* owned) {
    if (game.rules.get() == owned) return;
    game.rules.reset();
    game.rules.reset(owned);
}

// Linux XP2 RVA 0x2be2c10
DistrictRules* DistrictRules::Get(const RuleManager& rules) {
    return dynamic_cast<DistrictRules*>(rules.GetRules(initialization::MakeHash("DISTRICTS")));
}

// Linux XP2 RVA 0x2be2dd0
EconomicRules* EconomicRules::Get(const RuleManager& rules) {
    return dynamic_cast<EconomicRules*>(rules.GetRules(initialization::MakeHash("ECONOMIC")));
}

// Linux XP2 RVA 0x2bea8b0
ImprovementRules* ImprovementRules::Get(const RuleManager& rules) {
    return dynamic_cast<ImprovementRules*>(rules.GetRules(initialization::MakeHash("IMPROVEMENT")));
}

// Linux XP2 RVA 0x2bf3fa0
UnitRules* UnitRules::Get(const RuleManager& rules) {
    return dynamic_cast<UnitRules*>(rules.GetRules(initialization::MakeHash("UNITS")));
}

// Linux XP2 RVA 0x2bf59f0
YieldRules* YieldRules::Get(const RuleManager& rules) {
    return dynamic_cast<YieldRules*>(rules.GetRules(initialization::MakeHash("YIELDS")));
}

// Linux XP2 RVA 0x2be2ca0
void DistrictRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2be2cb0
void DistrictRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2bea940
void ImprovementRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bea950
void ImprovementRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2bf5a80
void YieldRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bf5a90
void YieldRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2be2e50
void EconomicRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bf4030
void UnitRules::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2be2e60
void EconomicRules::InitializePostLoad() {}

// Linux XP2 RVA 0x2be51e0
Id EconomicRules::GetGoldPerPlayerForEmergency(const eras::GameEras& eras, Id gold_per_member_per_era) const {
    const auto era = eras.GetCurrentEra();
    if (static_cast<Hash>(era) >= eras.people.eras.size()) return 0;
    const auto whole = static_cast<Hash>(eras.people.eras[era].chronology) * gold_per_member_per_era;
    return static_cast<Id>(whole << 8);
}

// Linux XP2 RVA 0x2bec560
void RuleManager::Register(const char* name, Factory create) {
    if (name && !create) create = builtin_rule(name);
    Install(entries, name, std::move(create));
}

// Linux XP2 RVA 0x2bec430
Component* RuleManager::GetRules(Hash hash) const {
    for (const auto& entry : entries)
        if (entry.hash == hash) return entry.instance.get();
    return nullptr;
}

// Linux XP2 RVA 0x2bec2f0
void RuleManager::CreateRules() {
    for (auto& entry : entries) entry.instance = entry.create();
}

// Linux XP2 RVA 0x2bec330
void RuleManager::InitializeRules() {
    for (const auto& entry : entries)
        if (entry.instance) entry.instance->Initialize();
}

// Linux XP2 RVA 0x2bec370
void RuleManager::InitializePostLoad() {
    for (const auto& entry : entries)
        if (entry.instance) entry.instance->InitializePostLoad();
}

// Linux XP2 RVA 0x2bec3b0
void RuleManager::UninitializeRules() {
    for (const auto& entry : entries)
        if (entry.instance) entry.instance->Uninitialize();
    while (!entries.empty()) entries.pop_back();
}

// Linux XP2 RVA 0x2bec2c0
void RuleManager::Initialize() {
    CreateRules();
    InitializeRules();
}

// Linux XP2 RVA 0x2bec2e0
void RuleManager::Uninitialize() {
    UninitializeRules();
}

// Linux XP2 RVA 0x2a653a0
CorePlayerComponent::CorePlayerComponent() : parent(nullptr), active(true) {}

// Linux XP2 RVA 0x2a653c0
CorePlayerComponent::~CorePlayerComponent() = default;

// Linux XP2 RVA 0x2a65360
PlayerComponent::PlayerComponent() = default;

// Linux XP2 RVA 0x2a65380
PlayerComponent::~PlayerComponent() = default;

// Linux XP2 RVA 0x2b1c5e0
PlayerComponents::PlayerComponents() = default;

// Linux XP2 RVA 0x2b1c600
PlayerComponents::~PlayerComponents() { Clear(); }

// Release the two arrays in XP2 order, including reverse element destruction
// within each array. Reused simulator slots remain constructed after release.
void PlayerComponents::Clear() {
    while (!ai.empty()) ai.pop_back();
    while (!regular.empty()) regular.pop_back();
}

PlayerComponents& PlayerComponents::operator=(PlayerComponents&& source) noexcept {
    if (this != &source) {
        Clear();
        regular = std::move(source.regular);
        ai = std::move(source.ai);
    }
    return *this;
}

// Linux XP2 RVA 0x2b1c650
const Component* PlayerComponents::GetComponentByIndex(Hash index) const {
    return index < regular.size() ? regular[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c670
Component* PlayerComponents::EditComponentByIndex(Hash index) {
    return index < regular.size() ? regular[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c690
Hash PlayerComponents::GetComponentCount() const { return static_cast<Hash>(regular.size()); }

// Linux XP2 RVA 0x2b1c6a0
void PlayerComponents::AddComponent(std::unique_ptr<Component> entry) {
    regular.push_back(std::move(entry));
}

// Linux XP2 RVA 0x2b1c720
const Component* PlayerComponents::GetAIComponentByIndex(Hash index) const {
    return index < ai.size() ? ai[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c740
Component* PlayerComponents::EditAIComponentByIndex(Hash index) {
    return index < ai.size() ? ai[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c760
Hash PlayerComponents::GetAIComponentCount() const { return static_cast<Hash>(ai.size()); }

// Linux XP2 RVA 0x2b1c770
void PlayerComponents::AddAIComponent(std::unique_ptr<Component> entry) {
    ai.push_back(std::move(entry));
}

PlayerManager* Game::ActiveManager() const {
    if (auto* current = players.GetInstance()) return current;
    return base_player_manager.get();
}

// Linux XP2 RVA 0x2b51210
PlayerManager::PlayerManager() : storage(std::make_shared<initialization::PlayerStorage>()) {
    storage->lists = {};
}

void PlayerManager::Bind(initialization::Initializer& game) {
    if (storage == game.player_view.storage) return;
    // An external registry can collect defaults before its first initialization.
    game.player_view.storage->defaults = std::move(storage->defaults);
    storage = game.player_view.storage;
}

// Linux XP2 RVA 0x2b51640
PlayerManager::~PlayerManager() {
    if (slot && slot->current == this) slot->current = nullptr;
    storage->defaults.clear();
    while (!ai_entries.empty()) ai_entries.pop_back();
    while (!entries.empty()) entries.pop_back();
    storage->to_id.fill(-1);
    storage->to_index.fill(-1);
    storage->lists = {};
    auto* owner = storage->view;
    if (owner) owner->processor.alive_order.clear();
    // The owning vector is in allocation order, with holes from prior removals.
    for (auto it = storage->allocation.rbegin(); it != storage->allocation.rend(); ++it) {
        const Id id = *it;
        if (id == -1) continue;
        auto& player = id == initialization::Initializer::scratch_id ? storage->scratch : storage->players.at(id);
        if (owner && player.game == owner) {
            auto& game = *player.game;
            player.Destroy();
            game.turn_state(id) = {};
        } else {
            player = {};
        }
        roster.at(id).Clear();
    }
    storage->allocation.clear();
    storage->initialized = false;
}

PlayerSlot::~PlayerSlot() { SetInstance(nullptr); }

// Linux XP2 RVA 0x2b52ff0
Id PlayerManager::RegisterComponent(const char* name, Factory create) {
    return Install(entries, name, std::move(create));
}

// Linux XP2 RVA 0x2b53120
Id PlayerManager::RegisterAIComponent(const char* name, Factory create) {
    return Install(ai_entries, name, std::move(create));
}

// Linux XP2 RVA 0x2b53250
void PlayerManager::CreateComponents() {}

// Linux XP2 RVA 0x2b532a0
bool PlayerSlot::HasInstance() const noexcept { return current != nullptr; }

// Linux XP2 RVA 0x2b532b0
void PlayerSlot::SetInstance(PlayerManager* owned) {
    if (current == owned) return;
    delete current;
    current = owned;
    if (current) current->slot = this;
}

// Linux XP2 RVA 0x2b53260
PlayerManager* PlayerSlot::GetInstance() const { return current; }

// Linux XP2 RVA 0x2b53270
const PlayerManager* PlayerSlot::Get() const { return current; }

// Linux XP2 RVA 0x2b53280
PlayerManager* PlayerSlot::EditInstance() { return current; }

// Linux XP2 RVA 0x2b53290
PlayerManager* PlayerSlot::Edit() { return current; }

// Linux XP2 RVA 0x290d760
void Context::RegisterComponents(Hash) {}

// Linux XP2 RVA 0x2d76ac0
void XP2Context::RegisterComponents(Hash) {}

// Linux XP2 RVA 0x2a44360
Map::Map(Game& game) : parent(game) {}

const c6::Map& Map::Geometry() const {
    // A registry can outlive the grid. Consult the owning game on every access.
    static const c6::Map empty;
    const auto* grid = parent.state ? parent.state->game.map : nullptr;
    return grid ? *grid : empty;
}

// Linux XP2 RVA 0x2a443c0
Map::~Map() {
    // The native factory array is separate from the base live component array.
    for (auto it = entries.rbegin(); it != entries.rend(); ++it) it->create = {};
    while (!entries.empty()) entries.pop_back();
}

// Linux XP2 RVA 0x2a44510
void Map::RegisterBaseComponents() {}

// Linux XP2 RVA 0x2a44630
void Map::ReadComponents(std::istream& stream, const Reader& read) {
    read(*this, stream);
}

// Linux XP2 RVA 0x2a44660
void Map::WriteComponents(std::ostream& stream, const Writer& write) const {
    write(*this, stream);
}

// Linux XP2 RVA 0x2a44400
Id Map::RegisterComponent(const char* name, MapFactory create) {
    return Install(entries, name, std::move(create));
}

namespace {
MapFactory ResolveMap(Game& game, const char* name) {
    if (game.resolve_map) return game.resolve_map(name);
    return [make = game.resolve(Group::map, name)](Map&) { return make(); };
}
} // namespace

// Linux XP2 RVA 0x2a488e0
void Map::RegisterComponents() {
    routes::Manager::RegisterComponent(*this, "Route", ResolveMap(parent, "Route"));
    parent.EditParent().RegisterComponents(0x9946ba81);
}

// Linux XP2 RVA 0x2d7b570
XP2Map::XP2Map(Game& game) : Map(game) {}

// Linux XP2 RVA 0x2d7b590
void XP2Map::RegisterComponents() {
    Map::RegisterComponents();
    map_turn::FeatureManager::RegisterComponent(*this, "Feature", ResolveMap(parent, "Feature"));
    map_turn::RiverManager::RegisterComponent(*this, "River", ResolveMap(parent, "River"));
    for (const char* name : {"Terrain", "Territories", "TerritoryBuilder"})
        RegisterComponent(name, ResolveMap(parent, name));
}

// Linux XP2 RVA 0x2a44520
void Map::CreateComponents() {
    live_count = 0;
    for (auto& entry : entries) {
        entry.instance = entry.create(*this);
        ++live_count;
    }
}

// Linux XP2 RVA 0x29f5300
GameComponents::GameComponents() = default;

// Linux XP2 RVA 0x29f5310
GameComponents::~GameComponents() {
    while (!live.empty()) live.pop_back();
}

// Linux XP2 RVA 0x2662330
void GameComponents::AddComponent(std::unique_ptr<Component> instance, const char* name) {
    // The fixed buffer stores at most 255 bytes, but the hash covers the original.
    const auto text = std::string_view{name ? name : "Unknown"}.substr(0, 255);
    live.push_back({name ? initialization::MakeHash(name) : 0, std::string(text), {}, std::move(instance)});
}

// Linux XP2 RVA 0x26a8de0
const Component* GameComponents::GetComponentByName(const char* name) const {
    if (name)
        for (const auto& entry : live)
            if (std::strcmp(entry.name.c_str(), name) == 0) return entry.instance.get();
    return nullptr;
}

// Linux XP2 RVA 0x2660620
const Game& Game::Get(const initialization::Initializer& context) { return *context.components; }

// Linux XP2 RVA 0x2660630
Game& Game::Edit(initialization::Initializer& context) { return *context.components; }

// Linux XP2 RVA 0x2660660
bool Game::IsInstanced(const initialization::Initializer& context) { return context.components != nullptr; }

// Linux XP2 RVA 0x2667830
Component& Game::EditAnalysisManager() { return *analysis; }

// Linux XP2 RVA 0x2660e70
Context& Game::EditParent() { return parent; }

// Linux XP2 RVA 0x2661590
const Context& Game::GetParent() const { return parent; }

// Linux XP2 RVA 0x2660e80
Id Game::RegisterComponent(const char* name, Factory create) {
    return Install(factories, name, std::move(create));
}

// Linux XP2 RVA 0x29ce140
const great_people::GreatPeople* GreatPeopleComponent::Get(const Game& game) {
    const auto* component = dynamic_cast<const GreatPeopleComponent*>(game.GetComponentByIndex(game.great_people_index));
    return component ? &component->people : nullptr;
}

// Linux XP2 RVA 0x29ce160
great_people::GreatPeople* GreatPeopleComponent::Edit(Game& game) {
    auto* component = dynamic_cast<GreatPeopleComponent*>(game.EditComponentByIndex(game.great_people_index));
    return component ? &component->people : nullptr;
}

// Linux XP2 RVA 0x29ce180
void GreatPeopleComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.great_people_index = game.RegisterComponent(name, std::move(factory));
    game.great_people_hash = initialization::MakeHash(name);
}

// Linux XP2 RVA 0x29ce200
std::unique_ptr<GreatPeopleComponent> GreatPeopleComponent::CreateComponent(
        initialization::Initializer& game, great_people::GreatPeople& people) {
    return std::make_unique<GreatPeopleComponent>(game, people);
}

// Linux XP2 RVA 0x2660e50
void Game::RegisterComponents() {
    EditParent().RegisterComponents(0xbd0269dd);
}

// Linux XP2 RVA 0x2d76d20
void XP2Game::RegisterComponents() {
    Game::RegisterComponents();
    for (const char* name : {
        "UnitManager", "Notifications", "ObjectPairing", "UnitCommands", "UnitOperations",
        "UnitUpgrade", "CityCommands", "CityOperations", "FalloutManager", "Culture",
        "GameReligion", "GameNationalParks", "GameArchaeology", "BarbarianManager",
        "DiplomaticRelations", "GossipManager", "TradeManager", "NameManager", "GreatPeople",
        "FreeCitiesManager", "EmergencyManager", "GameEras", "HistoryManager", "SecretSocietyManager",
        "GameStats", "Techs", "HeroesManager", "GameClimate", "RandomEvents", "WorldCongress",
        "BehaviorTreeFactory", "GameEconomic", "GameQuests", "BoostManager"}) {
        if (std::string_view{name} == "Culture")
            civics::GameCulture::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "BoostManager")
            research::BoostManager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "Techs")
            research::GameTechs::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "DiplomaticRelations")
            diplomacy::DiplomaticRelations::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "FreeCitiesManager")
            free_cities_index = RegisterComponent(name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameStats") {
            stats_index = RegisterComponent(name, [this, create = resolve(Group::game, name)] {
                auto component = create();
                if (auto* stats = dynamic_cast<stats::GameStats*>(component.get())) stats->parent = this;
                return component;
            });
        }
        else if (std::string_view{name} == "BarbarianManager")
            BarbarianManager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "UnitManager")
            unit_lifetime::Manager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "UnitCommands")
            unit_commands_index = RegisterComponent(name, resolve(Group::game, name));
        else if (std::string_view{name} == "UnitOperations")
            unit_operations_index = RegisterComponent(name, resolve(Group::game, name));
        else if (std::string_view{name} == "ObjectPairing")
            pairing_index = RegisterComponent(name, resolve(Group::game, name));
        else if (std::string_view{name} == "UnitUpgrade")
            unit_upgrade_index = RegisterComponent(name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameArchaeology")
            GameArchaeologyComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "GreatPeople")
            GreatPeopleComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "CityOperations")
            CityOperationManager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "Notifications")
            NotificationManager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "CityCommands")
            CityCommandRegistry::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "FalloutManager")
            world::Fallout::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameClimate")
            climate::Manager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "RandomEvents")
            random_events::Component::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "HistoryManager")
            history::Manager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "SecretSocietyManager")
            secret_societies::Manager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameEconomic")
            monopolies::Manager::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "TradeManager")
            TradeComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameReligion")
            religion::GameReligionComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameQuests")
            QuestsComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "GameEras")
            ErasComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "EmergencyManager")
            EmergencyComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "WorldCongress")
            CongressComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else if (std::string_view{name} == "HeroesManager")
            HeroesComponent::RegisterComponent(*this, name, resolve(Group::game, name));
        else RegisterComponent(name, resolve(Group::game, name));
    }
    for (const char* name : {
        "APPEAL", "BUILDINGS", "CITIES", "CIVICS", "CIVILIZATIONS", "COMBAT", "DIPLOMACY",
        "DISTRICTS", "ECONOMIC", "ERA", "ESPIONAGE", "GOVERNMENTS", "IMPROVEMENT", "MOVEMENT",
        "PLACEMENT", "PLAYERS", "RELIGIONS", "TECHS", "UNITS", "YIELDS"})
        rules->Register(name, resolve(Group::rule, name));
}

// Linux XP2 RVA 0x26615a0
PlayerManager& Game::CreatePlayerManager() {
    base_player_manager = std::make_unique<PlayerManager>();
    if (state) base_player_manager->Bind(state->game);
    return *base_player_manager;
}

// Linux XP2 RVA 0x2d76b90
PlayerManager& XP2Game::CreatePlayerManager() {
    players.SetInstance(new PlayerManager);
    auto& manager = *players.GetInstance();
    if (state) manager.Bind(state->game);
    player_effects::BonusComponent::Register(manager, "Bonuses", resolve(Group::player, "Bonuses"));
    governors::Governors::Register(manager, "Governors", resolve(Group::player, "Governors"));
    congress::Player::Register(manager, "Congress", resolve(Group::player, "Congress"));
    manager.RegisterAIComponent("AIGovernors", resolve(Group::player_ai, "AIGovernors"));
    return manager;
}

// Linux XP2 RVA 0x2661610
std::unique_ptr<Map> Game::CreateMap() {
    return std::make_unique<Map>(*this);
}

// Linux XP2 RVA 0x2d77f20
std::unique_ptr<Map> XP2Game::CreateMap() {
    return std::make_unique<XP2Map>(*this);
}

// Linux XP2 RVA 0x2660c10
void Game::CreateComponents() {
    parameters = resolve(Group::service, "GlobalParameters")();
    for (auto& entry : factories) {
        auto instance = entry.create();
        AddComponent(std::move(instance), entry.name.c_str());
    }
    auto& manager = CreatePlayerManager();
    map = CreateMap();
    map->RegisterComponents();
    map->CreateComponents();
    global_ai = resolve(Group::service, "GlobalAi")();
    victory = resolve(Group::service, "VictoryManager")();
    analysis = resolve(Group::service, "Analysis")();
    summary = resolve(Group::service, "GameSummary")();
    manager.CreateComponents();
}

// Linux XP2 RVA 0x2667810
Hash Game::GetComponentCount() const { return static_cast<Hash>(live.size()); }

// Linux XP2 RVA 0x264c060
const Component* Game::GetComponentByIndex(Hash index) const {
    return index < live.size() ? live[index].instance.get() : nullptr;
}

// Linux XP2 RVA 0x264c090
Component* Game::EditComponentByIndex(Hash index) {
    return index < live.size() ? live[index].instance.get() : nullptr;
}

// Linux XP2 RVA 0x2661540
void Game::UninitializeComponents() {
    for (auto count = GetComponentCount(); count > 0; --count)
        EditComponentByIndex(count - 1)->Uninitialize();
}

} // namespace c6::components

#if 0 // XP2 scaffold
// GameCore::Player::Component::IInstance
// XP2 pending 0x2a65390
c6::components::PlayerComponent::~PlayerComponent() {
    throw "TODO: reconstruct 0x2a65390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::IInstance
// XP2 pending 0x2b1c630
c6::components::PlayerComponents::~PlayerComponents() {
    throw "TODO: reconstruct 0x2b1c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Manager
// XP2 pending 0x2bec830
c6::components::RuleManager::RuleManager() {
    throw "TODO: reconstruct 0x2bec830";
}
// XP2 pending 0x2bec250
c6::components::RuleManager::~RuleManager() {
    throw "TODO: reconstruct 0x2bec250";
}
// XP2 pending 0x2bec2a0
c6::components::RuleManager::~RuleManager() {
    throw "TODO: reconstruct 0x2bec2a0";
}
// XP2 pending 0x2bec650
void c6::components::RuleManager::Create() {
    throw "TODO: reconstruct 0x2bec650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Manager::Entry
// XP2 pending 0x2bec810
GameCore::Rules::Manager::Entry::~Entry() {
    throw "TODO: reconstruct 0x2bec810";
}
// XP2 pending 0x2becb40
GameCore::Rules::Manager::Entry::Entry(GameCore::Rules::Manager::Entry &&) {
    throw "TODO: reconstruct 0x2becb40";
}
// XP2 pending 0x2bec7e0
GameCore::Rules::Manager::Entry::Entry() {
    throw "TODO: reconstruct 0x2bec7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Yields::Instance
// XP2 pending 0x2bf6ba0
c6::components::YieldRules::~YieldRules() {
    throw "TODO: reconstruct 0x2bf6ba0";
}
// XP2 pending 0x2bf5a30
c6::components::YieldRules::YieldRules() {
    throw "TODO: reconstruct 0x2bf5a30";
}
// XP2 pending 0x2bf5a00
bool c6::components::YieldRules::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bf5a00";
}
// XP2 pending 0x2bf5a20
bool c6::components::YieldRules::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bf5a20";
}
// XP2 pending 0x2bf6bc0
uint c6::components::YieldRules::GetID() const {
    throw "TODO: reconstruct 0x2bf6bc0";
}
// XP2 pending 0x2bf5aa0
void c6::components::YieldRules::Uninitialize() {
    throw "TODO: reconstruct 0x2bf5aa0";
}
// XP2 pending 0x2bf5a60
void c6::components::YieldRules::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bf5a60";
}
// XP2 pending 0x2bf5a70
void c6::components::YieldRules::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bf5a70";
}
// XP2 pending 0x2bf6880
int c6::components::YieldRules::GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) {
    throw "TODO: reconstruct 0x2bf6880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Context::Instance
// XP2 pending 0x2d76b50
c6::components::XP2Context::~XP2Context() {
    throw "TODO: reconstruct 0x2d76b50";
}
// XP2 pending 0x2d769b0
c6::components::XP2Context::XP2Context() {
    throw "TODO: reconstruct 0x2d769b0";
}
// XP2 pending 0x2d76ad0
Types::GUID c6::components::XP2Context::GetDLLGUID() const {
    throw "TODO: reconstruct 0x2d76ad0";
}
// XP2 pending 0x2d76ae0
const char * c6::components::XP2Context::GetDLLVersion() const {
    throw "TODO: reconstruct 0x2d76ae0";
}
// XP2 pending 0x2d76af0
void c6::components::XP2Context::GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const {
    throw "TODO: reconstruct 0x2d76af0";
}
// XP2 pending 0x2d769d0
GameCore::Game::Instance * c6::components::XP2Context::CreateGame() {
    throw "TODO: reconstruct 0x2d769d0";
}
// XP2 pending 0x2d76a50
GameCore::Cache::Context::Instance * c6::components::XP2Context::CreateCacheContext() {
    throw "TODO: reconstruct 0x2d76a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Game::Instance
// XP2 pending 0x2d787c0
c6::components::XP2Game::~XP2Game() {
    throw "TODO: reconstruct 0x2d787c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Map::Instance
// XP2 pending 0x2d7b7c0
c6::components::XP2Map::~XP2Map() {
    throw "TODO: reconstruct 0x2d7b7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Districts::Instance
// XP2 pending 0x2be2d50
c6::components::DistrictRules::~DistrictRules() {
    throw "TODO: reconstruct 0x2be2d50";
}
// XP2 pending 0x2be2c50
c6::components::DistrictRules::DistrictRules() {
    throw "TODO: reconstruct 0x2be2c50";
}
// XP2 pending 0x2be2c20
bool c6::components::DistrictRules::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2c20";
}
// XP2 pending 0x2be2c40
bool c6::components::DistrictRules::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2c40";
}
// XP2 pending 0x2be2d70
uint c6::components::DistrictRules::GetID() const {
    throw "TODO: reconstruct 0x2be2d70";
}
// XP2 pending 0x2be2cc0
void c6::components::DistrictRules::Uninitialize() {
    throw "TODO: reconstruct 0x2be2cc0";
}
// XP2 pending 0x2be2c80
void c6::components::DistrictRules::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2be2c80";
}
// XP2 pending 0x2be2c90
void c6::components::DistrictRules::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2be2c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Instance
// XP2 pending 0x2be5c70
c6::components::EconomicRules::~EconomicRules() {
    throw "TODO: reconstruct 0x2be5c70";
}
// XP2 pending 0x2be2e10
c6::components::EconomicRules::EconomicRules() {
    throw "TODO: reconstruct 0x2be2e10";
}
// XP2 pending 0x2be2de0
bool c6::components::EconomicRules::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2de0";
}
// XP2 pending 0x2be2e00
bool c6::components::EconomicRules::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2be2e00";
}
// XP2 pending 0x2be5c90
uint c6::components::EconomicRules::GetID() const {
    throw "TODO: reconstruct 0x2be5c90";
}
// XP2 pending 0x2be2e70
void c6::components::EconomicRules::Uninitialize() {
    throw "TODO: reconstruct 0x2be2e70";
}
// XP2 pending 0x2be2e30
void c6::components::EconomicRules::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2be2e30";
}
// XP2 pending 0x2be2e40
void c6::components::EconomicRules::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2be2e40";
}
// XP2 pending 0x2be36f0
bool c6::components::EconomicRules::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    throw "TODO: reconstruct 0x2be36f0";
}
// XP2 pending 0x2be3930
int c6::components::EconomicRules::AdjustForGameSpeedInverted(int iStandardSpeedValue) {
    throw "TODO: reconstruct 0x2be3930";
}
// XP2 pending 0x2be52f0
int c6::components::EconomicRules::GetFavorForEmergency() {
    throw "TODO: reconstruct 0x2be52f0";
}
// XP2 pending 0x2be5300
int c6::components::EconomicRules::GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2be5300";
}
// XP2 pending 0x2be5350
int c6::components::EconomicRules::GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2be5350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Shared::Instance
// XP2 pending 0x26ad940
uint GameCore::Rules::Economic::Shared::Instance::GetUnitCostGroup(GameCore::UnitTypes eUnit) {
    throw "TODO: reconstruct 0x26ad940";
}
// XP2 pending 0x26ad9e0
uint GameCore::Rules::Economic::Shared::Instance::GetBuildingCostGroup(GameCore::BuildingTypes eBuilding) {
    throw "TODO: reconstruct 0x26ad9e0";
}
// XP2 pending 0x26ada80
uint GameCore::Rules::Economic::Shared::Instance::GetDistrictCostGroup(GameCore::DistrictTypes eDistrict) {
    throw "TODO: reconstruct 0x26ada80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Improvements::Instance
// XP2 pending 0x2bec190
c6::components::ImprovementRules::~ImprovementRules() {
    throw "TODO: reconstruct 0x2bec190";
}
// XP2 pending 0x2bea8f0
c6::components::ImprovementRules::ImprovementRules() {
    throw "TODO: reconstruct 0x2bea8f0";
}
// XP2 pending 0x2bea8c0
bool c6::components::ImprovementRules::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bea8c0";
}
// XP2 pending 0x2bea8e0
bool c6::components::ImprovementRules::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bea8e0";
}
// XP2 pending 0x2bec1b0
uint c6::components::ImprovementRules::GetID() const {
    throw "TODO: reconstruct 0x2bec1b0";
}
// XP2 pending 0x2bea960
void c6::components::ImprovementRules::Uninitialize() {
    throw "TODO: reconstruct 0x2bea960";
}
// XP2 pending 0x2bea920
void c6::components::ImprovementRules::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bea920";
}
// XP2 pending 0x2bea930
void c6::components::ImprovementRules::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bea930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Instance
// XP2 pending 0x2bf56c0
c6::components::UnitRules::~UnitRules() {
    throw "TODO: reconstruct 0x2bf56c0";
}
// XP2 pending 0x2bf3fe0
c6::components::UnitRules::UnitRules() {
    throw "TODO: reconstruct 0x2bf3fe0";
}
// XP2 pending 0x2bf3fb0
bool c6::components::UnitRules::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bf3fb0";
}
// XP2 pending 0x2bf3fd0
bool c6::components::UnitRules::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bf3fd0";
}
// XP2 pending 0x2bf56e0
uint c6::components::UnitRules::GetID() const {
    throw "TODO: reconstruct 0x2bf56e0";
}
// XP2 pending 0x2bf4040
void c6::components::UnitRules::InitializePostLoad() {
    throw "TODO: reconstruct 0x2bf4040";
}
// XP2 pending 0x2bf4050
void c6::components::UnitRules::Uninitialize() {
    throw "TODO: reconstruct 0x2bf4050";
}
// XP2 pending 0x2bf4010
void c6::components::UnitRules::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bf4010";
}
// XP2 pending 0x2bf4020
void c6::components::UnitRules::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bf4020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Shared::Instance
// XP2 pending 0x26ae910
GameCore::Rules::Units::Shared::Instance::Instance() {
    throw "TODO: reconstruct 0x26ae910";
}
#endif // XP2 scaffold

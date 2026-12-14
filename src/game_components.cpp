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
    /* XP2 assembly
    0x2a65390: ud2
    */
    throw "TODO: reconstruct 0x2a65390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::IInstance
// XP2 pending 0x2b1c630
c6::components::PlayerComponents::~PlayerComponents() {
    /* XP2 assembly
    0x2b1c630: push   rbx
    0x2b1c631: mov    rbx,rdi
    0x2b1c634: call   1ea7c60 <GameCore::Player::IInstance::~IInstance()@plt>
    0x2b1c639: mov    rdi,rbx
    0x2b1c63c: pop    rbx
    0x2b1c63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2b1c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Manager
// XP2 pending 0x2bec830
c6::components::RuleManager::RuleManager() {
    /* XP2 assembly
    0x2bec830: mov    rax,QWORD PTR [rip+0xf1b421]        # 3b07c58 <vtable for GameCore::Rules::Manager+0x24450>
    0x2bec837: add    rax,0x10
    0x2bec83b: mov    QWORD PTR [rdi],rax
    0x2bec83e: xorps  xmm0,xmm0
    0x2bec841: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2bec845: mov    QWORD PTR [rdi+0x18],0x0
    0x2bec84d: ret
    */
    throw "TODO: reconstruct 0x2bec830";
}
// XP2 pending 0x2bec250
c6::components::RuleManager::~RuleManager() {
    /* XP2 assembly
    0x2bec250: push   r14
    0x2bec252: push   rbx
    0x2bec253: push   rax
    0x2bec254: mov    rbx,rdi
    0x2bec257: mov    rax,QWORD PTR [rip+0xf1b9fa]        # 3b07c58 <vtable for GameCore::Rules::Manager+0x24450>
    0x2bec25e: add    rax,0x10
    0x2bec262: mov    QWORD PTR [rbx],rax
    0x2bec265: call   1e00ea0 <GameCore::Rules::Manager::Uninitialize()@plt>
    0x2bec26a: add    rbx,0x8
    0x2bec26e: mov    rdi,rbx
    0x2bec271: add    rsp,0x8
    0x2bec275: pop    rbx
    0x2bec276: pop    r14
    0x2bec278: jmp    1e87b20 <std::__1::__vector_base<GameCore::Rules::Manager::Entry, std::__1::allocator<GameCore::Rules::Manager::Entry> >::~__vector_base()@plt>
    0x2bec27d: mov    r14,rax
    0x2bec280: add    rbx,0x8
    0x2bec284: mov    rdi,rbx
    0x2bec287: call   1e87b20 <std::__1::__vector_base<GameCore::Rules::Manager::Entry, std::__1::allocator<GameCore::Rules::Manager::Entry> >::~__vector_base()@plt>
    0x2bec28c: mov    rdi,r14
    0x2bec28f: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2bec250";
}
// XP2 pending 0x2bec2a0
c6::components::RuleManager::~RuleManager() {
    /* XP2 assembly
    0x2bec2a0: push   rbx
    0x2bec2a1: mov    rbx,rdi
    0x2bec2a4: call   1ebbe60 <GameCore::Rules::Manager::~Manager()@plt>
    0x2bec2a9: mov    rdi,rbx
    0x2bec2ac: pop    rbx
    0x2bec2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bec2a0";
}
// XP2 pending 0x2bec650
void c6::components::RuleManager::Create() {
    /* XP2 assembly
    0x2bec650: push   rbx
    0x2bec651: cmp    QWORD PTR [rip+0x101a147],0x0        # 3c067a0 <GameCore::Rules::ms_pkInstance>
    0x2bec659: je     2bec65d
    0x2bec65b: pop    rbx
    0x2bec65c: ret
    0x2bec65d: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2bec662: lea    rdx,[rip+0x3817d1]        # 2f6de3a <typeinfo name for GameCore::Rules::Manager+0x1a>
    0x2bec669: mov    edi,0x20
    0x2bec66e: mov    ecx,0xcf
    0x2bec673: mov    r8d,0x33
    0x2bec679: xor    r9d,r9d
    0x2bec67c: mov    esi,eax
    0x2bec67e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2bec683: mov    rbx,rax
    0x2bec686: mov    rdi,rbx
    0x2bec689: call   1e880d0 <GameCore::Rules::Manager::Manager()@plt>
    0x2bec68e: mov    QWORD PTR [rip+0x101a10b],rbx        # 3c067a0 <GameCore::Rules::ms_pkInstance>
    0x2bec695: pop    rbx
    0x2bec696: ret
    */
    throw "TODO: reconstruct 0x2bec650";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Manager::Entry
// XP2 pending 0x2bec810
GameCore::Rules::Manager::Entry::~Entry() {
    /* XP2 assembly
    0x2bec810: push   rbx
    0x2bec811: mov    rbx,rdi
    0x2bec814: lea    rdi,[rbx+0x20]
    0x2bec818: call   1e6a730 <std::__1::function<GameCore::Rules::IInstance* ()>::~function()@plt>
    0x2bec81d: add    rbx,0x10
    0x2bec821: mov    rdi,rbx
    0x2bec824: pop    rbx
    0x2bec825: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2bec810";
}
// XP2 pending 0x2becb40
GameCore::Rules::Manager::Entry::Entry(GameCore::Rules::Manager::Entry &&) {
    /* XP2 assembly
    0x2becb40: push   r14
    0x2becb42: push   rbx
    0x2becb43: push   rax
    0x2becb44: mov    r14,rsi
    0x2becb47: mov    rbx,rdi
    0x2becb4a: mov    eax,DWORD PTR [r14+0x8]
    0x2becb4e: mov    DWORD PTR [rbx+0x8],eax
    0x2becb51: mov    rax,QWORD PTR [r14]
    0x2becb54: mov    QWORD PTR [rbx],rax
    0x2becb57: lea    rdi,[rbx+0x10]
    0x2becb5b: lea    rsi,[r14+0x10]
    0x2becb5f: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2becb64: add    rbx,0x20
    0x2becb68: add    r14,0x20
    0x2becb6c: mov    rdi,rbx
    0x2becb6f: mov    rsi,r14
    0x2becb72: add    rsp,0x8
    0x2becb76: pop    rbx
    0x2becb77: pop    r14
    0x2becb79: jmp    1ea4670 <std::__1::function<GameCore::Rules::IInstance* ()>::function(std::__1::function<GameCore::Rules::IInstance* ()>&&)@plt>
    */
    throw "TODO: reconstruct 0x2becb40";
}
// XP2 pending 0x2bec7e0
GameCore::Rules::Manager::Entry::Entry() {
    /* XP2 assembly
    0x2bec7e0: push   rbx
    0x2bec7e1: mov    rbx,rdi
    0x2bec7e4: mov    QWORD PTR [rbx],0x0
    0x2bec7eb: mov    DWORD PTR [rbx+0x8],0x0
    0x2bec7f2: lea    rdi,[rbx+0x10]
    0x2bec7f6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2bec7fb: mov    QWORD PTR [rbx+0x40],0x0
    0x2bec803: pop    rbx
    0x2bec804: ret
    */
    throw "TODO: reconstruct 0x2bec7e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Yields::Instance
// XP2 pending 0x2bf6ba0
c6::components::YieldRules::~YieldRules() {
    /* XP2 assembly
    0x2bf6ba0: push   rbx
    0x2bf6ba1: mov    rbx,rdi
    0x2bf6ba4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf6ba9: mov    rdi,rbx
    0x2bf6bac: pop    rbx
    0x2bf6bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bf6ba0";
}
// XP2 pending 0x2bf5a30
c6::components::YieldRules::YieldRules() {
    /* XP2 assembly
    0x2bf5a30: push   rbx
    0x2bf5a31: mov    rbx,rdi
    0x2bf5a34: call   1ea6660 <GameCore::Rules::Yields::Shared::Instance::Instance()@plt>
    0x2bf5a39: mov    rdi,rbx
    0x2bf5a3c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bf5a41: mov    rax,QWORD PTR [rip+0xf162f0]        # 3b0bd38 <vtable for GameCore::Rules::Yields::Instance+0x27c68>
    0x2bf5a48: add    rax,0x10
    0x2bf5a4c: mov    QWORD PTR [rbx],rax
    0x2bf5a4f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bf5a56: pop    rbx
    0x2bf5a57: ret
    */
    throw "TODO: reconstruct 0x2bf5a30";
}
// XP2 pending 0x2bf5a00
bool c6::components::YieldRules::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bf5a00: mov    al,0x1
    0x2bf5a02: cmp    esi,0x83626bbf
    0x2bf5a08: je     2bf5a0e
    0x2bf5a0a: test   esi,esi
    0x2bf5a0c: jne    2bf5a0f
    0x2bf5a0e: ret
    0x2bf5a0f: xor    eax,eax
    0x2bf5a11: ret
    */
    throw "TODO: reconstruct 0x2bf5a00";
}
// XP2 pending 0x2bf5a20
bool c6::components::YieldRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bf5a20: cmp    esi,0x83626bbf
    0x2bf5a26: sete   al
    0x2bf5a29: ret
    */
    throw "TODO: reconstruct 0x2bf5a20";
}
// XP2 pending 0x2bf6bc0
uint c6::components::YieldRules::GetID() const {
    /* XP2 assembly
    0x2bf6bc0: mov    eax,0x83626bbf
    0x2bf6bc5: ret
    */
    throw "TODO: reconstruct 0x2bf6bc0";
}
// XP2 pending 0x2bf5aa0
void c6::components::YieldRules::Uninitialize() {
    /* XP2 assembly
    0x2bf5aa0: mov    rdi,QWORD PTR [rip+0x1010d31]        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf5aa7: test   rdi,rdi
    0x2bf5aaa: je     2bf5ab7
    0x2bf5aac: push   rax
    0x2bf5aad: mov    rax,QWORD PTR [rdi]
    0x2bf5ab0: call   QWORD PTR [rax+0x8]
    0x2bf5ab3: add    rsp,0x8
    0x2bf5ab7: mov    QWORD PTR [rip+0x1010d16],0x0        # 3c067d8 <GameCore::Rules::Yields::ms_pkInstance>
    0x2bf5ac2: ret
    */
    throw "TODO: reconstruct 0x2bf5aa0";
}
// XP2 pending 0x2bf5a60
void c6::components::YieldRules::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf5a60: lea    rax,[rdi+0x8]
    0x2bf5a64: mov    rdi,rsi
    0x2bf5a67: mov    rsi,rax
    0x2bf5a6a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2bf5a60";
}
// XP2 pending 0x2bf5a70
void c6::components::YieldRules::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf5a70: ret
    */
    throw "TODO: reconstruct 0x2bf5a70";
}
// XP2 pending 0x2bf6880
int c6::components::YieldRules::GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot, GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) {
    /* XP2 assembly
    0x2bf6880: push   rbp
    0x2bf6881: push   r15
    0x2bf6883: push   r14
    0x2bf6885: push   r13
    0x2bf6887: push   r12
    0x2bf6889: push   rbx
    0x2bf688a: sub    rsp,0x18
    0x2bf688e: mov    r15d,r9d
    0x2bf6891: mov    DWORD PTR [rsp+0xc],r8d
    0x2bf6896: mov    r12d,ecx
    0x2bf6899: mov    r13d,edx
    0x2bf689c: mov    rbx,rsi
    0x2bf689f: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x2bf68a4: mov    rbp,rax
    0x2bf68a7: mov    rax,QWORD PTR [rbx]
    0x2bf68aa: xor    esi,esi
    0x2bf68ac: mov    rdi,rbx
    0x2bf68af: call   QWORD PTR [rax+0x18]
    0x2bf68b2: test   al,al
    0x2bf68b4: jne    2bf68d9
    0x2bf68b6: mov    rax,QWORD PTR [rbp+0x0]
    0x2bf68ba: mov    r14,QWORD PTR [rax+0x78]
    0x2bf68be: lea    rdi,[rsp+0x10]
    0x2bf68c3: mov    rsi,rbx
    0x2bf68c6: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x2bf68cb: mov    rdi,rbp
    0x2bf68ce: lea    rsi,[rsp+0x10]
    0x2bf68d3: call   r14
    0x2bf68d6: mov    rbx,rax
    0x2bf68d9: mov    rdi,rbp
    0x2bf68dc: call   1f401c0 <GameCore::Map::Instance::GetImprovementYields() const@plt>
    0x2bf68e1: mov    QWORD PTR [rsp],0x0
    0x2bf68e9: mov    rdi,rax
    0x2bf68ec: mov    esi,r13d
    0x2bf68ef: mov    edx,r12d
    0x2bf68f2: mov    ecx,DWORD PTR [rsp+0xc]
    0x2bf68f6: mov    r8d,r15d
    0x2bf68f9: mov    r9,rbx
    0x2bf68fc: call   1f1b8f0 <GameCore::Map::Improvement::Yields::GetPlayerYieldFrom(GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes, GameCore::Map::Plot::Instance const*, Types::Vector<GameCore::AI::AiMapChange, Types::LinearAlloc::Default<1u, 0u> > const*) const@plt>
    0x2bf6901: add    rsp,0x18
    0x2bf6905: pop    rbx
    0x2bf6906: pop    r12
    0x2bf6908: pop    r13
    0x2bf690a: pop    r14
    0x2bf690c: pop    r15
    0x2bf690e: pop    rbp
    0x2bf690f: ret
    */
    throw "TODO: reconstruct 0x2bf6880";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Context::Instance
// XP2 pending 0x2d76b50
c6::components::XP2Context::~XP2Context() {
    /* XP2 assembly
    0x2d76b50: push   rbx
    0x2d76b51: mov    rbx,rdi
    0x2d76b54: call   1fa7fa0 <GameCore::Context::Instance::~Instance()@plt>
    0x2d76b59: mov    rdi,rbx
    0x2d76b5c: pop    rbx
    0x2d76b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d76b50";
}
// XP2 pending 0x2d769b0
c6::components::XP2Context::XP2Context() {
    /* XP2 assembly
    0x2d769b0: push   rbx
    0x2d769b1: mov    rbx,rdi
    0x2d769b4: call   1e823b0 <GameCore::Context::Instance::Instance()@plt>
    0x2d769b9: mov    rax,QWORD PTR [rip+0xd9fe28]        # 3b167e8 <vtable for GameCore::XP2::Context::Instance+0x1d328>
    0x2d769c0: add    rax,0x10
    0x2d769c4: mov    QWORD PTR [rbx],rax
    0x2d769c7: pop    rbx
    0x2d769c8: ret
    */
    throw "TODO: reconstruct 0x2d769b0";
}
// XP2 pending 0x2d76ad0
Types::GUID c6::components::XP2Context::GetDLLGUID() const {
    /* XP2 assembly
    0x2d76ad0: mov    rcx,QWORD PTR [rip+0xd94329]        # 3b0ae00 <GameCore::XP2::Context::CIV6_DLL_GUID-0xf5858>
    0x2d76ad7: mov    rax,QWORD PTR [rcx]
    0x2d76ada: mov    rdx,QWORD PTR [rcx+0x8]
    0x2d76ade: ret
    */
    throw "TODO: reconstruct 0x2d76ad0";
}
// XP2 pending 0x2d76ae0
const char * c6::components::XP2Context::GetDLLVersion() const {
    /* XP2 assembly
    0x2d76ae0: mov    rax,QWORD PTR [rip+0xd9ecd1]        # 3b157b8 <GameCore::XP2::Context::CIV6_DLL_VERSION-0xeaeb0>
    0x2d76ae7: mov    rax,QWORD PTR [rax]
    0x2d76aea: ret
    */
    throw "TODO: reconstruct 0x2d76ae0";
}
// XP2 pending 0x2d76af0
void c6::components::XP2Context::GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const {
    /* XP2 assembly
    0x2d76af0: test   rsi,rsi
    0x2d76af3: je     2d76b00
    0x2d76af5: mov    rax,QWORD PTR [rip+0xd97c7c]        # 3b0e778 <GameCore::XP2::Context::CIV6_SERIALIZATION_MAJOR_VERSION-0xf1ef8>
    0x2d76afc: mov    eax,DWORD PTR [rax]
    0x2d76afe: mov    DWORD PTR [rsi],eax
    0x2d76b00: test   rdx,rdx
    0x2d76b03: je     2d76b10
    0x2d76b05: mov    rax,QWORD PTR [rip+0xdaa824]        # 3b21330 <GameCore::XP2::Context::CIV6_SERIALIZATION_MINOR_VERSION-0xe69e0>
    0x2d76b0c: mov    eax,DWORD PTR [rax]
    0x2d76b0e: mov    DWORD PTR [rdx],eax
    0x2d76b10: test   rcx,rcx
    0x2d76b13: je     2d76b22
    0x2d76b15: mov    rax,QWORD PTR [rip+0xd93574]        # 3b0a090 <GameCore::XP2::Context::CIV6_SERIALIZATION_EXTENDED_VERSION_INFO-0xf65e8>
    0x2d76b1c: mov    rax,QWORD PTR [rax]
    0x2d76b1f: mov    QWORD PTR [rcx],rax
    0x2d76b22: ret
    */
    throw "TODO: reconstruct 0x2d76af0";
}
// XP2 pending 0x2d769d0
GameCore::Game::Instance * c6::components::XP2Context::CreateGame() {
    /* XP2 assembly
    0x2d769d0: push   rbp
    0x2d769d1: push   r14
    0x2d769d3: push   rbx
    0x2d769d4: mov    rbp,rdi
    0x2d769d7: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d769dc: mov    r14d,eax
    0x2d769df: lea    rdx,[rip+0x2175dc]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d769e6: mov    edi,0x2b0
    0x2d769eb: mov    ecx,0x2b
    0x2d769f0: mov    r8d,0x33
    0x2d769f6: xor    r9d,r9d
    0x2d769f9: mov    esi,r14d
    0x2d769fc: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d76a01: mov    rbx,rax
    0x2d76a04: mov    rdi,rbx
    0x2d76a07: mov    rsi,rbp
    0x2d76a0a: call   1f02d70 <GameCore::XP2::Game::Instance::Instance(GameCore::Context::Instance*)@plt>
    0x2d76a0f: mov    rax,rbx
    0x2d76a12: pop    rbx
    0x2d76a13: pop    r14
    0x2d76a15: pop    rbp
    0x2d76a16: ret
    0x2d76a17: mov    rbp,rax
    0x2d76a1a: lea    rdx,[rip+0x2175a1]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d76a21: mov    ecx,0x2b
    0x2d76a26: mov    r8d,0x33
    0x2d76a2c: xor    r9d,r9d
    0x2d76a2f: mov    rdi,rbx
    0x2d76a32: mov    esi,r14d
    0x2d76a35: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d76a3a: mov    rdi,rbp
    0x2d76a3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d769d0";
}
// XP2 pending 0x2d76a50
GameCore::Cache::Context::Instance * c6::components::XP2Context::CreateCacheContext() {
    /* XP2 assembly
    0x2d76a50: push   rbp
    0x2d76a51: push   r14
    0x2d76a53: push   rbx
    0x2d76a54: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2d76a59: mov    ebp,eax
    0x2d76a5b: lea    rdx,[rip+0x217560]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d76a62: mov    edi,0x10
    0x2d76a67: mov    ecx,0x32
    0x2d76a6c: mov    r8d,0x33
    0x2d76a72: xor    r9d,r9d
    0x2d76a75: mov    esi,ebp
    0x2d76a77: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2d76a7c: mov    rbx,rax
    0x2d76a7f: xorps  xmm0,xmm0
    0x2d76a82: movups XMMWORD PTR [rbx],xmm0
    0x2d76a85: mov    rdi,rbx
    0x2d76a88: call   1f84430 <GameCore::XP2::Cache::Context::Instance::Instance()@plt>
    0x2d76a8d: mov    rax,rbx
    0x2d76a90: pop    rbx
    0x2d76a91: pop    r14
    0x2d76a93: pop    rbp
    0x2d76a94: ret
    0x2d76a95: mov    r14,rax
    0x2d76a98: lea    rdx,[rip+0x217523]        # 2f8dfc2 <typeinfo name for GameCore::Cache::Map::Feature::Manager* (GameCore::Map::IInstance*)+0x42>
    0x2d76a9f: mov    ecx,0x32
    0x2d76aa4: mov    r8d,0x33
    0x2d76aaa: xor    r9d,r9d
    0x2d76aad: mov    rdi,rbx
    0x2d76ab0: mov    esi,ebp
    0x2d76ab2: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2d76ab7: mov    rdi,r14
    0x2d76aba: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d76a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Game::Instance
// XP2 pending 0x2d787c0
c6::components::XP2Game::~XP2Game() {
    /* XP2 assembly
    0x2d787c0: push   rbx
    0x2d787c1: mov    rbx,rdi
    0x2d787c4: call   1e31f30 <GameCore::Game::Instance::~Instance()@plt>
    0x2d787c9: mov    rdi,rbx
    0x2d787cc: pop    rbx
    0x2d787cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d787c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::XP2::Map::Instance
// XP2 pending 0x2d7b7c0
c6::components::XP2Map::~XP2Map() {
    /* XP2 assembly
    0x2d7b7c0: push   rbx
    0x2d7b7c1: mov    rbx,rdi
    0x2d7b7c4: call   1e02a30 <GameCore::Map::Instance::~Instance()@plt>
    0x2d7b7c9: mov    rdi,rbx
    0x2d7b7cc: pop    rbx
    0x2d7b7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d7b7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Districts::Instance
// XP2 pending 0x2be2d50
c6::components::DistrictRules::~DistrictRules() {
    /* XP2 assembly
    0x2be2d50: push   rbx
    0x2be2d51: mov    rbx,rdi
    0x2be2d54: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be2d59: mov    rdi,rbx
    0x2be2d5c: pop    rbx
    0x2be2d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2be2d50";
}
// XP2 pending 0x2be2c50
c6::components::DistrictRules::DistrictRules() {
    /* XP2 assembly
    0x2be2c50: push   rbx
    0x2be2c51: mov    rbx,rdi
    0x2be2c54: call   1e29680 <GameCore::Rules::Districts::Shared::Instance::Instance()@plt>
    0x2be2c59: mov    rdi,rbx
    0x2be2c5c: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2be2c61: mov    rax,QWORD PTR [rip+0xf2a408]        # 3b0d070 <vtable for GameCore::Rules::Districts::Instance+0x29d00>
    0x2be2c68: add    rax,0x10
    0x2be2c6c: mov    QWORD PTR [rbx],rax
    0x2be2c6f: mov    DWORD PTR [rbx+0x8],0x0
    0x2be2c76: pop    rbx
    0x2be2c77: ret
    */
    throw "TODO: reconstruct 0x2be2c50";
}
// XP2 pending 0x2be2c20
bool c6::components::DistrictRules::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be2c20: mov    al,0x1
    0x2be2c22: cmp    esi,0xd3def9cc
    0x2be2c28: je     2be2c2e
    0x2be2c2a: test   esi,esi
    0x2be2c2c: jne    2be2c2f
    0x2be2c2e: ret
    0x2be2c2f: xor    eax,eax
    0x2be2c31: ret
    */
    throw "TODO: reconstruct 0x2be2c20";
}
// XP2 pending 0x2be2c40
bool c6::components::DistrictRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be2c40: cmp    esi,0xd3def9cc
    0x2be2c46: sete   al
    0x2be2c49: ret
    */
    throw "TODO: reconstruct 0x2be2c40";
}
// XP2 pending 0x2be2d70
uint c6::components::DistrictRules::GetID() const {
    /* XP2 assembly
    0x2be2d70: mov    eax,0xd3def9cc
    0x2be2d75: ret
    */
    throw "TODO: reconstruct 0x2be2d70";
}
// XP2 pending 0x2be2cc0
void c6::components::DistrictRules::Uninitialize() {
    /* XP2 assembly
    0x2be2cc0: mov    rdi,QWORD PTR [rip+0x1023aa9]        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2cc7: test   rdi,rdi
    0x2be2cca: je     2be2cd7
    0x2be2ccc: push   rax
    0x2be2ccd: mov    rax,QWORD PTR [rdi]
    0x2be2cd0: call   QWORD PTR [rax+0x8]
    0x2be2cd3: add    rsp,0x8
    0x2be2cd7: mov    QWORD PTR [rip+0x1023a8e],0x0        # 3c06770 <GameCore::Rules::Districts::ms_pkInstance>
    0x2be2ce2: ret
    */
    throw "TODO: reconstruct 0x2be2cc0";
}
// XP2 pending 0x2be2c80
void c6::components::DistrictRules::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2c80: lea    rax,[rdi+0x8]
    0x2be2c84: mov    rdi,rsi
    0x2be2c87: mov    rsi,rax
    0x2be2c8a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2be2c80";
}
// XP2 pending 0x2be2c90
void c6::components::DistrictRules::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2c90: ret
    */
    throw "TODO: reconstruct 0x2be2c90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Instance
// XP2 pending 0x2be5c70
c6::components::EconomicRules::~EconomicRules() {
    /* XP2 assembly
    0x2be5c70: push   rbx
    0x2be5c71: mov    rbx,rdi
    0x2be5c74: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be5c79: mov    rdi,rbx
    0x2be5c7c: pop    rbx
    0x2be5c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2be5c70";
}
// XP2 pending 0x2be2e10
c6::components::EconomicRules::EconomicRules() {
    /* XP2 assembly
    0x2be2e10: push   rbx
    0x2be2e11: mov    rbx,rdi
    0x2be2e14: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2be2e19: mov    rax,QWORD PTR [rip+0xf30018]        # 3b12e38 <vtable for GameCore::Rules::Economic::Instance+0x2fa18>
    0x2be2e20: add    rax,0x10
    0x2be2e24: mov    QWORD PTR [rbx],rax
    0x2be2e27: mov    DWORD PTR [rbx+0x8],0x0
    0x2be2e2e: pop    rbx
    0x2be2e2f: ret
    */
    throw "TODO: reconstruct 0x2be2e10";
}
// XP2 pending 0x2be2de0
bool c6::components::EconomicRules::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be2de0: mov    al,0x1
    0x2be2de2: cmp    esi,0xe2d56ff4
    0x2be2de8: je     2be2dee
    0x2be2dea: test   esi,esi
    0x2be2dec: jne    2be2def
    0x2be2dee: ret
    0x2be2def: xor    eax,eax
    0x2be2df1: ret
    */
    throw "TODO: reconstruct 0x2be2de0";
}
// XP2 pending 0x2be2e00
bool c6::components::EconomicRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2be2e00: cmp    esi,0xe2d56ff4
    0x2be2e06: sete   al
    0x2be2e09: ret
    */
    throw "TODO: reconstruct 0x2be2e00";
}
// XP2 pending 0x2be5c90
uint c6::components::EconomicRules::GetID() const {
    /* XP2 assembly
    0x2be5c90: mov    eax,0xe2d56ff4
    0x2be5c95: ret
    */
    throw "TODO: reconstruct 0x2be5c90";
}
// XP2 pending 0x2be2e70
void c6::components::EconomicRules::Uninitialize() {
    /* XP2 assembly
    0x2be2e70: mov    rdi,QWORD PTR [rip+0x1023901]        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2e77: test   rdi,rdi
    0x2be2e7a: je     2be2e87
    0x2be2e7c: push   rax
    0x2be2e7d: mov    rax,QWORD PTR [rdi]
    0x2be2e80: call   QWORD PTR [rax+0x8]
    0x2be2e83: add    rsp,0x8
    0x2be2e87: mov    QWORD PTR [rip+0x10238e6],0x0        # 3c06778 <GameCore::Rules::Economic::ms_pkInstance>
    0x2be2e92: ret
    */
    throw "TODO: reconstruct 0x2be2e70";
}
// XP2 pending 0x2be2e30
void c6::components::EconomicRules::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2e30: lea    rax,[rdi+0x8]
    0x2be2e34: mov    rdi,rsi
    0x2be2e37: mov    rsi,rax
    0x2be2e3a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2be2e30";
}
// XP2 pending 0x2be2e40
void c6::components::EconomicRules::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2e40: ret
    */
    throw "TODO: reconstruct 0x2be2e40";
}
// XP2 pending 0x2be36f0
bool c6::components::EconomicRules::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x2be36f0: push   rbp
    0x2be36f1: push   rbx
    0x2be36f2: push   rax
    0x2be36f3: mov    ebx,esi
    0x2be36f5: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2be36fa: mov    rdi,rax
    0x2be36fd: mov    esi,ebx
    0x2be36ff: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2be3704: mov    rbx,rax
    0x2be3707: test   rbx,rbx
    0x2be370a: je     2be3735
    0x2be370c: mov    rdi,rbx
    0x2be370f: call   1f78540 <GameCore::Definition::District::GetHousing() const@plt>
    0x2be3714: mov    bpl,0x1
    0x2be3717: test   eax,eax
    0x2be3719: jg     2be3737
    0x2be371b: mov    rdi,rbx
    0x2be371e: call   1ee50e0 <GameCore::Definition::District::IsAqueduct() const@plt>
    0x2be3723: test   al,al
    0x2be3725: jne    2be3737
    0x2be3727: mov    rdi,rbx
    0x2be372a: add    rsp,0x8
    0x2be372e: pop    rbx
    0x2be372f: pop    rbp
    0x2be3730: jmp    1fa87a0 <GameCore::Definition::District::IsCityCenter() const@plt>
    0x2be3735: xor    ebp,ebp
    0x2be3737: mov    eax,ebp
    0x2be3739: add    rsp,0x8
    0x2be373d: pop    rbx
    0x2be373e: pop    rbp
    0x2be373f: ret
    */
    throw "TODO: reconstruct 0x2be36f0";
}
// XP2 pending 0x2be3930
int c6::components::EconomicRules::AdjustForGameSpeedInverted(int iStandardSpeedValue) {
    /* XP2 assembly
    0x2be3930: push   rbp
    0x2be3931: push   rbx
    0x2be3932: push   rax
    0x2be3933: mov    ebx,esi
    0x2be3935: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2be393a: mov    rdi,rax
    0x2be393d: call   1f6d910 <GameCore::Configuration::Game::Instance::GetGameSpeedType() const@plt>
    0x2be3942: mov    edi,eax
    0x2be3944: call   1f07ef0 <GameCore::Types::GetIndex(GameCore::GameSpeedTypes)@plt>
    0x2be3949: mov    ebp,eax
    0x2be394b: call   1ef32a0 <GameCore::Definitions::GetGameSpeedDefinitions()@plt>
    0x2be3950: mov    rdi,rax
    0x2be3953: mov    esi,ebp
    0x2be3955: call   1f139f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GameSpeed>::At(unsigned int) const@plt>
    0x2be395a: mov    rdi,rax
    0x2be395d: call   1e9aee0 <GameCore::Definition::GameSpeed::GetCostMultiplier() const@plt>
    0x2be3962: test   eax,eax
    0x2be3964: jle    2be3975
    0x2be3966: mov    edi,ebx
    0x2be3968: mov    esi,eax
    0x2be396a: add    rsp,0x8
    0x2be396e: pop    rbx
    0x2be396f: pop    rbp
    0x2be3970: jmp    1e91e00 <GameCore::Utilities::ScaleByPercentageInvertedClamped(int, int)@plt>
    0x2be3975: mov    eax,ebx
    0x2be3977: add    rsp,0x8
    0x2be397b: pop    rbx
    0x2be397c: pop    rbp
    0x2be397d: ret
    */
    throw "TODO: reconstruct 0x2be3930";
}
// XP2 pending 0x2be52f0
int c6::components::EconomicRules::GetFavorForEmergency() {
    /* XP2 assembly
    0x2be52f0: push   rax
    0x2be52f1: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2be52f6: mov    rdi,rax
    0x2be52f9: pop    rax
    0x2be52fa: jmp    1e68c70 <GameCore::Game::GlobalParameters::EMERGENCY_FAVOR() const@plt>
    */
    throw "TODO: reconstruct 0x2be52f0";
}
// XP2 pending 0x2be5300
int c6::components::EconomicRules::GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2be5300: push   rbp
    0x2be5301: push   rbx
    0x2be5302: push   rax
    0x2be5303: mov    ebp,esi
    0x2be5305: call   1f10820 <GameCore::Rules::Economic::Instance::GetFavorForEmergency()@plt>
    0x2be530a: mov    ebx,eax
    0x2be530c: call   1f32080 <GameCore::Player::Manager::HasInstance()@plt>
    0x2be5311: test   al,al
    0x2be5313: je     2be5340
    0x2be5315: mov    edi,ebp
    0x2be5317: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2be531c: mov    rdi,rax
    0x2be531f: call   1eb9ea0 <GameCore::Player::Congress::GetEmergencyMemberFavorModifier() const@plt>
    0x2be5324: add    eax,0x64
    0x2be5327: imul   eax,ebx
    0x2be532a: cdqe
    0x2be532c: imul   rbx,rax,0x51eb851f
    0x2be5333: mov    rax,rbx
    0x2be5336: shr    rax,0x3f
    0x2be533a: sar    rbx,0x25
    0x2be533e: add    ebx,eax
    0x2be5340: mov    eax,ebx
    0x2be5342: add    rsp,0x8
    0x2be5346: pop    rbx
    0x2be5347: pop    rbp
    0x2be5348: ret
    */
    throw "TODO: reconstruct 0x2be5300";
}
// XP2 pending 0x2be5350
int c6::components::EconomicRules::GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2be5350: push   rbp
    0x2be5351: push   rbx
    0x2be5352: push   rax
    0x2be5353: mov    ebp,esi
    0x2be5355: cmp    ebp,0xffffffff
    0x2be5358: je     2be5397
    0x2be535a: call   1f10820 <GameCore::Rules::Economic::Instance::GetFavorForEmergency()@plt>
    0x2be535f: mov    ebx,eax
    0x2be5361: call   1f32080 <GameCore::Player::Manager::HasInstance()@plt>
    0x2be5366: test   al,al
    0x2be5368: je     2be5399
    0x2be536a: mov    edi,ebp
    0x2be536c: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x2be5371: mov    rdi,rax
    0x2be5374: call   1f72480 <GameCore::Player::Congress::GetEmergencyTargetFavorModifier() const@plt>
    0x2be5379: add    eax,0x64
    0x2be537c: imul   eax,ebx
    0x2be537f: cdqe
    0x2be5381: imul   rbx,rax,0x51eb851f
    0x2be5388: mov    rax,rbx
    0x2be538b: shr    rax,0x3f
    0x2be538f: sar    rbx,0x25
    0x2be5393: add    ebx,eax
    0x2be5395: jmp    2be5399
    0x2be5397: xor    ebx,ebx
    0x2be5399: mov    eax,ebx
    0x2be539b: add    rsp,0x8
    0x2be539f: pop    rbx
    0x2be53a0: pop    rbp
    0x2be53a1: ret
    */
    throw "TODO: reconstruct 0x2be5350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Economic::Shared::Instance
// XP2 pending 0x26ad940
uint GameCore::Rules::Economic::Shared::Instance::GetUnitCostGroup(GameCore::UnitTypes eUnit) {
    /* XP2 assembly
    0x26ad940: push   rbx
    0x26ad941: sub    rsp,0x20
    0x26ad945: mov    ebx,edi
    0x26ad947: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26ad94c: mov    rdi,rax
    0x26ad94f: mov    esi,ebx
    0x26ad951: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26ad956: mov    esi,0x49a686f6
    0x26ad95b: mov    rdi,rax
    0x26ad95e: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x26ad963: test   rax,rax
    0x26ad966: je     26ad9b9
    0x26ad968: mov    rdi,rax
    0x26ad96b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x26ad970: mov    rbx,rax
    0x26ad973: xorps  xmm0,xmm0
    0x26ad976: movaps XMMWORD PTR [rsp],xmm0
    0x26ad97a: mov    QWORD PTR [rsp+0x10],0x0
    0x26ad983: mov    rdi,rbx
    0x26ad986: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x26ad98b: mov    rdi,rsp
    0x26ad98e: mov    rsi,rbx
    0x26ad991: mov    rdx,rax
    0x26ad994: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x26ad999: test   BYTE PTR [rsp],0x1
    0x26ad99d: lea    rdi,[rsp+0x1]
    0x26ad9a2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x26ad9a8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26ad9ad: mov    ebx,eax
    0x26ad9af: mov    rdi,rsp
    0x26ad9b2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ad9b7: jmp    26ad9bb
    0x26ad9b9: xor    ebx,ebx
    0x26ad9bb: mov    eax,ebx
    0x26ad9bd: add    rsp,0x20
    0x26ad9c1: pop    rbx
    0x26ad9c2: ret
    0x26ad9c3: mov    rbx,rax
    0x26ad9c6: mov    rdi,rsp
    0x26ad9c9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ad9ce: mov    rdi,rbx
    0x26ad9d1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ad940";
}
// XP2 pending 0x26ad9e0
uint GameCore::Rules::Economic::Shared::Instance::GetBuildingCostGroup(GameCore::BuildingTypes eBuilding) {
    /* XP2 assembly
    0x26ad9e0: push   rbx
    0x26ad9e1: sub    rsp,0x20
    0x26ad9e5: mov    ebx,edi
    0x26ad9e7: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26ad9ec: mov    rdi,rax
    0x26ad9ef: mov    esi,ebx
    0x26ad9f1: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26ad9f6: mov    esi,0x49a686f6
    0x26ad9fb: mov    rdi,rax
    0x26ad9fe: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x26ada03: test   rax,rax
    0x26ada06: je     26ada59
    0x26ada08: mov    rdi,rax
    0x26ada0b: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x26ada10: mov    rbx,rax
    0x26ada13: xorps  xmm0,xmm0
    0x26ada16: movaps XMMWORD PTR [rsp],xmm0
    0x26ada1a: mov    QWORD PTR [rsp+0x10],0x0
    0x26ada23: mov    rdi,rbx
    0x26ada26: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x26ada2b: mov    rdi,rsp
    0x26ada2e: mov    rsi,rbx
    0x26ada31: mov    rdx,rax
    0x26ada34: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x26ada39: test   BYTE PTR [rsp],0x1
    0x26ada3d: lea    rdi,[rsp+0x1]
    0x26ada42: cmovne rdi,QWORD PTR [rsp+0x10]
    0x26ada48: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26ada4d: mov    ebx,eax
    0x26ada4f: mov    rdi,rsp
    0x26ada52: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ada57: jmp    26ada5b
    0x26ada59: xor    ebx,ebx
    0x26ada5b: mov    eax,ebx
    0x26ada5d: add    rsp,0x20
    0x26ada61: pop    rbx
    0x26ada62: ret
    0x26ada63: mov    rbx,rax
    0x26ada66: mov    rdi,rsp
    0x26ada69: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26ada6e: mov    rdi,rbx
    0x26ada71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ad9e0";
}
// XP2 pending 0x26ada80
uint GameCore::Rules::Economic::Shared::Instance::GetDistrictCostGroup(GameCore::DistrictTypes eDistrict) {
    /* XP2 assembly
    0x26ada80: push   rbx
    0x26ada81: sub    rsp,0x20
    0x26ada85: mov    ebx,edi
    0x26ada87: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26ada8c: mov    rdi,rax
    0x26ada8f: mov    esi,ebx
    0x26ada91: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26ada96: mov    esi,0x49a686f6
    0x26ada9b: mov    rdi,rax
    0x26ada9e: call   1ed4230 <GameCore::Definition::IProperties::FindProperty(unsigned int) const@plt>
    0x26adaa3: test   rax,rax
    0x26adaa6: je     26adaf9
    0x26adaa8: mov    rdi,rax
    0x26adaab: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x26adab0: mov    rbx,rax
    0x26adab3: xorps  xmm0,xmm0
    0x26adab6: movaps XMMWORD PTR [rsp],xmm0
    0x26adaba: mov    QWORD PTR [rsp+0x10],0x0
    0x26adac3: mov    rdi,rbx
    0x26adac6: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x26adacb: mov    rdi,rsp
    0x26adace: mov    rsi,rbx
    0x26adad1: mov    rdx,rax
    0x26adad4: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x26adad9: test   BYTE PTR [rsp],0x1
    0x26adadd: lea    rdi,[rsp+0x1]
    0x26adae2: cmovne rdi,QWORD PTR [rsp+0x10]
    0x26adae8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26adaed: mov    ebx,eax
    0x26adaef: mov    rdi,rsp
    0x26adaf2: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26adaf7: jmp    26adafb
    0x26adaf9: xor    ebx,ebx
    0x26adafb: mov    eax,ebx
    0x26adafd: add    rsp,0x20
    0x26adb01: pop    rbx
    0x26adb02: ret
    0x26adb03: mov    rbx,rax
    0x26adb06: mov    rdi,rsp
    0x26adb09: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x26adb0e: mov    rdi,rbx
    0x26adb11: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x26ada80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Improvements::Instance
// XP2 pending 0x2bec190
c6::components::ImprovementRules::~ImprovementRules() {
    /* XP2 assembly
    0x2bec190: push   rbx
    0x2bec191: mov    rbx,rdi
    0x2bec194: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bec199: mov    rdi,rbx
    0x2bec19c: pop    rbx
    0x2bec19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bec190";
}
// XP2 pending 0x2bea8f0
c6::components::ImprovementRules::ImprovementRules() {
    /* XP2 assembly
    0x2bea8f0: push   rbx
    0x2bea8f1: mov    rbx,rdi
    0x2bea8f4: call   1ee3970 <GameCore::Rules::Improvements::Shared::Instance::Instance()@plt>
    0x2bea8f9: mov    rdi,rbx
    0x2bea8fc: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bea901: mov    rax,QWORD PTR [rip+0xf21b78]        # 3b0c480 <vtable for GameCore::Rules::Improvements::Instance+0x28da0>
    0x2bea908: add    rax,0x10
    0x2bea90c: mov    QWORD PTR [rbx],rax
    0x2bea90f: mov    DWORD PTR [rbx+0x8],0x0
    0x2bea916: pop    rbx
    0x2bea917: ret
    */
    throw "TODO: reconstruct 0x2bea8f0";
}
// XP2 pending 0x2bea8c0
bool c6::components::ImprovementRules::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bea8c0: mov    al,0x1
    0x2bea8c2: cmp    esi,0xd23c514a
    0x2bea8c8: je     2bea8ce
    0x2bea8ca: test   esi,esi
    0x2bea8cc: jne    2bea8cf
    0x2bea8ce: ret
    0x2bea8cf: xor    eax,eax
    0x2bea8d1: ret
    */
    throw "TODO: reconstruct 0x2bea8c0";
}
// XP2 pending 0x2bea8e0
bool c6::components::ImprovementRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bea8e0: cmp    esi,0xd23c514a
    0x2bea8e6: sete   al
    0x2bea8e9: ret
    */
    throw "TODO: reconstruct 0x2bea8e0";
}
// XP2 pending 0x2bec1b0
uint c6::components::ImprovementRules::GetID() const {
    /* XP2 assembly
    0x2bec1b0: mov    eax,0xd23c514a
    0x2bec1b5: ret
    */
    throw "TODO: reconstruct 0x2bec1b0";
}
// XP2 pending 0x2bea960
void c6::components::ImprovementRules::Uninitialize() {
    /* XP2 assembly
    0x2bea960: mov    rdi,QWORD PTR [rip+0x101be31]        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea967: test   rdi,rdi
    0x2bea96a: je     2bea977
    0x2bea96c: push   rax
    0x2bea96d: mov    rax,QWORD PTR [rdi]
    0x2bea970: call   QWORD PTR [rax+0x8]
    0x2bea973: add    rsp,0x8
    0x2bea977: mov    QWORD PTR [rip+0x101be16],0x0        # 3c06798 <GameCore::Rules::Improvements::ms_pkInstance>
    0x2bea982: ret
    */
    throw "TODO: reconstruct 0x2bea960";
}
// XP2 pending 0x2bea920
void c6::components::ImprovementRules::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bea920: lea    rax,[rdi+0x8]
    0x2bea924: mov    rdi,rsi
    0x2bea927: mov    rsi,rax
    0x2bea92a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2bea920";
}
// XP2 pending 0x2bea930
void c6::components::ImprovementRules::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bea930: ret
    */
    throw "TODO: reconstruct 0x2bea930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Instance
// XP2 pending 0x2bf56c0
c6::components::UnitRules::~UnitRules() {
    /* XP2 assembly
    0x2bf56c0: push   rbx
    0x2bf56c1: mov    rbx,rdi
    0x2bf56c4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf56c9: mov    rdi,rbx
    0x2bf56cc: pop    rbx
    0x2bf56cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2bf56c0";
}
// XP2 pending 0x2bf3fe0
c6::components::UnitRules::UnitRules() {
    /* XP2 assembly
    0x2bf3fe0: push   rbx
    0x2bf3fe1: mov    rbx,rdi
    0x2bf3fe4: call   1e76b20 <GameCore::Rules::Units::Shared::Instance::Instance()@plt>
    0x2bf3fe9: mov    rdi,rbx
    0x2bf3fec: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2bf3ff1: mov    rax,QWORD PTR [rip+0xf1a350]        # 3b0e348 <vtable for GameCore::Rules::Units::Instance+0x2a3a8>
    0x2bf3ff8: add    rax,0x10
    0x2bf3ffc: mov    QWORD PTR [rbx],rax
    0x2bf3fff: mov    DWORD PTR [rbx+0x8],0x0
    0x2bf4006: pop    rbx
    0x2bf4007: ret
    */
    throw "TODO: reconstruct 0x2bf3fe0";
}
// XP2 pending 0x2bf3fb0
bool c6::components::UnitRules::IsKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bf3fb0: mov    al,0x1
    0x2bf3fb2: cmp    esi,0xe11b4906
    0x2bf3fb8: je     2bf3fbe
    0x2bf3fba: test   esi,esi
    0x2bf3fbc: jne    2bf3fbf
    0x2bf3fbe: ret
    0x2bf3fbf: xor    eax,eax
    0x2bf3fc1: ret
    */
    throw "TODO: reconstruct 0x2bf3fb0";
}
// XP2 pending 0x2bf3fd0
bool c6::components::UnitRules::IsFinalKindOf(uint uiType) const {
    /* XP2 assembly
    0x2bf3fd0: cmp    esi,0xe11b4906
    0x2bf3fd6: sete   al
    0x2bf3fd9: ret
    */
    throw "TODO: reconstruct 0x2bf3fd0";
}
// XP2 pending 0x2bf56e0
uint c6::components::UnitRules::GetID() const {
    /* XP2 assembly
    0x2bf56e0: mov    eax,0xe11b4906
    0x2bf56e5: ret
    */
    throw "TODO: reconstruct 0x2bf56e0";
}
// XP2 pending 0x2bf4040
void c6::components::UnitRules::InitializePostLoad() {
    /* XP2 assembly
    0x2bf4040: ret
    */
    throw "TODO: reconstruct 0x2bf4040";
}
// XP2 pending 0x2bf4050
void c6::components::UnitRules::Uninitialize() {
    /* XP2 assembly
    0x2bf4050: mov    rdi,QWORD PTR [rip+0x1012779]        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf4057: test   rdi,rdi
    0x2bf405a: je     2bf4067
    0x2bf405c: push   rax
    0x2bf405d: mov    rax,QWORD PTR [rdi]
    0x2bf4060: call   QWORD PTR [rax+0x8]
    0x2bf4063: add    rsp,0x8
    0x2bf4067: mov    QWORD PTR [rip+0x101275e],0x0        # 3c067d0 <GameCore::Rules::Units::ms_pkInstance>
    0x2bf4072: ret
    */
    throw "TODO: reconstruct 0x2bf4050";
}
// XP2 pending 0x2bf4010
void c6::components::UnitRules::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf4010: lea    rax,[rdi+0x8]
    0x2bf4014: mov    rdi,rsi
    0x2bf4017: mov    rsi,rax
    0x2bf401a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    throw "TODO: reconstruct 0x2bf4010";
}
// XP2 pending 0x2bf4020
void c6::components::UnitRules::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf4020: ret
    */
    throw "TODO: reconstruct 0x2bf4020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Rules::Units::Shared::Instance
// XP2 pending 0x26ae910
GameCore::Rules::Units::Shared::Instance::Instance() {
    /* XP2 assembly
    0x26ae910: ret
    */
    throw "TODO: reconstruct 0x26ae910";
}
#endif // XP2 scaffold

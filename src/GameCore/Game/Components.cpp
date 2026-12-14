#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Components.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include <cstring>
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Rules/Civics/Instance.hpp"
#include "GameCore/Rules/Civilizations/Instance.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Governments/Instance.hpp"
#include "GameCore/Rules/Religions/Instance.hpp"
#include "GameCore/Rules/Techs/Instance.hpp"

namespace Simulation::Components {
namespace {
template<class T>
struct RuleService final : Component {
    std::unique_ptr<T> rule = std::make_unique<T>();
    void Initialize() override { rule->Initialize(); }
    void InitializePostLoad() override { rule->InitializePostLoad(); }
    void Uninitialize() override { if (rule) rule->Uninitialize(rule); }
};

Factory builtin_rule(std::string_view name) {
    if (name == "PLAYERS") return [] { return std::make_unique<GameCore::Rules::Players::Instance>(); };
    if (name == "COMBAT") return [] { return std::make_unique<Combat::StrengthRules>(); };
    if (name == "DISTRICTS") return [] { return std::make_unique<GameCore::Rules::Districts::Instance>(); };
    if (name == "MOVEMENT") return [] { return std::make_unique<MovementRules>(); };
    if (name == "ESPIONAGE") return [] { return std::make_unique<SpyOperations::EspionageRules>(); };
    if (name == "ECONOMIC") return [] { return std::make_unique<GameCore::Rules::Economic::Instance>(); };
    if (name == "IMPROVEMENT") return [] { return std::make_unique<GameCore::Rules::Improvements::Instance>(); };
    if (name == "UNITS") return [] { return std::make_unique<GameCore::Rules::Units::Instance>(); };
    if (name == "YIELDS") return [] { return std::make_unique<GameCore::Rules::Yields::Instance>(); };
    if (name == "BUILDINGS") return [] { return std::make_unique<RuleService<GameCore::Rules::Buildings::Instance>>(); };
    if (name == "CIVICS") return [] { return std::make_unique<RuleService<GameCore::Rules::Civics::Instance>>(); };
    if (name == "CIVILIZATIONS") return [] { return std::make_unique<RuleService<GameCore::Rules::Civilizations::Instance>>(); };
    if (name == "ERA") return [] { return std::make_unique<RuleService<GameCore::Rules::Era::Instance>>(); };
    if (name == "GOVERNMENTS") return [] { return std::make_unique<RuleService<GameCore::Rules::Governments::Instance>>(); };
    if (name == "RELIGIONS") return [] { return std::make_unique<RuleService<GameCore::Rules::Religions::Instance>>(); };
    if (name == "TECHS") return [] { return std::make_unique<RuleService<GameCore::Rules::Techs::Instance>>(); };
    return {};
}

template<class Row, class Creator>
Id Install(std::vector<Row>& entries, const char* name, Creator create) {
    if (!name) return -1;
    const auto hash = GameCore::Utilities::MakeHash(name);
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

}

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bec6a0
Manager& Manager::Get(Simulation::Components::Game& game) { return *game.rules; }

// Linux XP2 RVA 0x2bec6b0
void Manager::Set(Simulation::Components::Game& game, Manager* owned) {
    if (game.rules.get() == owned) return;
    game.rules.reset();
    game.rules.reset(owned);
}

} // namespace GameCore::Rules

namespace GameCore::Rules::Districts {

// Linux XP2 RVA 0x2be2c10
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("DISTRICTS")));
}

} // namespace GameCore::Rules::Districts

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2dd0
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("ECONOMIC")));
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8b0
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("IMPROVEMENT")));
}

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3fa0
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("UNITS")));
}

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf59f0
Instance* Instance::Get(const GameCore::Rules::Manager& rules) {
    return dynamic_cast<Instance*>(rules.GetRules(GameCore::Utilities::MakeHash("YIELDS")));
}

} // namespace GameCore::Rules::Yields

namespace GameCore::Rules::Districts {

// Linux XP2 RVA 0x2be2ca0
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2be2cb0
void Instance::InitializePostLoad() {}

} // namespace GameCore::Rules::Districts

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea940
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bea950
void Instance::InitializePostLoad() {}

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5a80
void Instance::Initialize() { last_read_version = 0; }

// Linux XP2 RVA 0x2bf5a90
void Instance::InitializePostLoad() {}

} // namespace GameCore::Rules::Yields

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e50
void Instance::Initialize() { last_read_version = 0; }

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf4030
void Instance::Initialize() { last_read_version = 0; }

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2e60
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2be51e0
Simulation::Components::Id Instance::GetGoldPerPlayerForEmergency(const GameCore::Game::Eras& eras, Simulation::Components::Id gold_per_member_per_era) const {
    const auto era = eras.GetCurrentEra();
    if (static_cast<Simulation::Components::Hash>(era) >= eras.people.eras.size()) return 0;
    const auto whole = static_cast<Simulation::Components::Hash>(eras.people.eras[era].chronology) * gold_per_member_per_era;
    return static_cast<Simulation::Components::Id>(whole << 8);
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules {

// Linux XP2 RVA 0x2bec560
void Manager::Register(const char* name, Simulation::Components::Factory create) {
    if (name && !create) create = Simulation::Components::builtin_rule(name);
    Simulation::Components::Install(entries, name, std::move(create));
}

// Linux XP2 RVA 0x2bec430
Simulation::Components::Component* Manager::GetRules(Simulation::Components::Hash hash) const {
    for (const auto& entry : entries)
        if (entry.hash == hash) return entry.instance.get();
    return nullptr;
}

// Linux XP2 RVA 0x2bec2f0
void Manager::CreateRules() {
    for (auto& entry : entries) entry.instance = entry.create();
}

// Linux XP2 RVA 0x2bec330
void Manager::InitializeRules() {
    for (const auto& entry : entries)
        if (entry.instance) entry.instance->Initialize();
}

// Linux XP2 RVA 0x2bec370
void Manager::InitializePostLoad() {
    for (const auto& entry : entries)
        if (entry.instance) entry.instance->InitializePostLoad();
}

// Linux XP2 RVA 0x2bec3b0
void Manager::UninitializeRules() {
    for (const auto& entry : entries)
        if (entry.instance) entry.instance->Uninitialize();
    while (!entries.empty()) entries.pop_back();
}

// Linux XP2 RVA 0x2bec2c0
void Manager::Initialize() {
    CreateRules();
    InitializeRules();
}

// Linux XP2 RVA 0x2bec2e0
void Manager::Uninitialize() {
    UninitializeRules();
}

} // namespace GameCore::Rules

namespace GameCore::Player::Component {

// Linux XP2 RVA 0x2a65360
IInstance::IInstance() = default;

// Linux XP2 RVA 0x2a65380
IInstance::~IInstance() = default;

} // namespace GameCore::Player::Component

namespace GameCore::Player {

// Linux XP2 RVA 0x2b1c5e0
IInstance::IInstance() = default;

// Linux XP2 RVA 0x2b1c600
IInstance::~IInstance() { Clear(); }

// Release the two arrays in XP2 order, including reverse element destruction
// within each array. Reused simulator slots remain constructed after release.
void IInstance::Clear() {
    while (!ai.empty()) ai.pop_back();
    while (!regular.empty()) regular.pop_back();
}

IInstance& IInstance::operator=(IInstance&& source) noexcept {
    if (this != &source) {
        Clear();
        regular = std::move(source.regular);
        ai = std::move(source.ai);
    }
    return *this;
}

// Linux XP2 RVA 0x2b1c650
const Simulation::Components::Component* IInstance::GetComponentByIndex(Simulation::Components::Hash index) const {
    return index < regular.size() ? regular[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c670
Simulation::Components::Component* IInstance::EditComponentByIndex(Simulation::Components::Hash index) {
    return index < regular.size() ? regular[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c690
Simulation::Components::Hash IInstance::GetComponentCount() const { return static_cast<Simulation::Components::Hash>(regular.size()); }

// Linux XP2 RVA 0x2b1c6a0
void IInstance::AddComponent(std::unique_ptr<Simulation::Components::Component> entry) {
    regular.push_back(std::move(entry));
}

// Linux XP2 RVA 0x2b1c720
const Simulation::Components::Component* IInstance::GetAIComponentByIndex(Simulation::Components::Hash index) const {
    return index < ai.size() ? ai[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c740
Simulation::Components::Component* IInstance::EditAIComponentByIndex(Simulation::Components::Hash index) {
    return index < ai.size() ? ai[index].get() : nullptr;
}

// Linux XP2 RVA 0x2b1c760
Simulation::Components::Hash IInstance::GetAIComponentCount() const { return static_cast<Simulation::Components::Hash>(ai.size()); }

// Linux XP2 RVA 0x2b1c770
void IInstance::AddAIComponent(std::unique_ptr<Simulation::Components::Component> entry) {
    ai.push_back(std::move(entry));
}

} // namespace GameCore::Player

namespace Simulation::Components {

PlayerManager* Game::ActiveManager() const {
    if (auto* current = players.GetInstance()) return current;
    return base_player_manager.get();
}

// Linux XP2 RVA 0x2b51210
PlayerManager::PlayerManager() : storage(std::make_shared<Initialization::PlayerStorage>()) {
    storage->lists = {};
}

void PlayerManager::Bind(Initialization::Initializer& game) {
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
        auto& player = id == Initialization::Initializer::scratch_id ? storage->scratch : storage->players.at(id);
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

}

namespace GameCore::XP2::Context {

// Linux XP2 RVA 0x2d76ac0
void Instance::RegisterComponents(Simulation::Components::Hash) {}

} // namespace GameCore::XP2::Context

namespace Simulation::Components {

// Linux XP2 RVA 0x2a44360
Map::Map(Game& game) : parent(game) {}

const GameCore::Map::IInstance& Map::Geometry() const {
    // A registry can outlive the grid. Consult the owning game on every access.
    static const GameCore::Map::IInstance empty;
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
    GameCore::Map::Route::Manager::RegisterComponent(*this, "Route", ResolveMap(parent, "Route"));
    parent.EditParent().RegisterComponents(0x9946ba81);
}

}

namespace GameCore::XP2::Map {

// Linux XP2 RVA 0x2d7b570
Instance::Instance(Simulation::Components::Game& game) : Simulation::Components::Map(game) {}

// Linux XP2 RVA 0x2d7b590
void Instance::RegisterComponents() {
    Simulation::Components::Map::RegisterComponents();
    GameCore::Map::Feature::Manager::RegisterComponent(*this, "Feature", Simulation::Components::ResolveMap(parent, "Feature"));
    GameCore::Map::River::Manager::RegisterComponent(*this, "River", Simulation::Components::ResolveMap(parent, "River"));
    for (const char* name : {"Terrain", "Territories", "TerritoryBuilder"})
        RegisterComponent(name, Simulation::Components::ResolveMap(parent, name));
}

} // namespace GameCore::XP2::Map

namespace Simulation::Components {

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
    CoreComponentContainer<LiveEntry>::Clear(live);
}

// Linux XP2 RVA 0x2662330
void GameComponents::AddComponent(std::unique_ptr<Component> instance, const char* name) {
    CoreComponentContainer<LiveEntry>::Add(live, std::move(instance), name,
                                            name ? GameCore::Utilities::MakeHash(name) : 0);
}

// Linux XP2 RVA 0x26a8de0
const Component* GameComponents::GetComponentByName(const char* name) const {
    return CoreComponentContainer<LiveEntry>::Find(live, name);
}

// Linux XP2 RVA 0x2660620
const Game& Game::Get(const Initialization::Initializer& context) { return *context.components; }

// Linux XP2 RVA 0x2660630
Game& Game::Edit(Initialization::Initializer& context) { return *context.components; }

// Linux XP2 RVA 0x2660660
bool Game::IsInstanced(const Initialization::Initializer& context) { return context.components != nullptr; }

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
const GameCore::Game::GreatPeople* GreatPeopleComponent::Get(const Game& game) {
    const auto* component = dynamic_cast<const GreatPeopleComponent*>(game.GetComponentByIndex(game.great_people_index));
    return component ? &component->people : nullptr;
}

// Linux XP2 RVA 0x29ce160
GameCore::Game::GreatPeople* GreatPeopleComponent::Edit(Game& game) {
    auto* component = dynamic_cast<GreatPeopleComponent*>(game.EditComponentByIndex(game.great_people_index));
    return component ? &component->people : nullptr;
}

// Linux XP2 RVA 0x29ce180
void GreatPeopleComponent::RegisterComponent(Game& game, const char* name, Factory factory) {
    game.great_people_index = game.RegisterComponent(name, std::move(factory));
    game.great_people_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x29ce200
std::unique_ptr<GreatPeopleComponent> GreatPeopleComponent::CreateComponent(
        Initialization::Initializer& game, GameCore::Game::GreatPeople& people) {
    return std::make_unique<GreatPeopleComponent>(game, people);
}

// Linux XP2 RVA 0x2660e50
void Game::RegisterComponents() {
    EditParent().RegisterComponents(0xbd0269dd);
}

}

namespace GameCore::XP2::Game {

// Linux XP2 RVA 0x2d76d20
void Instance::RegisterComponents() {
    Simulation::Components::Game::RegisterComponents();
    for (const char* name : {
        "UnitManager", "Notifications", "ObjectPairing", "UnitCommands", "UnitOperations",
        "UnitUpgrade", "CityCommands", "CityOperations", "FalloutManager", "Culture",
        "GameReligion", "GameNationalParks", "GameArchaeology", "BarbarianManager",
        "DiplomaticRelations", "GossipManager", "TradeManager", "NameManager", "GreatPeople",
        "FreeCitiesManager", "EmergencyManager", "GameEras", "HistoryManager", "SecretSocietyManager",
        "GameStats", "Techs", "HeroesManager", "GameClimate", "RandomEvents", "WorldCongress",
        "BehaviorTreeFactory", "GameEconomic", "GameQuests", "BoostManager"}) {
        if (std::string_view{name} == "Culture")
            GameCore::Game::Culture::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "NameManager")
            GameCore::Game::NameManager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "BoostManager")
            GameCore::Boost::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "Techs")
            GameCore::Game::Techs::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "DiplomaticRelations")
            GameCore::Game::DiplomaticRelations::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "FreeCitiesManager")
            free_cities_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameStats") {
            stats_index = RegisterComponent(name, [this, create = resolve(Simulation::Components::Group::game, name)] {
                auto component = create();
                if (auto* stats = dynamic_cast<GameCore::Game::Stats*>(component.get())) stats->parent = this;
                return component;
            });
        }
        else if (std::string_view{name} == "BarbarianManager")
            GameCore::Barbarian::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "UnitManager")
            GameCore::Unit::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "UnitCommands")
            unit_commands_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "UnitOperations")
            unit_operations_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "ObjectPairing")
            pairing_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "UnitUpgrade")
            unit_upgrade_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameArchaeology")
            Simulation::Components::GameArchaeologyComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GreatPeople")
            Simulation::Components::GreatPeopleComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "CityOperations")
            GameCore::City::Operations::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "Notifications")
            GameCore::Reporting::Notification::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "CityCommands")
            GameCore::City::Commands::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "FalloutManager")
            GameCore::Game::Fallout::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameClimate")
            GameCore::Game::Climate::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "RandomEvents")
            Simulation::RandomEvents::Component::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "HistoryManager")
            GameCore::Game::History::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "SecretSocietyManager")
            GameCore::Game::SecretSocietyManager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameEconomic")
            GameCore::Game::Economic::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "TradeManager")
            Simulation::Components::TradeComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameReligion")
            Simulation::Religion::GameReligionComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameQuests")
            Simulation::Components::QuestsComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameEras")
            Simulation::Components::ErasComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "EmergencyManager")
            Simulation::Components::EmergencyComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "WorldCongress")
            Simulation::Components::CongressComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "HeroesManager")
            Simulation::Components::HeroesComponent::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
    }
    for (const char* name : {
        "APPEAL", "BUILDINGS", "CITIES", "CIVICS", "CIVILIZATIONS", "COMBAT", "DIPLOMACY",
        "DISTRICTS", "ECONOMIC", "ERA", "ESPIONAGE", "GOVERNMENTS", "IMPROVEMENT", "MOVEMENT",
        "PLACEMENT", "PLAYERS", "RELIGIONS", "TECHS", "UNITS", "YIELDS"})
        rules->Register(name, resolve(Simulation::Components::Group::rule, name));
}

} // namespace GameCore::XP2::Game

namespace Simulation::Components {

// Linux XP2 RVA 0x26615a0
PlayerManager& Game::CreatePlayerManager() {
    base_player_manager = std::make_unique<PlayerManager>();
    if (state) base_player_manager->Bind(state->game);
    return *base_player_manager;
}

}

namespace GameCore::XP2::Game {

// Linux XP2 RVA 0x2d76b90
Simulation::Components::PlayerManager& Instance::CreatePlayerManager() {
    players.SetInstance(new Simulation::Components::PlayerManager);
    auto& manager = *players.GetInstance();
    if (state) manager.Bind(state->game);
    GameCore::Player::Bonuses::Register(manager, "Bonuses", resolve(Simulation::Components::Group::player, "Bonuses"));
    GameCore::Player::Governors::Register(manager, "Governors", resolve(Simulation::Components::Group::player, "Governors"));
    GameCore::Player::Congress::Register(manager, "Congress", resolve(Simulation::Components::Group::player, "Congress"));
    manager.RegisterAIComponent("AIGovernors", resolve(Simulation::Components::Group::player_ai, "AIGovernors"));
    return manager;
}

} // namespace GameCore::XP2::Game

namespace Simulation::Components {

// Linux XP2 RVA 0x2661610
std::unique_ptr<Map> Game::CreateMap() {
    return std::make_unique<Map>(*this);
}

}

namespace GameCore::XP2::Game {

// Linux XP2 RVA 0x2d77f20
std::unique_ptr<Simulation::Components::Map> Instance::CreateMap() {
    return std::make_unique<GameCore::XP2::Map::Instance>(*this);
}

} // namespace GameCore::XP2::Game

namespace Simulation::Components {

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
    return CoreComponentContainer<LiveEntry>::At(live, GetComponentCount(), index);
}

// Linux XP2 RVA 0x264c090
Component* Game::EditComponentByIndex(Hash index) {
    return CoreComponentContainer<LiveEntry>::At(live, GetComponentCount(), index);
}

// Linux XP2 RVA 0x2661540
void Game::UninitializeComponents() {
    for (auto count = GetComponentCount(); count > 0; --count)
        EditComponentByIndex(count - 1)->Uninitialize();
}

} // namespace Simulation::Components

namespace GameCore::Player::Component {

// XP2 pending 0x2a65390
void IInstance::Destruct() {
    /* XP2 assembly
    0x2a65390: ud2
    */
    ::xp2::unimplemented(0x2a65390);
}

} // namespace GameCore::Player::Component

namespace GameCore::Player {

// XP2 pending 0x2b1c630
void IInstance::Destruct() {
    /* XP2 assembly
    0x2b1c630: push   rbx
    0x2b1c631: mov    rbx,rdi
    0x2b1c634: call   1ea7c60 <GameCore::Player::IInstance::~IInstance()@plt>
    0x2b1c639: mov    rdi,rbx
    0x2b1c63c: pop    rbx
    0x2b1c63d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2b1c630);
}

} // namespace GameCore::Player

namespace GameCore::Rules::Districts {

// XP2 pending 0x2be2c20
bool Instance::IsKindOf(unsigned int uiType) const {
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
    ::xp2::unimplemented(0x2be2c20);
}

// XP2 pending 0x2be2c40
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2c40: cmp    esi,0xd3def9cc
    0x2be2c46: sete   al
    0x2be2c49: ret
    */
    ::xp2::unimplemented(0x2be2c40);
}

// XP2 pending 0x2be2c50
void Instance::Construct() {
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
    ::xp2::unimplemented(0x2be2c50);
}

// XP2 pending 0x2be2c80
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2c80: lea    rax,[rdi+0x8]
    0x2be2c84: mov    rdi,rsi
    0x2be2c87: mov    rsi,rax
    0x2be2c8a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2be2c80);
}

// XP2 pending 0x2be2c90
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2c90: ret
    */
    ::xp2::unimplemented(0x2be2c90);
}

// XP2 pending 0x2be2cc0
void Instance::Uninitialize(::xp2::NativeCall) {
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
    ::xp2::unimplemented(0x2be2cc0);
}

// XP2 pending 0x2be2d50
void Instance::Destruct() {
    /* XP2 assembly
    0x2be2d50: push   rbx
    0x2be2d51: mov    rbx,rdi
    0x2be2d54: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be2d59: mov    rdi,rbx
    0x2be2d5c: pop    rbx
    0x2be2d5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2be2d50);
}

// XP2 pending 0x2be2d70
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2be2d70: mov    eax,0xd3def9cc
    0x2be2d75: ret
    */
    ::xp2::unimplemented(0x2be2d70);
}

} // namespace GameCore::Rules::Districts

namespace GameCore::Rules::Economic {

// XP2 pending 0x2be2de0
bool Instance::IsKindOf(unsigned int uiType) const {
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
    ::xp2::unimplemented(0x2be2de0);
}

// XP2 pending 0x2be2e00
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be2e00: cmp    esi,0xe2d56ff4
    0x2be2e06: sete   al
    0x2be2e09: ret
    */
    ::xp2::unimplemented(0x2be2e00);
}

// XP2 pending 0x2be2e10
void Instance::Construct() {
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
    ::xp2::unimplemented(0x2be2e10);
}

// XP2 pending 0x2be2e30
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be2e30: lea    rax,[rdi+0x8]
    0x2be2e34: mov    rdi,rsi
    0x2be2e37: mov    rsi,rax
    0x2be2e3a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2be2e30);
}

// XP2 pending 0x2be2e40
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be2e40: ret
    */
    ::xp2::unimplemented(0x2be2e40);
}

// XP2 pending 0x2be2e70
void Instance::Uninitialize(::xp2::NativeCall) {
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
    ::xp2::unimplemented(0x2be2e70);
}

// Linux XP2 RVA 0x2be36f0
bool Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    const auto* row = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    return row && (row->GetHousing() > 0 || row->IsAqueduct() || row->IsCityCenter());
}

// Linux XP2 RVA 0x2be3930
int Instance::AdjustForGameSpeedInverted(int iStandardSpeedValue) {
    const auto speed = GameCore::Context::Globals::GetConfiguration()->GetGameSpeedType();
    const auto index = GameCore::Types::GetIndex(static_cast<GameCore::GameSpeedTypes>(speed));
    const auto* row = GameCore::Definitions::GetGameSpeedDefinitions().At(static_cast<unsigned>(index));
    const auto multiplier = row->GetCostMultiplier();
    return multiplier > 0 ? GameCore::Utilities::ScaleByPercentageInvertedClamped(iStandardSpeedValue, multiplier)
                          : iStandardSpeedValue;
}

// Linux XP2 RVA 0x2be52f0
int Instance::GetFavorForEmergency() {
    return GameCore::Context::Globals::GetParameters()->EMERGENCY_FAVOR();
}

} // namespace GameCore::Rules::Economic

namespace Simulation::Components {

namespace {
const PlayerManager* emergency_players() {
    const auto* context = GameCore::Context::Globals::GetContext();
    const auto* game = context ? context->stream.game.components : nullptr;
    return game && game->players.HasInstance() ? game->players.Get() : nullptr;
}

Id scaled_favor(Id base, Id modifier) {
    // XP2 truncates the product to EAX before signed division.
    return static_cast<Id>(Hash(base) * (100u + Hash(modifier))) / 100;
}
}

}

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be5300
int Instance::GetPlayerFavorForMemberSucceedEmergency(GameCore::PlayerTypes player) {
    const auto base = GetFavorForEmergency();
    const auto* players = Simulation::Components::emergency_players();
    if (!players) return base;
    return Simulation::Components::scaled_favor(base, GameCore::Player::Congress::Get(*players, Simulation::Components::Id(player))->GetEmergencyMemberFavorModifier());
}

// Linux XP2 RVA 0x2be5350
int Instance::GetPlayerFavorForTargetSucceedEmergency(GameCore::PlayerTypes player) {
    if (Simulation::Components::Id(player) == -1) return 0;
    const auto base = GetFavorForEmergency();
    const auto* players = Simulation::Components::emergency_players();
    if (!players) return base;
    return Simulation::Components::scaled_favor(base, GameCore::Player::Congress::Get(*players, Simulation::Components::Id(player))->GetEmergencyTargetFavorModifier());
}

// XP2 pending 0x2be5c70
void Instance::Destruct() {
    /* XP2 assembly
    0x2be5c70: push   rbx
    0x2be5c71: mov    rbx,rdi
    0x2be5c74: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2be5c79: mov    rdi,rbx
    0x2be5c7c: pop    rbx
    0x2be5c7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2be5c70);
}

// XP2 pending 0x2be5c90
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2be5c90: mov    eax,0xe2d56ff4
    0x2be5c95: ret
    */
    ::xp2::unimplemented(0x2be5c90);
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Improvements {

// XP2 pending 0x2bea8c0
bool Instance::IsKindOf(unsigned int uiType) const {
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
    ::xp2::unimplemented(0x2bea8c0);
}

// XP2 pending 0x2bea8e0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bea8e0: cmp    esi,0xd23c514a
    0x2bea8e6: sete   al
    0x2bea8e9: ret
    */
    ::xp2::unimplemented(0x2bea8e0);
}

// XP2 pending 0x2bea8f0
void Instance::Construct() {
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
    ::xp2::unimplemented(0x2bea8f0);
}

// XP2 pending 0x2bea920
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bea920: lea    rax,[rdi+0x8]
    0x2bea924: mov    rdi,rsi
    0x2bea927: mov    rsi,rax
    0x2bea92a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bea920);
}

// XP2 pending 0x2bea930
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bea930: ret
    */
    ::xp2::unimplemented(0x2bea930);
}

// XP2 pending 0x2bea960
void Instance::Uninitialize(::xp2::NativeCall) {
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
    ::xp2::unimplemented(0x2bea960);
}

// XP2 pending 0x2bec190
void Instance::Destruct() {
    /* XP2 assembly
    0x2bec190: push   rbx
    0x2bec191: mov    rbx,rdi
    0x2bec194: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bec199: mov    rdi,rbx
    0x2bec19c: pop    rbx
    0x2bec19d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bec190);
}

// XP2 pending 0x2bec1b0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bec1b0: mov    eax,0xd23c514a
    0x2bec1b5: ret
    */
    ::xp2::unimplemented(0x2bec1b0);
}

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules {

// XP2 pending 0x2bec250
// XP2 pending 0x2bec2a0
void Manager::Destruct() {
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
    /* XP2 assembly
    0x2bec2a0: push   rbx
    0x2bec2a1: mov    rbx,rdi
    0x2bec2a4: call   1ebbe60 <GameCore::Rules::Manager::~Manager()@plt>
    0x2bec2a9: mov    rdi,rbx
    0x2bec2ac: pop    rbx
    0x2bec2ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bec250);
}

// XP2 pending 0x2bec650
void Manager::Create() {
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
    ::xp2::unimplemented(0x2bec650);
}

// XP2 pending 0x2bec830
void Manager::Construct() {
    /* XP2 assembly
    0x2bec830: mov    rax,QWORD PTR [rip+0xf1b421]        # 3b07c58 <vtable for GameCore::Rules::Manager+0x24450>
    0x2bec837: add    rax,0x10
    0x2bec83b: mov    QWORD PTR [rdi],rax
    0x2bec83e: xorps  xmm0,xmm0
    0x2bec841: movups XMMWORD PTR [rdi+0x8],xmm0
    0x2bec845: mov    QWORD PTR [rdi+0x18],0x0
    0x2bec84d: ret
    */
    ::xp2::unimplemented(0x2bec830);
}

// XP2 pending 0x2bec7e0
Manager::Entry::Entry() {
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
    ::xp2::unimplemented(0x2bec7e0);
}

// XP2 pending 0x2bec810
Manager::Entry::~Entry() {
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
    ::xp2::unimplemented(0x2bec810);
}

// XP2 pending 0x2becb40
Manager::Entry::Entry(Manager::Entry &&) {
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
    ::xp2::unimplemented(0x2becb40);
}

} // namespace GameCore::Rules

namespace GameCore::Rules::Units {

// XP2 pending 0x2bf3fb0
bool Instance::IsKindOf(unsigned int uiType) const {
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
    ::xp2::unimplemented(0x2bf3fb0);
}

// XP2 pending 0x2bf3fd0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf3fd0: cmp    esi,0xe11b4906
    0x2bf3fd6: sete   al
    0x2bf3fd9: ret
    */
    ::xp2::unimplemented(0x2bf3fd0);
}

// XP2 pending 0x2bf3fe0
void Instance::Construct() {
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
    ::xp2::unimplemented(0x2bf3fe0);
}

// XP2 pending 0x2bf4010
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf4010: lea    rax,[rdi+0x8]
    0x2bf4014: mov    rdi,rsi
    0x2bf4017: mov    rsi,rax
    0x2bf401a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bf4010);
}

// XP2 pending 0x2bf4020
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf4020: ret
    */
    ::xp2::unimplemented(0x2bf4020);
}

// XP2 pending 0x2bf4040
void Instance::InitializePostLoad(::xp2::NativeCall) {
    /* XP2 assembly
    0x2bf4040: ret
    */
    ::xp2::unimplemented(0x2bf4040);
}

// XP2 pending 0x2bf4050
void Instance::Uninitialize(::xp2::NativeCall) {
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
    ::xp2::unimplemented(0x2bf4050);
}

// XP2 pending 0x2bf56c0
void Instance::Destruct() {
    /* XP2 assembly
    0x2bf56c0: push   rbx
    0x2bf56c1: mov    rbx,rdi
    0x2bf56c4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf56c9: mov    rdi,rbx
    0x2bf56cc: pop    rbx
    0x2bf56cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bf56c0);
}

// XP2 pending 0x2bf56e0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bf56e0: mov    eax,0xe11b4906
    0x2bf56e5: ret
    */
    ::xp2::unimplemented(0x2bf56e0);
}

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Yields {

// XP2 pending 0x2bf5a00
bool Instance::IsKindOf(unsigned int uiType) const {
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
    ::xp2::unimplemented(0x2bf5a00);
}

// XP2 pending 0x2bf5a20
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2bf5a20: cmp    esi,0x83626bbf
    0x2bf5a26: sete   al
    0x2bf5a29: ret
    */
    ::xp2::unimplemented(0x2bf5a20);
}

// XP2 pending 0x2bf5a30
void Instance::Construct() {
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
    ::xp2::unimplemented(0x2bf5a30);
}

// XP2 pending 0x2bf5a60
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2bf5a60: lea    rax,[rdi+0x8]
    0x2bf5a64: mov    rdi,rsi
    0x2bf5a67: mov    rsi,rax
    0x2bf5a6a: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    ::xp2::unimplemented(0x2bf5a60);
}

// XP2 pending 0x2bf5a70
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2bf5a70: ret
    */
    ::xp2::unimplemented(0x2bf5a70);
}

// XP2 pending 0x2bf5aa0
void Instance::Uninitialize(::xp2::NativeCall) {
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
    ::xp2::unimplemented(0x2bf5aa0);
}

// Linux XP2 RVA 0x2bf6880
Simulation::Components::Id Instance::GetAdjacencyYield(const GameCore::Map::Instance& owner, Simulation::PlotYield::PlotInput input,
    Simulation::Components::Id player, Simulation::Components::Hash city, Simulation::Components::Id district, Simulation::Components::Id yield) {
    const auto* plot = input.is_final_kind_of(0) ? &input.plot : owner.grid.GetPlot(input.plot.GetLocation());
    return owner.GetImprovementYields().GetPlayerDistrictYieldFrom(player, city, district, yield, plot);
}

// XP2 pending 0x2bf6ba0
void Instance::Destruct() {
    /* XP2 assembly
    0x2bf6ba0: push   rbx
    0x2bf6ba1: mov    rbx,rdi
    0x2bf6ba4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bf6ba9: mov    rdi,rbx
    0x2bf6bac: pop    rbx
    0x2bf6bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2bf6ba0);
}

// XP2 pending 0x2bf6bc0
unsigned int Instance::GetID() const {
    /* XP2 assembly
    0x2bf6bc0: mov    eax,0x83626bbf
    0x2bf6bc5: ret
    */
    ::xp2::unimplemented(0x2bf6bc0);
}

} // namespace GameCore::Rules::Yields

namespace GameCore::XP2::Context {

// XP2 pending 0x2d769b0
void Instance::Construct() {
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
    ::xp2::unimplemented(0x2d769b0);
}

// XP2 pending 0x2d769d0
GameCore::Game::Instance * Instance::CreateGame() {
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
    ::xp2::unimplemented(0x2d769d0);
}

// XP2 pending 0x2d76a50
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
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
    ::xp2::unimplemented(0x2d76a50);
}

// XP2 pending 0x2d76ad0
::Types::GUID Instance::GetDLLGUID() const {
    /* XP2 assembly
    0x2d76ad0: mov    rcx,QWORD PTR [rip+0xd94329]        # 3b0ae00 <GameCore::XP2::Context::CIV6_DLL_GUID-0xf5858>
    0x2d76ad7: mov    rax,QWORD PTR [rcx]
    0x2d76ada: mov    rdx,QWORD PTR [rcx+0x8]
    0x2d76ade: ret
    */
    ::xp2::unimplemented(0x2d76ad0);
}

// XP2 pending 0x2d76ae0
const char * Instance::GetDLLVersion() const {
    /* XP2 assembly
    0x2d76ae0: mov    rax,QWORD PTR [rip+0xd9ecd1]        # 3b157b8 <GameCore::XP2::Context::CIV6_DLL_VERSION-0xeaeb0>
    0x2d76ae7: mov    rax,QWORD PTR [rax]
    0x2d76aea: ret
    */
    ::xp2::unimplemented(0x2d76ae0);
}

// XP2 pending 0x2d76af0
void Instance::GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const {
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
    ::xp2::unimplemented(0x2d76af0);
}

// XP2 pending 0x2d76b50
void Instance::Destruct() {
    /* XP2 assembly
    0x2d76b50: push   rbx
    0x2d76b51: mov    rbx,rdi
    0x2d76b54: call   1fa7fa0 <GameCore::Context::Instance::~Instance()@plt>
    0x2d76b59: mov    rdi,rbx
    0x2d76b5c: pop    rbx
    0x2d76b5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d76b50);
}

} // namespace GameCore::XP2::Context

namespace GameCore::XP2::Game {

// XP2 pending 0x2d787c0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d787c0: push   rbx
    0x2d787c1: mov    rbx,rdi
    0x2d787c4: call   1e31f30 <GameCore::Game::Instance::~Instance()@plt>
    0x2d787c9: mov    rdi,rbx
    0x2d787cc: pop    rbx
    0x2d787cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d787c0);
}

} // namespace GameCore::XP2::Game

namespace GameCore::XP2::Map {

// XP2 pending 0x2d7b7c0
void Instance::Destruct() {
    /* XP2 assembly
    0x2d7b7c0: push   rbx
    0x2d7b7c1: mov    rbx,rdi
    0x2d7b7c4: call   1e02a30 <GameCore::Map::Instance::~Instance()@plt>
    0x2d7b7c9: mov    rdi,rbx
    0x2d7b7cc: pop    rbx
    0x2d7b7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2d7b7c0);
}

} // namespace GameCore::XP2::Map

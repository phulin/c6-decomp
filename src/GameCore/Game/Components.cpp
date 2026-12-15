#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Definition/Collections.hpp"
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
#include "Simulation/Components/PlayerManager.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include <cstring>
#include <stdexcept>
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
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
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

namespace Simulation::Components {
namespace {
GameCore::Rules::Manager::Creator builtin_rule(std::string_view name, const RuleWorld& world) {
    if (name == "APPEAL") return [planting = world.planting](const auto& slot) {
        if (!planting) throw std::logic_error("missing appeal planting rules");
        return GameCore::Rules::Appeal::Create(slot, *planting);
    };
    if (name == "CITIES") return [sites = world.sites](const auto& slot) {
        if (!sites) throw std::logic_error("missing city construction world");
        return GameCore::Rules::Cities::Create(slot, *sites);
    };
    if (name == "DIPLOMACY") return GameCore::Rules::Diplomacy::Create;
    if (name == "PLACEMENT") return [units = world.units, reports = world.reports, plots = world.plots](const auto& slot) {
        if (!units || !reports || !plots) throw std::logic_error("missing placement world");
        return GameCore::Rules::Placement::Create(slot, *units, *reports, *plots);
    };
    if (name == "BUILDINGS") return GameCore::Rules::Buildings::Create;
    if (name == "CIVICS") return GameCore::Rules::Civics::Create;
    if (name == "CIVILIZATIONS") return GameCore::Rules::Civilizations::Create;
    if (name == "ERA") return GameCore::Rules::Era::Create;
    if (name == "GOVERNMENTS") return GameCore::Rules::Governments::Create;
    if (name == "RELIGIONS") return GameCore::Rules::Religions::Create;
    if (name == "TECHS") return GameCore::Rules::Techs::Create;
    if (name == "DISTRICTS") return GameCore::Rules::Districts::Create;
    if (name == "ECONOMIC") return GameCore::Rules::Economic::Create;
    if (name == "IMPROVEMENT") return GameCore::Rules::Improvements::Create;
    if (name == "UNITS") return GameCore::Rules::Units::Create;
    if (name == "YIELDS") return GameCore::Rules::Yields::Create;
    if (name == "PLAYERS") return GameCore::Rules::Players::Create;
    if (name == "COMBAT") return GameCore::Rules::Combat::Create;
    if (name == "MOVEMENT") return GameCore::Rules::Movement::Create;
    if (name == "ESPIONAGE") return GameCore::Rules::Espionage::Create;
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

Simulation::Components::Component* Manager::Entry::GetInstance() const {
    return slot ? slot->instance.get() : nullptr;
}

// Linux XP2 RVA 0x2bec250
// Linux XP2 RVA 0x2bec2a0
Manager::~Manager() { Uninitialize(); }

// Linux XP2 RVA 0x2bec650
void Manager::Create(Simulation::Components::Game& game) {
    if (!game.rules) game.rules = std::make_unique<Manager>();
}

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
    if (!name) return;
    const auto hash = GameCore::Utilities::MakeHash(name);
    Entry registration;
    registration.name = name;
    registration.hash = hash;
    if (create) {
        registration.create = [factory = std::move(create)](const auto& slot) {
            return Simulation::Components::Rule::Install(slot, factory());
        };
    } else {
        registration.create = Simulation::Components::builtin_rule(name, world);
    }
    for (auto& entry : entries) {
        if (entry.hash != hash) continue;
        entry.name = std::move(registration.name);
        entry.create = std::move(registration.create);
        return;
    }
    entries.push_back(std::move(registration));
}

// Linux XP2 RVA 0x2bec430
Simulation::Components::Component* Manager::GetRules(Simulation::Components::Hash hash) const {
    for (const auto& entry : entries)
        if (entry.hash == hash) return entry.GetInstance();
    return nullptr;
}

// Linux XP2 RVA 0x2bec2f0
void Manager::CreateRules() {
    for (auto& entry : entries) {
        if (!entry.slot) entry.slot = std::make_shared<Simulation::Components::RuleSlot>();
        entry.create(entry.slot);
    }
}

// Linux XP2 RVA 0x2bec330
void Manager::InitializeRules() {
    for (const auto& entry : entries)
        if (auto* instance = entry.GetInstance()) instance->Initialize();
}

// Linux XP2 RVA 0x2bec370
void Manager::InitializePostLoad() {
    for (const auto& entry : entries)
        if (auto* instance = entry.GetInstance()) instance->InitializePostLoad();
}

// Linux XP2 RVA 0x2bec3b0
void Manager::UninitializeRules() {
    for (const auto& entry : entries)
        if (auto* instance = entry.GetInstance()) instance->Uninitialize();
    while (!entries.empty()) {
        if (auto& slot = entries.back().slot) slot->instance.reset();
        entries.pop_back();
    }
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
    for (auto& player : roster) player.registry = this;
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
    if (!name) return -1;
    const auto hash = GameCore::Utilities::MakeHash(name);
    for (std::size_t i = 0; i < entries.size(); ++i) {
        auto& entry = entries[i];
        if (entry.hash != hash) continue;
        entry.name = name;
        entry.create = create;
        return static_cast<Id>(i);
    }
    ComponentEntry entry;
    entry.hash = hash;
    entry.name = name;
    entry.create = create;
    entries.push_back(std::move(entry));
    return static_cast<Id>(entries.size() - 1);
}

namespace {
MapFactory ResolveMap(Game& game, std::string_view name) {
    if (game.resolve_map) return game.resolve_map(name);
    if (name == "Route" && game.state && game.state->game.map_instance) {
        return [&game](GameCore::Map::IInstance*) {
            return GameCore::Map::Route::Manager::CreateComponent(game.state->game.map_instance);
        };
    }
    if (name == "Terrain") {
        return [](GameCore::Map::IInstance* owner) {
            return std::unique_ptr<GameCore::Map::Terrain::Manager>(
                GameCore::Map::Terrain::Manager::CreateComponent(owner));
        };
    }
    return {};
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
    for (const auto& entry : entries) {
        auto instance = entry.create(this);
        AddComponent(std::move(instance), entry.name.c_str());
    }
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

Instance::Instance(Simulation::Components::Context& parent, Simulation::Components::Resolve resolve)
    : Simulation::Components::Game(parent, std::move(resolve)) {}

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
            GameCore::FreeCities::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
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
        else if (std::string_view{name} == "ObjectPairing") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::ObjectPairing::Manager::CreateComponent;
            GameCore::ObjectPairing::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "UnitCommands") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::XP2::Unit::Commands::Manager::CreateComponent;
            GameCore::Unit::Commands::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "UnitOperations")
            Simulation::UnitOperations::Registry::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "UnitUpgrade")
            GameCore::Unit::Upgrade::Manager::RegisterComponent(*this, name, resolve(Simulation::Components::Group::game, name));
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
        else if (std::string_view{name} == "BehaviorTreeFactory")
            behavior_tree_factory_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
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
    auto create = resolve(Simulation::Components::Group::player_ai, "AIGovernors");
    if (!create) create = [] { return std::unique_ptr<GameCore::AI::Governors>(GameCore::AI::Governors::Create()); };
    GameCore::AI::Governors::Register(manager, "AIGovernors", std::move(create));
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

// Linux XP2 RVA 0x2be2c20
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2be2c40
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2be2c50
Instance::Instance() = default;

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

// Linux XP2 RVA 0x2be2cc0
void Instance::Uninitialize() { ReleaseInstance(); }

// Linux XP2 RVA 0x2be2d50
Instance::~Instance() = default;

// Linux XP2 RVA 0x2be2d70
unsigned int Instance::GetID() const { return 0xd3def9cc; }

} // namespace GameCore::Rules::Districts

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be2de0
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2be2e00
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2be2e10
Instance::Instance() = default;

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

// Linux XP2 RVA 0x2be2e70
void Instance::Uninitialize() { ReleaseInstance(); }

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

// Linux XP2 RVA 0x2be5c70
Instance::~Instance() = default;

// Linux XP2 RVA 0x2be5c90
unsigned int Instance::GetID() const { return 0xe2d56ff4; }

} // namespace GameCore::Rules::Economic

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8c0
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2bea8e0
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bea8f0
Instance::Instance() = default;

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

// Linux XP2 RVA 0x2bea960
void Instance::Uninitialize() { ReleaseInstance(); }

// Linux XP2 RVA 0x2bec190
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bec1b0
unsigned int Instance::GetID() const { return 0xd23c514a; }

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Units {

// Linux XP2 RVA 0x2bf3fb0
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2bf3fd0
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf3fe0
Instance::Instance() = default;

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

// Linux XP2 RVA 0x2bf4040
void Instance::InitializePostLoad() {}

// Linux XP2 RVA 0x2bf4050
void Instance::Uninitialize() { ReleaseInstance(); }

// Linux XP2 RVA 0x2bf56c0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bf56e0
unsigned int Instance::GetID() const { return 0xe11b4906; }

} // namespace GameCore::Rules::Units

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5a00
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2bf5a20
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2bf5a30
Instance::Instance() = default;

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

// Linux XP2 RVA 0x2bf5aa0
void Instance::Uninitialize() { ReleaseInstance(); }

// Linux XP2 RVA 0x2bf6880
Simulation::Components::Id Instance::GetAdjacencyYield(const GameCore::Map::Instance& owner, Simulation::PlotYield::PlotInput input,
    Simulation::Components::Id player, Simulation::Components::Hash city, Simulation::Components::Id district, Simulation::Components::Id yield) {
    const auto* plot = input.is_final_kind_of(0) ? &input.plot : owner.grid.GetPlot(input.plot.GetLocation());
    return owner.GetImprovementYields().GetPlayerDistrictYieldFrom(player, city, district, yield, plot);
}

// Linux XP2 RVA 0x2bf6ba0
Instance::~Instance() = default;

// Linux XP2 RVA 0x2bf6bc0
unsigned int Instance::GetID() const { return 0x83626bbf; }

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

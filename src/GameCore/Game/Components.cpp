#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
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
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include <cstring>
#include <stdexcept>
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/GreatPeople.hpp"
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

namespace {
template<class Entry, class Creator>
Hash RegisterPlayerComponent(std::vector<Entry>& registry, const char* name, const Creator& create) {
    if (!name) return UINT32_MAX;
    const auto hash = GameCore::Utilities::MakeHash(name);
    for (Hash i = 0; i < registry.size(); ++i) {
        auto& entry = registry[i];
        if (entry.m_uiID != hash) continue;
        entry.m_szID = name;
        entry.m_kCreator = create;
        return i;
    }
    Entry entry;
    entry.m_uiID = hash;
    entry.m_szID = name;
    entry.m_kCreator = create;
    registry.push_back(std::move(entry));
    return static_cast<Hash>(registry.size() - 1);
}
} // namespace

// Linux XP2 RVA 0x2b52ff0
Hash PlayerManager::RegisterComponent(const char* name, GameCore::Player::CreateComponentFunc create) {
    return RegisterPlayerComponent(entries, name, create);
}

// Linux XP2 RVA 0x2b53120
Hash PlayerManager::RegisterAIComponent(const char* name, GameCore::Player::CreateAIComponentFunc create) {
    return RegisterPlayerComponent(ai_entries, name, create);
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

GameCore::Map::Instance* Map::World() const {
    return parent.state ? parent.state->game.map_instance : nullptr;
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
MapFactory ResolveRoute(Game& game) {
    if (game.resolve_map) return game.resolve_map("Route");
    if (!game.state || !game.state->game.map_instance) return {};
    return [&game](GameCore::Map::IInstance*) {
        return GameCore::Map::Route::Manager::CreateComponent(game.state->game.map_instance);
    };
}

template<class T>
void RegisterMapComponent(Map& map, const char* name,
                          std::unique_ptr<T> GameCore::Map::Instance::*standalone = nullptr) {
    auto create = map.parent.resolve_map ? map.parent.resolve_map(name) : MapFactory{};
    if (!create) {
        create = [standalone](GameCore::Map::IInstance* owner) {
            // A host can populate territories before installing its XP2 registry.
            if (standalone) {
                auto* registry = dynamic_cast<Map*>(owner);
                auto* world = registry ? registry->World() : nullptr;
                if (world && world->*standalone) {
                    auto existing = std::move(world->*standalone);
                    existing->parent = owner;
                    return existing;
                }
            }
            return std::unique_ptr<T>(T::CreateComponent(owner));
        };
    }
    T::RegisterComponent(map, name, std::move(create));
}
} // namespace

// Linux XP2 RVA 0x2a488e0
void Map::RegisterComponents() {
    GameCore::Map::Route::Manager::RegisterComponent(*this, "Route", ResolveRoute(parent));
    parent.EditParent().RegisterComponents(0x9946ba81);
}

}

namespace GameCore::XP2::Map {

// Linux XP2 RVA 0x2d7b570
Instance::Instance(Simulation::Components::Game& game) : Simulation::Components::Map(game) {}

// Linux XP2 RVA 0x2d7b590
void Instance::RegisterComponents() {
    Simulation::Components::Map::RegisterComponents();
    using Simulation::Components::RegisterMapComponent;
    RegisterMapComponent<GameCore::Map::Feature::Manager>(*this, "Feature");
    RegisterMapComponent<GameCore::Map::River::Manager>(*this, "River");
    RegisterMapComponent<GameCore::Map::Terrain::Manager>(*this, "Terrain");
    RegisterMapComponent<GameCore::Map::Territory::Container>(*this, "Territories",
        &GameCore::Map::Instance::standalone_territories);
    RegisterMapComponent<GameCore::Map::Territory::Builder>(*this, "TerritoryBuilder",
        &GameCore::Map::Instance::standalone_builder);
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
        if (std::string_view{name} == "Culture") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->great_works) throw std::logic_error("Culture requires Great Works");
                auto culture = GameCore::Game::Culture::CreateComponent();
                culture->works = state->great_works;
                culture->slot_index = [](unsigned hash) {
                    const auto* context = GameCore::Context::Globals::GetContext();
                    return context && context->GetDefinitions()
                        ? int(GameCore::Types::GetIndex(GameCore::GreatWorkSlotTypes(hash))) : -1;
                };
                culture->object_index = [](unsigned hash) {
                    const auto* context = GameCore::Context::Globals::GetContext();
                    return context && context->GetDefinitions()
                        ? int(GameCore::Types::GetIndex(GameCore::GreatWorkObjectTypes(hash))) : -1;
                };
                return culture;
            };
            GameCore::Game::Culture::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "NameManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->transfers || !state->names)
                    throw std::logic_error("NameManager requires city placement and name definitions");
                return GameCore::Game::NameManager::CreateComponent(state->transfers->cities, *state->names);
            };
            GameCore::Game::NameManager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "BoostManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Boost::Manager::CreateComponent;
            GameCore::Boost::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "Techs") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Game::Techs::CreateComponent;
            GameCore::Game::Techs::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "DiplomaticRelations") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Game::DiplomaticRelations::CreateComponent;
            GameCore::Game::DiplomaticRelations::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GossipManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Game::Gossip::Manager::CreateComponent;
            GameCore::Game::Gossip::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "FreeCitiesManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::FreeCities::Manager::CreateComponent;
            GameCore::FreeCities::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GameStats") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Game::Stats::CreateComponent;
            GameCore::Game::Stats::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "BarbarianManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Barbarian::Manager::CreateComponent;
            GameCore::Barbarian::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "UnitManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.map_instance) throw std::logic_error("UnitManager requires the game map");
                return GameCore::Unit::Manager::CreateComponent(state->game.map_instance->GetImprovementBuilder().game);
            };
            GameCore::Unit::Manager::RegisterComponent(*this, name, std::move(create));
        }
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
        else if (std::string_view{name} == "GameNationalParks") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.map_instance) throw std::logic_error("GameNationalParks requires a builder");
                return GameCore::Game::NationalParks::CreateComponent(state->game.map_instance->GetImprovementBuilder());
            };
            GameCore::Game::NationalParks::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GameArchaeology") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                auto* culture = GameCore::Game::Culture::Edit(*this);
                if (!state || !state->game.map_instance || !culture || !culture->works)
                    throw std::logic_error("GameArchaeology requires harvest and Culture");
                return GameCore::Game::Archaeology::CreateComponent(state->game.map_instance->GetTerrainBuilder().world,
                                                                    *culture->works, -1);
            };
            GameCore::Game::Archaeology::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GreatPeople") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Game::GreatPeople::CreateComponent;
            GameCore::Game::GreatPeople::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "CityOperations") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::City::Operations::Manager::CreateComponent;
            GameCore::City::Operations::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "Notifications") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::XP2::Reporting::Notification::Manager::CreateComponent;
            GameCore::Reporting::Notification::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "CityCommands") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::City::Commands::Manager::CreateComponent;
            GameCore::City::Commands::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "FalloutManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.map) throw std::logic_error("FalloutManager requires the game map");
                return GameCore::Game::Fallout::Manager::CreateComponent(*state->game.map, state->game);
            };
            GameCore::Game::Fallout::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GameClimate") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->fuel) throw std::logic_error("GameClimate requires resource consumption");
                auto climate = GameCore::Game::Climate::Manager::CreateComponent(*state->fuel);
                if (state->game.map_instance) climate->map = &state->game.map_instance->GetImprovementBuilder().yields;
                return climate;
            };
            GameCore::Game::Climate::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "RandomEvents") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                auto* climate = GameCore::Game::Climate::Manager::Edit(*this);
                auto* units = GameCore::Unit::Manager::Edit(*this);
                if (!state || !state->game.map_instance || !climate || !units || !state->health || !state->defenses)
                    throw std::logic_error("RandomEvents requires climate, units, harvest and damage effects");
                return GameCore::Game::RandomEvents::CreateComponent(*climate, state->game.map_instance->GetImprovementBuilder(), *units,
                                                                     *state->health, *state->defenses);
            };
            GameCore::Game::RandomEvents::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "HistoryManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                auto* eras = GameCore::Game::Eras::Edit(*this);
                if (!state || !eras || !state->history_cities || !state->history_relations)
                    throw std::logic_error("HistoryManager requires eras, city and diplomatic queries");
                return GameCore::Game::History::Manager::CreateComponent(*eras, *state->history_cities,
                    *state->history_relations, state->default_variants);
            };
            GameCore::Game::History::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "SecretSocietyManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Game::SecretSocietyManager::CreateComponent;
            GameCore::Game::SecretSocietyManager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "BehaviorTreeFactory")
            behavior_tree_factory_index = RegisterComponent(name, resolve(Simulation::Components::Group::game, name));
        else if (std::string_view{name} == "GameEconomic") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.map_instance) throw std::logic_error("GameEconomic requires a builder");
                auto economy = GameCore::Game::Economic::Manager::CreateComponent();
                economy->world = &state->game.map_instance->GetImprovementBuilder();
                economy->trade = GameCore::Trade::Manager::Get(*this);
                economy->capability = [this](unsigned hash) {
                    auto* rules = state->game.capability_manager;
                    return rules && rules->HasCapability(hash);
                };
                economy->allowance = [this](int player, unsigned hash) {
                    auto* rules = state->game.capability_manager;
                    return rules ? rules->GetAllowance(player, hash) : 0;
                };
                return economy;
            };
            GameCore::Game::Economic::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "TradeManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.map) throw std::logic_error("TradeManager requires the game map");
                return GameCore::Trade::Manager::CreateComponent(*state->game.map);
            };
            GameCore::Trade::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GameReligion") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.map) throw std::logic_error("GameReligion requires the game map");
                auto& game = state->game;
                auto* effects = dynamic_cast<Simulation::Religion::Effects*>(&game.effects);
                if (!effects) throw std::logic_error("GameReligion requires religion effects");
                auto& selector = game.grants ? game.grants->faith : state->world.religion;
                return GameCore::Game::Religion::CreateComponent(*game.map, *effects, selector);
            };
            GameCore::Game::Religion::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GameQuests") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->quest_envoys) throw std::logic_error("GameQuests requires envoy effects");
                return GameCore::Quests::Manager::CreateComponent(state->gameplay, *state->quest_envoys);
            };
            GameCore::Quests::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "GameEras") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                auto* people = GameCore::Game::GreatPeople::Edit(*this);
                if (!state || !people) throw std::logic_error("GameEras requires GreatPeople");
                return GameCore::Game::Eras::CreateComponent(state->game, *people, state->game.graphs);
            };
            GameCore::Game::Eras::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "EmergencyManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->game.diplomacy_setup)
                    throw std::logic_error("EmergencyManager requires diplomacy sessions");
                return GameCore::Emergency::Manager::CreateComponent(state->game.diplomacy_setup->sessions);
            };
            GameCore::Emergency::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "WorldCongress") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = &GameCore::Congress::Manager::CreateComponent;
            GameCore::Congress::Manager::RegisterComponent(*this, name, std::move(create));
        }
        else if (std::string_view{name} == "HeroesManager") {
            auto create = resolve(Simulation::Components::Group::game, name);
            if (!create) create = [this] {
                if (!state || !state->transfers)
                    throw std::logic_error("HeroesManager requires city transfers");
                auto manager = GameCore::Game::HeroesManager::CreateComponent(state->transfers->pressure);
                manager->world = state->transfers;
                return manager;
            };
            GameCore::Game::HeroesManager::RegisterComponent(*this, name, std::move(create));
        }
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
    GameCore::Player::Bonuses::Register(manager, "Bonuses", GameCore::Player::Bonuses::Create);
    GameCore::Player::Governors::Register(manager, "Governors", GameCore::Player::Governors::Create);
    GameCore::Player::Congress::Register(manager, "Congress", GameCore::Player::Congress::Create);
    GameCore::AI::Governors::Register(manager, "AIGovernors", GameCore::AI::Governors::Create);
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
    // Eras precedes Techs in XP2. Publish the research view only once all slots exist.
    if (state) {
        auto* culture = GameCore::Game::Culture::Edit(*this);
        auto* techs = GameCore::Game::Techs::Edit(*this);
        if (culture && techs) {
            techs->culture = culture;
            state->game.graphs = &state->research.emplace(*culture, *techs, culture_index, techs_index);
        }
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

namespace GameCore::Rules::Districts {

// Linux XP2 RVA 0x2be2c20
bool Instance::IsKindOf(unsigned int type) const { return !type || type == GetID(); }

// Linux XP2 RVA 0x2be2c40
bool Instance::IsFinalKindOf(unsigned int type) const { return type == GetID(); }

// Linux XP2 RVA 0x2be2c50
Instance::Instance() = default;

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

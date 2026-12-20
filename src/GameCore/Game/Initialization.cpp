#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Simulation/Diplomacy/MessageRegistry.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "Simulation/Religion/Types.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "Simulation/TurnEffects.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameCore/District/Pillage.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "Serialization/PropertyStream.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Game/Calendar/TurnDates.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Discovery.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include <algorithm>
#include <codecvt>
#include <cctype>
#include <locale>
#include <stdexcept>
#include <sstream>
#include <utility>

namespace Simulation::Initialization {

PlayerStorageView::PlayerStorageView(Initializer* owner) {
    storage->view = owner;
}

PlayerStorageView::~PlayerStorageView() {
    // An external registry can retain the slots after this initializer and
    // its borrowed manager bindings have gone away.
    auto detach = [](GameCore::Player::Instance& player) {
        if (player.events) player.events->Uninitialize(true);
        player.game = nullptr;
    };
    for (auto& player : storage->players) detach(player);
    detach(storage->scratch);
    storage->view = nullptr;
}

namespace {

template<class Row>
Id find_index(const std::vector<Row>& rows, Hash key) {
    if (key < rows.size()) return static_cast<Id>(key);
    const auto found = std::ranges::find(rows, key, &Row::type);
    return found == rows.end() ? -1 : static_cast<Id>(found - rows.begin());
}

Id find_index(const std::map<Hash, Id>& rows, Hash key) {
    if (key < rows.size()) return static_cast<Id>(key);
    const auto found = rows.find(key);
    return found == rows.end() ? -1 : found->second;
}

bool missing(Hash key) {
    return key == 0 || key == none;
}

const char* type_name(const std::optional<std::string>& name, bool unresolved) noexcept {
    if (!name) return unresolved ? "UNDEFINED" : nullptr;
    return unresolved && name->empty() ? "RANDOM" : name->c_str();
}

} // namespace

}

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ead70
Instance::Instance() = default;

Instance::Instance(Simulation::Initialization::Id status, Simulation::Initialization::Hash civilization, Simulation::Initialization::Hash leader, Simulation::Initialization::Hash level, Simulation::Initialization::Id team, Simulation::Initialization::Hash handicap,
           Simulation::Initialization::Hash era, bool alive, Simulation::PlotCoord position) : Instance() {
    this->status = status;
    this->civilization = civilization;
    this->leader = leader;
    this->level = level;
    this->team = team;
    this->handicap = handicap;
    this->era = era;
    this->alive = alive;
    this->position = position;
}

// Replacing a slot's decoded values keeps the destination's player key.
Instance& Instance::operator=(const Instance& other) {
    EditValues() = other.GetValues();
    return *this;
}

// The parent owns one typed store per player key. Return its live slot so
// repeated initialization reuses any values already entered for that key.
// Linux XP2 RVA 0x28ead90
Instance& Instance::Initialize(GameCore::Configuration::Game::Instance& parent, Simulation::Initialization::Id id) {
    auto& players = parent.EditRootValues().players;
    const Simulation::Initialization::Hash key = static_cast<Simulation::Initialization::Hash>(id);
    Instance& slot = key < players.size() ? players[key] : parent.fallback;
    slot.id_ = id;
    return slot;
}

// Linux XP2 RVA 0x263d860
Simulation::Initialization::Id Instance::GetID() const noexcept { return id_; }

// Linux XP2 RVA 0x29fbd40
const Simulation::Initialization::SlotValues& Instance::GetValues() const noexcept { return *this; }

// Linux XP2 RVA 0x29fbd30
Simulation::Initialization::SlotValues& Instance::EditValues() noexcept { return *this; }

// Linux XP2 RVA 0x28eb040
Simulation::Initialization::Hash Instance::GetCivilizationTypeID() const noexcept { return civilization; }

// Linux XP2 RVA 0x28eb070
const char* Instance::GetCivilizationTypeName(bool unresolved) const noexcept {
    return Simulation::Initialization::type_name(civilization_name, unresolved);
}

// Linux XP2 RVA 0x28eb1d0
std::string_view Instance::GetCivilizationDescription() const noexcept { return description; }

// Linux XP2 RVA 0x28eb220
std::string_view Instance::GetCivilizationShortDescription() const noexcept { return short_description; }

// Linux XP2 RVA 0x28eb2c0
Simulation::Initialization::Hash Instance::GetCivilizationLevelTypeID() const noexcept { return level; }

// Linux XP2 RVA 0x28eb710
Simulation::Initialization::Hash Instance::GetLeaderTypeID() const noexcept { return leader; }

// Linux XP2 RVA 0x28eb740
const char* Instance::GetLeaderTypeName(bool unresolved) const noexcept {
    return Simulation::Initialization::type_name(leader_name, unresolved);
}

// Linux XP2 RVA 0x28ebc70
std::string_view Instance::GetLeaderName() const noexcept {
    if (display_name.empty()) return GetCivilizationShortDescription();
    return display_name;
}

// Linux XP2 RVA 0x28ebcb0
Simulation::Initialization::Hash Instance::GetLeaderRandomPoolID() const noexcept { return leader_pool; }

// Linux XP2 RVA 0x28ebd50
std::string_view Instance::GetNickName() const noexcept { return nickname; }

// Linux XP2 RVA 0x28ebe00
std::string_view Instance::GetSlotName() const noexcept {
    switch (GetSlotStatus()) {
    case 0: return IsHumanRequired() ? "LOC_SLOTTYPE_HUMANREQ" : "LOC_SLOTTYPE_OPEN";
    case 1: case 5: return "LOC_SLOTTYPE_AI";
    case 2: return "LOC_SLOTTYPE_CLOSED";
    case 3: case 4: return GetNickName();
    case 6: return "Bad slot type!";
    default: return "Unknown Slot Type!";
    }
}

// Linux XP2 RVA 0x28ebec0
std::string_view Instance::GetPlayerName(const GameCore::Configuration::Game::Instance& config) const noexcept {
    switch (GetSlotStatus()) {
    case 1: case 5: return GetLeaderName();
    case 3: return config.IsAnyMultiplayer() ? GetNickName() : GetLeaderName();
    default: return GetSlotName();
    }
}

// Linux XP2 RVA 0x28ebf10
Simulation::Initialization::Hash Instance::GetAgendaTypeID() const noexcept { return agenda; }

// Linux XP2 RVA 0x28ebff0
Simulation::Initialization::Hash Instance::GetHandicapTypeID() const noexcept { return handicap; }

// Linux XP2 RVA 0x28ec050
Simulation::Initialization::Hash Instance::GetStartingEraTypeID() const {
    if (!starting_era_name) return era;
    if (starting_era_name->empty()) return Simulation::Initialization::none;
    const Simulation::Initialization::Hash type = GameCore::Utilities::MakeHash(starting_era_name->c_str());
    if (type == 0x23e4013a) return Simulation::Initialization::none;
    return type == 0x45e1d15f ? 0 : type;
}

// Linux XP2 RVA 0x28ebe70
Simulation::Initialization::Id Instance::GetSlotStatus() const noexcept { return status; }

// Linux XP2 RVA 0x28ebea0
bool Instance::IsHumanRequired() const noexcept { return human_required; }

// Linux XP2 RVA 0x28ec130
Simulation::PlotCoord Instance::GetStartingPosition() const noexcept { return position; }

// Linux XP2 RVA 0x28eb9d0
void Instance::SetColor(Simulation::Initialization::Hash value) noexcept { color = value; }

// Linux XP2 RVA 0x28ec2d0
void Instance::SetHidden(bool value) noexcept { hidden = value; }

// Linux XP2 RVA 0x28ec2f0
void Instance::SetAlive(bool value) noexcept { alive = value; }

// Linux XP2 RVA 0x28ec110
void Instance::SetHumanRequired(bool value) noexcept { human_required = value; }

// Linux XP2 RVA 0x28ec170
void Instance::SetStartingPosition(Simulation::PlotCoord value) noexcept { position = value; }

// Linux XP2 RVA 0x28eb200
void Instance::SetCivilizationDescription(const char* text) { description = text ? text : ""; }

// Linux XP2 RVA 0x28eb250
void Instance::SetCivilizationShortDescription(const char* text) { short_description = text ? text : ""; }

// Linux XP2 RVA 0x28eb2a0
void Instance::SetCivilizationAdjective(const char* text) { civilization_adjective = text ? text : ""; }

// Linux XP2 RVA 0x28eb310
void Instance::SetCivilizationLevelTypeName(const char* name) {
    level_name = name ? name : "";
    level = level_name.empty() ? Simulation::Initialization::none : GameCore::Utilities::MakeHash(level_name.c_str());
}

// Linux XP2 RVA 0x28eb9f0
void Instance::SetAgendaTypeName(const char* name) {
    if (!name || !*name) {
        agenda_name = "";
        agenda = Simulation::Initialization::none;
    } else if (std::ranges::equal(std::string_view(name), std::string_view("UNDEFINED"),
                                  [](char a, char b) {
                                      return (a >= 'a' && a <= 'z' ? a - 'a' + 'A' : a) == b;
                                  })) {
        agenda_name.reset();
        agenda = 0;
    } else {
        agenda_name = name;
        agenda = GameCore::Utilities::MakeHash(agenda_name->c_str());
    }
}

// Linux XP2 RVA 0x28ebc50
void Instance::SetLeaderName(const char* text) { display_name = text ? text : ""; }

// Linux XP2 RVA 0x28ebae0
bool Instance::SetLeaderDefaults(const GameCore::Configuration::Game::Instance& config) {
    const Simulation::Initialization::Hash type = GetLeaderTypeID();
    if (Simulation::Initialization::missing(type)) {
        SetLeaderName(nullptr);
        SetAgendaTypeName(nullptr);
        return true;
    }
    const auto row = config.leader_display_names.find(type);
    if (row != config.leader_display_names.end() && IsNullOrEmpty(display_name.c_str()))
        SetLeaderName(row->second.c_str());

    const char* name = GetLeaderTypeName(false);
    const auto& rows = config.historical_agendas;
    const auto match = name ? rows.find(name) : rows.end();
    SetAgendaTypeName(match == rows.end() ? nullptr : match->second.c_str());
    return true;
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4460
Instance::Instance() { Initialize(); }

// Linux XP2 RVA 0x28e46d0
Instance::~Instance() = default;

} // namespace GameCore::Configuration::Game

namespace Simulation::Initialization {

namespace {
using Properties = PlotYield::PropertyMap;

Properties copy_properties(const Properties& source, unsigned depth = 0) {
    if (depth > 64) throw std::invalid_argument("configuration nesting");
    auto copy = source;
    for (auto& [key, value] : copy)
        if (value.entries) value.entries = std::make_shared<Properties>(copy_properties(*value.entries, depth + 1));
    return copy;
}

const PlotYield::Property* lookup(const Properties& values, const char* name) {
    return values.FindVariant(GameCore::Utilities::MakeHash(name));
}

bool flag(const PlotYield::Property& v) {
    return bool(v);
}

void decode_slot(GameCore::Configuration::Player::Instance& slot, Properties values) {
    slot.EditValues() = SlotValues{};
    slot.variants = std::move(values);
    if (slot.variants.empty()) return;
    const auto field = [&](const char* key) { return lookup(slot.variants, key); };
    const auto text = [&](const char* key, auto& target) {
        if (const auto* value = field(key))
            if (const auto* name = value->AsString()) target = name;
    };
    if (auto* v = field("SLOT_STATUS")) slot.status = v->AsInt();
    if (auto* v = field("TEAM")) slot.team = v->AsInt();
    if (auto* v = field("HANDICAP_TYPE_ID")) slot.handicap = v->AsUnsigned();
    if (auto* v = field("CIVILIZATION_TYPE_ID")) slot.civilization = v->AsUnsigned();
    if (auto* v = field("CIVILIZATION_LEVEL_TYPE_ID")) slot.level = v->AsUnsigned();
    if (auto* v = field("LEADER_TYPE_ID")) slot.leader = v->AsUnsigned();
    if (auto* v = field("LEADER_RANDOM_POOL_ID")) slot.leader_pool = v->AsUnsigned();
    if (auto* v = field("AGENDA_TYPE_ID")) slot.agenda = v->AsUnsigned();
    if (auto* v = field("PLAYER_COLOR_TYPE")) slot.color = v->AsUnsigned();
    if (auto* v = field("IS_ALIVE")) slot.alive = flag(*v);
    if (auto* v = field("IS_HIDDEN")) slot.hidden = flag(*v);
    if (auto* v = field("HUMAN_REQUIRED")) slot.human_required = flag(*v);
    if (auto* v = field("STARTING_POSITION"); v && (v->flags & 0x20000000) && v->bytes.size() >= 8) {
        std::istringstream data(v->bytes);
        MessageStream::Read(data, slot.position.x);
        MessageStream::Read(data, slot.position.y);
    }
    text("CIVILIZATION_TYPE_NAME", slot.civilization_name);
    text("CIVILIZATION_LEVEL_TYPE_NAME", slot.level_name);
    text("CIVILIZATION_DESCRIPTION", slot.description);
    text("CIVILIZATION_SHORT_DESCRIPTION", slot.short_description);
    text("CIVILIZATION_ADJECTIVE", slot.civilization_adjective);
    text("LEADER_TYPE_NAME", slot.leader_name);
    text("LEADER_NAME", slot.display_name);
    text("LEADER_VALUES", slot.leader_values);
    text("NICK_NAME", slot.nickname);
    text("AGENDA_TYPE_NAME", slot.agenda_name);
    text("STARTING_ERA_TYPE_NAME", slot.starting_era_name);
}

// GAME_ROOT and PLAYER_n become the simulator's decoded views. The map
// configuration binds its own child during Initialize. The fallback has a
// separate parent and the definition tables are external to the root.
void load_root(GameCore::Configuration::Game::Instance& config, Properties root) {
    GameValues game{};
    // These getters convert an absent property directly to zero. A fresh
    // simulator configuration instead supplies a playable setup by default.
    game.calendar = game.speed = game.game_mode = game.start_era = 0;
    game.turn_limit = game.handicap = game.network_phase_type = 0;
    if (const auto* child = lookup(root, "GAME_ROOT")) {
        const auto* values = child->AsMap();
        if (!values) throw std::invalid_argument("GAME_ROOT must hold a property map");
        const auto field = [&](const char* key) { return lookup(*values, key); };
        if (auto* v = field("GAME_SYNC_RANDOM_SEED")) game.sync_seed = v->AsUnsigned();
        if (auto* v = field("GAME_START_TURN")) game.resolved_start_turn = v->AsInt();
        if (auto* v = field("GAME_START_YEAR")) game.start_year = v->AsInt();
        if (auto* v = field("GAME_TURN_LIMIT")) game.turn_limit = v->AsUnsigned();
        if (auto* v = field("GAME_MAX_TURNS")) game.max_turns = v->AsInt();
        if (auto* v = field("GAME_SPEED_TYPE")) game.speed = v->AsUnsigned();
        if (auto* v = field("CALENDAR_TYPE")) game.calendar = v->AsUnsigned();
        if (auto* v = field("GAME_START_ERA")) game.start_era = v->AsUnsigned();
        if (auto* v = field("GAME_QUICK_MOVEMENT")) game.quick_movement = flag(*v);
        if (auto* v = field("GAME_NO_BARBARIANS")) game.no_barbarians = flag(*v);
        if (auto* v = field("GAME_NO_FREE_CITIES")) game.no_free_cities = flag(*v);
        if (auto* v = field("GAME_MODE")) game.game_mode = v->AsUnsigned();
        if (auto* v = field("GAME_HANDICAP")) game.handicap = v->AsUnsigned();
        if (auto* v = field("GAME_REALISM")) game.realism = v->AsInt();
        if (auto* v = field("WORLD_BUILDER")) game.world_builder = flag(*v);
        if (auto* v = field("TURN_PHASE_TYPE")) game.network_phase_type = v->AsUnsigned();
        if (auto* v = field("LAST_TURN_PHASE_TYPE")) game.last_turn_phase_type = v->AsUnsigned();
        if (auto* v = field("NO_DUPLICATE_LEADERS")) game.no_duplicate_leaders = flag(*v);
        if (auto* v = field("CITY_STATE_COUNT")) game.city_state_count = v->AsInt();
    }
    if (auto* map = lookup(root, "MAP_ROOT"); map && !map->AsMap())
        throw std::invalid_argument("MAP_ROOT must hold a property map");
    for (auto& slot : config.slots) {
        const auto name = "PLAYER_" + std::to_string(slot.GetID());
        const auto key = GameCore::Utilities::MakeHash(name.c_str());
        if (auto* value = root.FindVariant(key)) {
            auto child = std::move(*value);
            root.erase(key);
            if (!child.AsMap()) throw std::invalid_argument("invalid player configuration");
            decode_slot(slot, std::move(*child.entries));
        } else {
            decode_slot(slot, {});
        }
    }
    config.EditGameValues() = game;
    config.EditRootValues().values = std::move(root);
}
} // namespace

}

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e5350
Instance& Instance::operator=(const Simulation::PlotYield::PropertyMap& values) {
    AllocateMap();
    Simulation::Initialization::load_root(*this, Simulation::Initialization::copy_properties(values));
    Initialize();
    return *this;
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ec380
std::istream& operator>>(std::istream& in, Instance& slot) {
    Simulation::Initialization::Properties values;
    Simulation::MessageStream::ReadProperties(in, values);
    Simulation::Initialization::decode_slot(slot, std::move(values));
    return in;
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e5a10
std::istream& operator>>(std::istream& in, Instance& config) {
    Simulation::Initialization::Id version;
    Simulation::MessageStream::Read(in, version);
    config.AllocateMap();
    Simulation::Initialization::Properties values;
    Simulation::MessageStream::ReadProperties(in, values);
    Simulation::Initialization::load_root(config, std::move(values));
    config.Initialize();
    Simulation::Initialization::Hash count;
    Simulation::MessageStream::Read(in, count);
    for (auto& slot : config.EditPlayers()) {
        if (!count) break;
        in >> slot;
        --count;
    }
    config.UpdatePlayerLists();
    config.UpdateMissingTeams();
    return in;
}

// Bind the views to this copy without refreshing the cached participants.
void Instance::bind_participants() {
    participant_slots_.clear();
    for (Simulation::Initialization::Id id : participants) participant_slots_.push_back(&slots.at(id));
}

Instance::Instance(const Instance& other) : Simulation::Initialization::ConfigurationState(other) {
    AllocateMap();
    root_->values = Simulation::Initialization::copy_properties(other.root_->values);
    root_->map.Initialize(root_->values);
    InitializeGameVariants();
    bind_participants();
}

Instance& Instance::operator=(const Instance& other) {
    if (this == &other) return *this;
    Simulation::Initialization::ConfigurationState::operator=(other);
    root_->values = Simulation::Initialization::copy_properties(other.root_->values);
    root_->map.Initialize(root_->values);
    bind_participants();
    return *this;
}

// Linux XP2 RVA 0x28e5390
void Instance::AllocateMap() {
    if (!root_) root_.emplace(slots);
}

// Linux XP2 RVA 0x28e54d0
void Instance::InitializeGameVariants() {
    auto& root = EditRootValues();
    if (!root.game) root.game = this;
}

// Linux XP2 RVA 0x28e4540
void Instance::Initialize() {
    AllocateMap();
    for (Simulation::Initialization::Id id = 0; id < static_cast<Simulation::Initialization::Id>(slots.size()); ++id) GameCore::Configuration::Player::Instance::Initialize(*this, id);
    GameCore::Configuration::Player::Instance::Initialize(*this, -1);
    root_->map.Initialize(root_->values);
    UpdatePlayerLists();
    InitializeGameVariants();
}

// Linux XP2 RVA 0x263d8a0
Simulation::Initialization::ConfigurationRoot& Instance::EditRootValues() noexcept { return *root_; }

// Linux XP2 RVA 0x29fbd50
Simulation::Initialization::GameValues& Instance::EditGameValues() noexcept { return *root_->game; }

// Linux XP2 RVA 0x2792270
const std::vector<const GameCore::Configuration::Player::Instance*>& Instance::GetParticipants() const noexcept {
    return participant_slots_;
}

// Linux XP2 RVA 0x28e8990
const Simulation::Initialization::GameValues& Instance::GetGameValues() const noexcept { return *root_->game; }

// Linux XP2 RVA 0x263da90
const Simulation::Initialization::PlayerSlots& Instance::GetPlayers() const noexcept { return slots; }

// Linux XP2 RVA 0x263d830
Simulation::Initialization::PlayerSlots& Instance::EditPlayers() noexcept { return slots; }

// Linux XP2 RVA 0x28e8a80
const GameCore::Configuration::Map::Instance& Instance::GetMapConfiguration() const noexcept { return root_->map; }

// Linux XP2 RVA 0x28eabf0
GameCore::Configuration::Map::Instance& Instance::EditMapConfiguration() noexcept { return root_->map; }

// Linux XP2 RVA 0x2003e70
const std::vector<Simulation::Initialization::Id>& Instance::GetParticipantsIDs() const noexcept { return participants; }

// Linux XP2 RVA 0x28e47b0
Simulation::Initialization::Id Instance::GetStoredStartTurn() const noexcept {
    return GetGameValues().resolved_start_turn.value_or(0);
}

// Linux XP2 RVA 0x28e47d0
Simulation::Initialization::Id Instance::GetStoredStartYear() const noexcept { return GetGameValues().start_year.value_or(0); }

// Linux XP2 RVA 0x28e47f0
bool Instance::HasStartYear() const noexcept { return GetGameValues().start_year.has_value(); }

// Linux XP2 RVA 0x28e4810
Simulation::Initialization::Hash Instance::GetTurnLimitType() const noexcept { return GetGameValues().turn_limit; }

// Linux XP2 RVA 0x28e4830
Simulation::Initialization::Id Instance::GetMaxTurns() const noexcept { return GetGameValues().max_turns; }

// Linux XP2 RVA 0x28e49a0
Simulation::Initialization::Hash Instance::GetStartEra() const noexcept { return GetGameValues().start_era; }

// Linux XP2 RVA 0x28e4a20
Simulation::Initialization::Hash Instance::GetSyncRandomSeed() const noexcept { return GetGameValues().sync_seed; }

// Linux XP2 RVA 0x28e4e30
Simulation::Initialization::Id Instance::GetRealism() const noexcept { return GetGameValues().realism.value_or(2); }

// Linux XP2 RVA 0x28e4cb0
Simulation::Initialization::Hash Instance::GetHandicapType() const noexcept { return GetGameValues().handicap; }

// Linux XP2 RVA 0x28e4960
Simulation::Initialization::Hash Instance::GetGameSpeedType() const noexcept { return GetGameValues().speed; }

// Linux XP2 RVA 0x28e4980
Simulation::Initialization::Hash Instance::GetCalendarType() const noexcept { return GetGameValues().calendar; }

// Linux XP2 RVA 0x28e4cd0
bool Instance::IsQuickMovement() const noexcept { return GetGameValues().quick_movement; }

// Linux XP2 RVA 0x28e4d50
bool Instance::IsSynchronousMultiplayer() const noexcept {
    return IsHotseat() || IsPlayByCloud();
}

} // namespace GameCore::Configuration::Game

namespace Simulation::Initialization {

// Linux XP2 RVA 0x28e5640
GameCore::Configuration::Game::Instance& EditInstance(Initializer& game) noexcept { return game.config; }

// Linux XP2 RVA 0x28e5630
const GameCore::Configuration::Game::Instance& GetInstance(const Initializer& game) noexcept { return game.config; }

}

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28ec1a0
bool Instance::IsParticipant() const noexcept {
    return status == 1 || status == 3;
}

// Linux XP2 RVA 0x28ec1c0
bool Instance::IsPossibleParticipant() const noexcept {
    return status == 0 || status == 1 || status == 3 || status == 5;
}

// Linux XP2 RVA 0x28ec1e0
bool Instance::IsAvailable() const noexcept {
    return status == 0 || status == 5;
}

// Linux XP2 RVA 0x28ec220
bool Instance::IsObserver() const noexcept {
    return status == 4;
}

// Linux XP2 RVA 0x28ec200
bool Instance::IsInUse() const noexcept {
    return IsPossibleParticipant() || IsObserver();
}

// Linux XP2 RVA 0x28ec350
bool Instance::IsMinor() const noexcept {
    return level == Simulation::Religion::minor_level;
}

// Linux XP2 RVA 0x28ec230
bool Instance::IsHuman() const noexcept {
    return status == 3;
}

// Linux XP2 RVA 0x28eb9c0
bool Instance::IsMajor() const noexcept {
    return level == Simulation::Initialization::major;
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Configuration::Game {

// XP2 indexes the inline vector directly. The address for index 64
// coincides with the separately initialized configuration fallback.
// Linux XP2 RVA 0x29fbd20
GameCore::Configuration::Player::Instance& Instance::EditPlayerConfiguration(Simulation::Initialization::Hash index) {
    if (index == slots.size()) return fallback;
    return slots.at(index);
}

// Linux XP2 RVA 0x28e4e80
bool Instance::IsWorldBuilderEditor() const noexcept {
    return world_builder;
}

// Linux XP2 RVA 0x28e5420
void Instance::UpdatePlayerLists() {
    participants.clear();
    participant_slots_.clear();
    for (const auto& slot : slots) {
        if (!slot.IsParticipant()) continue;
        participants.push_back(slot.GetID());
        participant_slots_.push_back(&slot);
    }
}

// Linux XP2 RVA 0x28e4fa0
Simulation::Initialization::Id Instance::GetFirstAvailablePlayer() const noexcept {
    for (Simulation::Initialization::Id id = 0; id < static_cast<Simulation::Initialization::Id>(slots.size()); ++id) {
        if (slots[id].IsAvailable()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x28e5010
Simulation::Initialization::Id Instance::GetFirstNotInUsePlayer() const noexcept {
    for (Simulation::Initialization::Id id = 0; id < static_cast<Simulation::Initialization::Id>(slots.size()); ++id) {
        if (!slots[id].IsInUse()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x29f8530
Simulation::Initialization::Id Instance::FindMatchingPlayer(const GameCore::Configuration::Player::Instance& source) const {
    for (Simulation::Initialization::Id id : participants) {
        const GameCore::Configuration::Player::Instance& slot = slots.at(id);
        if (slot.level == source.level && slot.civilization == source.civilization &&
            slot.leader == source.leader) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x28e48b0
bool Instance::IsNetworkMultiplayer() const noexcept {
    return game_mode == 0xe75806e8 || game_mode == 0x0138409a ||
           game_mode == 0x07cd5e0a || game_mode == 0x453f23e2;
}

// Linux XP2 RVA 0x28e4870
Simulation::Initialization::Hash Instance::GetTurnPhaseType() const noexcept {
    return IsNetworkMultiplayer() ? network_phase_type : GameCore::Definition::TurnPhase::local;
}

// Linux XP2 RVA 0x28e4cf0
bool Instance::IsAnyMultiplayer() const noexcept {
    return game_mode != 0xe9685ee7;
}

// Linux XP2 RVA 0x28e4d70
bool Instance::IsHotseat() const noexcept {
    return game_mode == 0x0c67cee3;
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Definition {

// Linux XP2 RVA 0x2306b20
Simulation::Initialization::Hash StartEra::GetTypeHash() const { return type; }

// Linux XP2 RVA 0x2965070
const char* StartEra::GetEraType() const { return era_type.c_str(); }

// Linux XP2 RVA 0x28e5c80
Simulation::Initialization::Hash StartEra::GetEraTypeHash() const { return type; }

// Linux XP2 RVA 0x2b2c2d0
Simulation::Initialization::Id StartEra::GetFaith() const { return faith; }

// Linux XP2 RVA 0x2b2c2c0
Simulation::Initialization::Id StartEra::GetGold() const { return gold; }

// Linux XP2 RVA 0x2b2c610
Simulation::Initialization::Id StartEra::GetGrowthRate() const { return growth_rate; }

// Linux XP2 RVA 0x2b2c600
bool StartEra::IsIgnoreGoodyHutTurn() const { return ignore_goody_hut_turn; }

// Linux XP2 RVA 0x29d4480
bool StartEra::IsObsoleteReligion() const { return obsolete_religion; }

// Linux XP2 RVA 0x2b2c620
Simulation::Initialization::Id StartEra::GetProductionRate() const { return production_rate; }

// Linux XP2 RVA 0x2b2c5d0
Simulation::Initialization::Id StartEra::GetStartingAmenitiesCapital() const { return starting_amenities_capital; }

// Linux XP2 RVA 0x2b2c5e0
Simulation::Initialization::Id StartEra::GetStartingAmenitiesOtherCities() const { return starting_amenities_other_cities; }

// Linux XP2 RVA 0x2b2c5b0
Simulation::Initialization::Id StartEra::GetStartingHousingCapital() const { return starting_housing_capital; }

// Linux XP2 RVA 0x2b2c5c0
Simulation::Initialization::Id StartEra::GetStartingHousingOtherCities() const { return starting_housing_other_cities; }

// Linux XP2 RVA 0x2b2c390
Simulation::Initialization::Id StartEra::GetStartingMeleeStrengthMajor() const { return starting_melee_strength_major; }

// Linux XP2 RVA 0x2b2c450
Simulation::Initialization::Id StartEra::GetStartingMeleeStrengthMinor() const { return starting_melee_strength_minor; }

// Linux XP2 RVA 0x2b2c590
Simulation::Initialization::Id StartEra::GetStartingPopulationCapital() const { return starting_population_capital; }

// Linux XP2 RVA 0x2b2c5a0
Simulation::Initialization::Id StartEra::GetStartingPopulationOtherCities() const { return starting_population_other_cities; }

// Linux XP2 RVA 0x2b2c3a0
Simulation::Initialization::Id StartEra::GetStartingRangedStrengthMajor() const { return starting_ranged_strength_major; }

// Linux XP2 RVA 0x2b2c460
Simulation::Initialization::Id StartEra::GetStartingRangedStrengthMinor() const { return starting_ranged_strength_minor; }

// Linux XP2 RVA 0x2b2c5f0
Simulation::Initialization::Id StartEra::GetTiles() const { return tiles; }

// Linux XP2 RVA 0x2965080
Simulation::Initialization::Id StartEra::GetYear() const { return year; }

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31550
bool Instance::IsAI(const GameCore::Configuration::Game::Instance& config) const {
    return !config.GetPlayerConfiguration(id).IsHuman();
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x2b2c630
Simulation::Initialization::Id StartEra::GetDistrictProductionRate() const { return district_production_rate; }

} // namespace GameCore::Definition

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2b2bf10
Id Initializer::GetDistrictProductionRate(const GameCore::Configuration::Game::Instance& config) {
    const Hash key = config.start_era;
    if (key >= config.eras.size() && !IsHash(key)) return 1;
    const Id index = find_index(config.eras, key);
    const Id row = find_index(config.start_eras, static_cast<Hash>(index));
    return row == -1 ? 1 : config.start_eras[row].GetDistrictProductionRate();
}

}

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e49c0
void Instance::SetStartEra(Simulation::Initialization::Hash type) {
    const Simulation::Initialization::Id index = Simulation::Initialization::find_index(start_eras, type);
    if (index != -1) start_era = start_eras[index].GetTypeHash();
}

// Linux XP2 RVA 0x29f56d0
void Instance::ValidateConfiguration() {
    if (start_era != Simulation::Initialization::none && Simulation::Initialization::find_index(start_eras, start_era) == -1) {
        SetStartEra(start_eras.empty() ? Simulation::Initialization::none : start_eras.front().type);
    }
}

// Linux XP2 RVA 0x29f55d0
Simulation::Initialization::Id Instance::GetStartYear() const {
    if (HasStartYear()) return GetStoredStartYear();
    if (start_era != Simulation::Initialization::none) {
        for (const auto& row : start_eras) {
            if (row.GetEraTypeHash() == start_era) return row.GetYear();
        }
    }
    return -4000;
}

// Linux XP2 RVA 0x29f5680
Simulation::Initialization::Id Instance::GetStartTurn() const {
    const Simulation::Initialization::Id year = GetStartYear();
    if (turn_from_date) return turn_from_date(GetCalendarType(), year, 0, GetGameSpeedType(), GetStartEra());
    return Simulation::GetTurnFromDate(*this, year, 0);
}

// Linux XP2 RVA 0x2661420
Simulation::Initialization::Id Instance::CalculateMaxTurn() const noexcept {
    if (turn_limit == Simulation::Initialization::none || turn_limit == 0x809925de) return 0;
    if (turn_limit == 0x026a0850) return max_turns > 0 ? max_turns : 500;
    std::uint32_t total = 0;
    if (!speed_turns.empty()) {
        for (const auto& turns : speed_turns) total += turns.value_or(0);
    } else if (const Simulation::Initialization::Id index = Simulation::Initialization::find_index(game_speeds, speed); index != -1) {
        for (const auto& row : game_speeds[index].increments) total += row.turns;
    }
    return static_cast<Simulation::Initialization::Id>(total) > 0 ? static_cast<Simulation::Initialization::Id>(total) : 500;
}

} // namespace GameCore::Configuration::Game

namespace Simulation::Initialization {

// Linux XP2 RVA 0x290caf0
void Initializer::InitializeSyncRandomSeed(GameCore::Random* stream, Id seed) noexcept {
    if (stream) stream->Initialize(static_cast<Hash>(seed));
}

// Linux XP2 RVA 0x2cb53a0
Hash Initializer::GetRandomSeed() const noexcept {
    return gameplay.GetSeed();
}

// Linux XP2 RVA 0x2cb5400
void Initializer::SetRandomSeed(Hash seed) noexcept {
    EditGameplay(*this).Reseed(seed);
}

// Linux XP2 RVA 0x1fe5240
std::uint16_t Initializer::GetRandNum(std::uint16_t bound) noexcept {
    return EditGameplay(*this).Get(bound);
}

// Linux XP2 RVA 0x29fb730
void Initializer::SetCurrentGameTurn(Id turn) noexcept {
    processor.turn = turn;
}

// Linux XP2 RVA 0x1fe4810
Id Initializer::GetCurrentGameTurn() const noexcept {
    return processor.turn;
}

// Linux XP2 RVA 0x2661d50
Id Initializer::GetGameStartTurn() const {
    return config.GetStartTurn();
}

// Linux XP2 RVA 0x2661d60
Id Initializer::GetGameEndTurn() const {
    const Id start = GetGameStartTurn();
    if (config.turn_limit == none || config.turn_limit == 0x809925de) return 0;
    const Id offset = config.turn_limit == 0xdef9f0af ? 1 : start;
    return static_cast<Id>(static_cast<std::uint32_t>(max_turns) + offset);
}

Id& Initializer::BindAutoplayResumeAs() noexcept { return processor.autoplay.resume_as; }

Id& Initializer::BindLocalObserver() noexcept { return processor.local_observer; }

// Linux XP2 RVA 0x2b5a7b0
void Initializer::InitializePlayerProcessor() {
    processor.human_first_activated = false;
    processor.active_count = 0;
    processor.processing_automation = -1;
    for (auto& player : processor.players) {
        player.needs_activation_event = true;
        player.first_activation = true;
        player.needs_activation = true;
        player.automation_processed = false;
        player.turn_complete = false;
        player.game_turn_complete = false;
        player.phase_updates = player.turn_updates = player.ai_updates = 0;
    }
}

// Linux XP2 RVA 0x2a54810
void Initializer::InitializePhaseProcessor() {
    processor.phase = -1;
    processor.phase_time_limit = 0;
    std::fill(processor.segments.disabled.begin(), processor.segments.disabled.end(), false);
    processor.last_valid_phase = -1;
    if (config.phase_definitions)
        processor.InitializeTurnPhaseData(*config.phase_definitions, config.GetTurnPhaseType());
    effects.Run(Step::turn_phase_data);
}

// Linux XP2 RVA 0x2824790
void Initializer::InitializeAutoplay() {
    processor.autoplay.turns = -1;
    autoplay_resume_as = -1;
    processor.autoplay.active = false;
    processor.autoplay.pending_change = false;
    processor.autoplay.pending_state = false;
    processor.autoplay.end_turn_signaled = false;
}

// Linux XP2 RVA 0x2a0b240
void Initializer::InitializeProcessor() {
    InitializePlayerProcessor();
    InitializePhaseProcessor();
    for (Id id = 0; id < 64; ++id) {
        processor.last_initial_ai[id] = -1;
        processor.turn_order[id] = id;
        processor.slot_status[id] = config.slots[id].status;
    }
    processor.advance_turn = false;
    processor.turn_complete = false;
    processor.last_ai_turn = -1;
    processor.new_game = true;
    InitializeAutoplay();
}

void Initializer::InitializeBaseComponents() {
    if (components) {
        components->InitializeComponents();
        return;
    }
    for (Hash i = 0; i < effects.ComponentCount(); ++i)
        effects.Run(Step::initialize_component, static_cast<Id>(i));
}

// Linux XP2 RVA 0x2d77d80
void Initializer::InitializeComponents() {
    InitializeBaseComponents();
    if (components) {
        if (!commands) commands = dynamic_cast<GameCore::XP2::Unit::Commands::Manager*>(
            GameCore::Unit::Commands::Manager::Edit(*components));
        if (!operations) operations = UnitOperations::Registry::Edit(*components);
    }
    effects.Run(Step::register_xp2_commands);
    auto* city_registry = city_commands;
    if (!city_registry && components) city_registry = GameCore::City::Commands::Manager::Edit(*components);
    if (city_registry) city_registry->RegisterXP2();
    auto* city_ops = city_operations;
    if (!city_ops && components) city_ops = GameCore::City::Operations::Manager::Edit(*components);
    if (city_ops) {
        CityBuildOperation::RegisterBase(*city_ops);
        CityBuildOperation::RegisterXP2(*city_ops);
    }
    if (operations) {
        auto* upgrades = components ? GameCore::Unit::Upgrade::Manager::Edit(*components) : nullptr;
        if (operation_worlds) operations->RegisterXP2(*operation_worlds, upgrades);
        else operations->RegisterXP2({}, upgrades);
    }
    if (commands) commands->RegisterXP2Upgrade();
}

// Linux XP2 RVA 0x2661530
bool Initializer::IsInitialized() const noexcept { return initialized; }

namespace {
GameCore::AI::GlobalAi* boundGlobalAi(Initializer& game) {
    auto* active = GameCore::Context::Globals::GetGame();
    auto* context = GameCore::Context::Globals::GetContext();
    if (!active || !active->HasGlobalAi() || !context || &context->GetStream().game != &game) return nullptr;
    return &active->EditGlobalAi();
}
} // namespace

// Linux XP2 RVA 0x2661150
bool Initializer::InitializeGame() {
    if (IsInitialized()) return true;
    initializing = true;
    game_state_locks = 0;
    EditGameplay(*this).Lock();
    auto* state = OwnedState(*this);
    // Standalone initializers have no preceding game constructor.
    if (!state) processor.auto_player_game = true;
    // A host exception can leave the subscription from an interrupted pass.
    if (state) {
        state->map_initialized.Unsubscribe();
        state->DestroyEffects();
    }
    if (state || !signals) signals = make_signals();
    effects.Run(Step::create_signals);
    if (state) state->CreateEffects();
    else effects.Run(Step::create_game_effects);
    effects.Run(Step::global_parameters);
    if (capability_manager) capability_manager->Initialize(config);
    else effects.Run(Step::capabilities);
    if (components) {
        components->rules->Initialize();
        auto* rules = GameCore::Rules::Diplomacy::Instance::Get(*components->rules);
        auto* relations = GameCore::Game::DiplomaticRelations::Edit(*components);
        if (relations && rules) relations->rules = rules;
        if (auto* world = diplomacy_setup && game_attached ? diplomacy_setup->turns.world : nullptr) {
            if (rules) world->congress.diplomacy_rules = rules;
            if (relations) world->relations = relations;
        }
    } else effects.Run(Step::rules);
    processor.turn = 1;
    max_turns = config.CalculateMaxTurn();
    InitializePlayerManager();
    if (state)
        state->map_initialized = GetSignals().map_initialized.Subscribe(
            [state](GameCore::Map::Instance* map) { state->OnMapInitialized(map); });
    else effects.Run(Step::subscribe_map_initialized);
    effects.Run(Step::formation_movement);
    effects.Run(Step::trade_movement);
    auto* ai = boundGlobalAi(*this);
    if (ai) ai->Uninitialize();
    else effects.Run(Step::uninitialize_global_ai);
    if (GameCore::Context::Globals::GetConfiguration() == &config ? GameCore::AI::IsActive() : effects.AIActive()) {
        const auto* definitions = ai ? GameCore::Context::Globals::GetDefinitions() : nullptr;
        // Archive hosts can supply a database interface without gameplay rules.
        if (ai && definitions && (!GameCore::Context::Globals::GetGameplayDatabase() ||
                                  definitions->GetAllowedMoveDefinitions().GetCount())) ai->Initialize();
        else effects.Run(Step::initialize_global_ai);
    }
    if (map_instance) map_instance->Initialize();
    else effects.Run(Step::initialize_map_manager);
    InitializeProcessor();
    if (messages) messages->Initialize();
    else effects.Run(Step::messages);
    if (auto* setup = diplomacy_setup)
        setup->sessions.Initialize(setup->registry, setup->rows, game_attached ? &setup->turns : nullptr);
    else effects.Run(Step::diplomacy);
    effects.Run(Step::deals);
    effects.Run(Step::operations);
    effects.Run(Step::combat);
    if (victory) victory->Initialize();
    else effects.Run(Step::victory_manager);
    if (components && components->HasGameSummary()) components->EditGameSummary().Initialize();
    effects.Run(Step::game_summary);
    if (components && GameCore::Context::Globals::GetGame() == components &&
        GameCore::Context::Globals::GetScriptSystem() && GameCore::Context::Globals::GetEngineUtility())
        GameCore::Lua::GameSignals::Subscribe(this);
    effects.Run(Step::subscribe_lua);
    InitializeComponents();
    EditGameplay(*this).Unlock();
    initialized = true;
    initializing = false;
    return true;
}

// Linux XP2 RVA 0x29f5750
void Initializer::InitializeGameInstance() {
    InitializeGame();
    config.ValidateConfiguration();
    SetCurrentGameTurn(config.GetStartTurn());
    auto* reset = boosts ? boosts : grants ? grants->boost_manager : nullptr;
    if (reset) {
        reset->Reset();
        if (grants) grants->boost_manager = reset;
    } else effects.Run(Step::reset_boosts);
    if (EditGameplay(*this).GetSeed() == 0) EditGameplay(*this).Reset(config.GetSyncRandomSeed());
    for (Hash i = 0; i < (components ? components->GetComponentCount() : effects.ComponentCount()); ++i) {
        if (graphs && i == graphs->culture_index)
            graphs->culture.InitializeNewGame(gameplay, game_attached);
        else if (graphs && i == graphs->techs_index)
            graphs->techs.InitializeNewGame(gameplay, game_attached);
        else if (components) components->EditComponentByIndex(i)->InitializeNewGame();
        else effects.Run(Step::game_component, static_cast<Id>(i));
    }
    auto* techs = components ? GameCore::Game::Techs::Edit(*components) : nullptr;
    auto* culture = components ? GameCore::Game::Culture::Edit(*components) : nullptr;
    if (!techs && graphs) techs = &graphs->techs;
    if (!culture && graphs) culture = &graphs->culture;
    if (components && components->analysis && techs && culture) {
        auto& analysis = components->EditAnalysisManager();
        analysis.Bind(*techs, *culture, this);
        analysis.Initialize();
    } else effects.Run(Step::analysis);
    if (GameCore::Context::Globals::GetConfiguration() == &config ? GameCore::AI::IsActive() : effects.AIActive()) {
        const auto* context = GameCore::Context::Globals::GetContext();
        if (context && &context->GetStream().game == this && context->GetDefinitions() &&
            GameCore::AI::GlobalAi::IsInstanced())
            GameCore::Context::Globals::GetGame()->GetGlobalAi().InitializeAnalyzers();
        effects.Run(Step::ai_analyzers);
    }
}

// Linux XP2 RVA 0x2b51770
bool Initializer::InitializePlayerManager() {
    if (auto* manager = components ? components->ActiveManager() : nullptr) manager->Bind(*this);
    if (manager_initialized) return true;
    allocation.clear();
    player_to_index.fill(-1);
    player_to_id.fill(-1);
    if (auto* manager = components ? components->ActiveManager() : nullptr) manager->roster = {};
    PlayerCount() = 0;
    players = {};
    scratch_player = {};
    scratch_turn = {};
    for (auto& turn : processor.players) {
        turn.valid = turn.alive = turn.human = turn.major = turn.active = false;
    }
    processor.local_player = local_observer = -1;
    processor.hotseat = config.IsHotseat();
    processor.any_multiplayer = config.IsAnyMultiplayer();
    processor.alive_order.clear();
    manager_initialized = true;
    return true;
}

// Linux XP2 RVA 0x2b30080
void Initializer::InitializeAliveState(Id id, bool alive) {
    processor.players.at(id).alive = alive;
    config.slots.at(id).SetAlive(alive);
    effects.Run(Step::alive_configuration, id);
}

// Linux XP2 RVA 0x2b519d0
GameCore::Player::Instance* Initializer::AllocateInstance(Id id) {
    if (auto* instance = GetPlayer(id)) return instance;
    auto* instance = id == scratch_id ? &scratch_player : &players.at(id);
    instance->Construct(*this, id);
    const auto hole = std::ranges::find(allocation, -1);
    const Id index = static_cast<Id>(hole - allocation.begin());
    if (hole == allocation.end()) allocation.push_back(id);
    else *hole = id;
    turn_state(id).valid = true;
    player_to_index.at(id) = index;
    player_to_id.at(id) = id;
    if (id < scratch_id) ++PlayerCount();
    if (auto* manager = components ? components->ActiveManager() : nullptr) {
        auto& attached = manager->roster.at(id);
        if (!attached.GetComponentCount()) {
            for (const auto& row : manager->entries) attached.AddComponent(row.m_kCreator());
        }
        if (!attached.GetAIComponentCount()) {
            for (const auto& row : manager->ai_entries) attached.AddComponent(row.m_kCreator());
        }
    } else {
        effects.Run(Step::create_player_components, id);
    }
    return instance;
}

// Linux XP2 RVA 0x2b51180
GameCore::Player::Instance* Initializer::ManagerInitializePlayer(const PlayerParameters& parameters) {
    const Id id = parameters.id;
    if (!IsPlayerManagerInitialized()) return nullptr;
    auto* player = AllocateInstance(id);
    if (player) {
        InitializePlayerInstance(parameters);
        InitializeLists();
        if (auto* world = EditMap()) world->EditPlayerVisibility().InitializePlayer(id);
        else if (visibility) visibility->InitializePlayer(id);
        else effects.Run(Step::visibility_player, id);
        effects.Run(Step::player_report, id);
    }
    return player;
}

// Linux XP2 RVA 0x2b51830
bool Initializer::IsPlayerManagerInitialized() const noexcept {
    return manager_initialized;
}

// The manager uses the allocation map, including players who have died.
static bool allocated(const Initializer& game, Id id) {
    return static_cast<Hash>(id) <= Initializer::scratch_id && game.GetPlayer(id);
}

// Linux XP2 RVA 0x2b527c0
bool Initializer::IsBarbarian(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).level == barbarian;
}

// Linux XP2 RVA 0x2b52800
bool Initializer::IsFreeCities(Id id) const {
    return allocated(*this, id) && GetPlayer(id)->IsFreeCities(config);
}

// Linux XP2 RVA 0x2b52840
bool Initializer::IsMajor(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).IsMajor();
}

// Linux XP2 RVA 0x2b52880
bool Initializer::IsMinor(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).IsMinor();
}

// Linux XP2 RVA 0x2b528c0
bool Initializer::IsHuman(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).IsHuman();
}

// Linux XP2 RVA 0x2b51f30
GameCore::Player::List& Initializer::EditTeamPlayers(GameCore::TeamTypes team) {
    return lists.teams[team];
}

// Linux XP2 RVA 0x2b52940
const GameCore::Player::List* Initializer::GetTeamPlayers(GameCore::TeamTypes team) const {
    const auto& teams = GetTeamPlayersMap();
    const auto it = teams.find(team);
    return it == teams.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2b529b0
GameCore::TeamTypes Initializer::GetListTeamID(const GameCore::Player::List* members) const {
    return GameCore::TeamTypes(!members || members->empty() ? -1 : GetTeam(members->front()->GetID()));
}

// Linux XP2 RVA 0x2b51570
void Initializer::ClearLists() {
    lists = {};
    processor.alive_order.clear();
}

// Linux XP2 RVA 0x2b51c10
void Initializer::InitializeLists() {
    ClearLists();
    for (std::size_t i = 0; i < allocation.size() && i < 64; ++i) {
        const Id id = allocation[i];
        if (id == -1) continue;
        const auto& slot = GetConfiguration(id);
        if (turn_state(id).IsAlive()) {
            lists.alive.push_back(id);
            if (slot.IsMajor()) lists.majors.push_back(id);
            else if (slot.level == barbarian) lists.barbarians.push_back(id);
            else if (slot.level == free_cities) lists.free.push_back(id);
            else lists.minors.push_back(id);
        }
        auto& player = id == scratch_id ? scratch_player : players[id];
        if (!player.WasEverAlive()) continue;
        lists.ever_alive.push_back(id);
        if (slot.IsMajor()) {
            lists.ever_majors.push_back(id);
            if (const Id team = GetTeam(id); team != -1) EditTeamPlayers(GameCore::TeamTypes(team)).push_back(&player);
        } else if (slot.level != barbarian && slot.level != free_cities) {
            lists.ever_minors.push_back(id);
        }
    }
    processor.alive_order = GetAliveIDs();
}

// Linux XP2 RVA 0x2b52d60
void Initializer::SetLocalPlayer(Id id) {
    processor.local_player = id;
    local_observer = id == -1 ? 1000 : id;
}

// Linux XP2 RVA 0x2661930
void Initializer::InitializeLocalPlayer() {
    if (config.world_builder) {
        SetLocalPlayer(-1);
        local_observer = 1000;
    } else if (!config.IsHotseat()) {
        const Id id = effects.EngineLocalPlayer();
        SetLocalPlayer(allocated(*this, id) ? id : -1);
    } else {
        Id local = 1000;
        for (Id id : GetAlive()) {
            if (IsHuman(id) && turn_state(id).IsTurnActive()) {
                local = id;
                break;
            }
        }
        if (local == 1000) {
            for (Id id : GetAlive()) {
                if (IsHuman(id)) {
                    local = id;
                    break;
                }
            }
        }
        SetLocalPlayer(local);
    }
}

// Linux XP2 RVA 0x2aee770
void Initializer::SetEra(Id id, Hash era) {
    auto& player = players.at(id);
    const Id next = find_index(config.eras, era);
    if (next == player.era) return;
    const Id previous = std::exchange(player.era, next);
    if (player.player_signals) player.player_signals->era_changed.Emit(id, next);
    effects.Run(Step::player_era_signal, id, next);
    if (game_attached) {
        GetSignals().player_era_changed.Emit(id, previous, next);
        effects.Run(Step::game_era_signal, id, previous);
    }
    for (Id city : player.city_order) effects.Run(Step::city_era_report, id, city);
    effects.Run(Step::player_era_report, id, next);
}

// Linux XP2 RVA 0x2aee920
void Initializer::SetStartingEra(Id id, Hash era) {
    const Id index = era > 0x7ff ? find_index(config.eras, era) : static_cast<Id>(era);
    SetEra(id, static_cast<Hash>(index));
}

// Linux XP2 RVA 0x29f6f20
void Initializer::InitializePlayer(Id id) {
    const auto& slot = config.slots.at(id);
    if (!slot.IsParticipant() || missing(slot.civilization)) return;
    if (missing(slot.leader) && slot.IsMajor()) return;
    Id difficulty = find_index(config.difficulties, slot.handicap);
    if (difficulty == -1) difficulty = find_index(config.difficulties, config.handicap);
    ManagerInitializePlayer(id, difficulty);
    if (!players[id].initialized) return;
    players[id].InitializeListeners(effects);
    const Hash era = slot.GetStartingEraTypeID();
    SetStartingEra(id, missing(era) ? config.GetStartEra() : era);
    effects.Run(Step::player_ai, id);
    auto& player = players[id];
    player.InitializeAiSystems();
    players[id].InitializeCivilization();
    if (config.world_builder) return;
    if (slot.level == barbarian) effects.Run(Step::barbarian_player, id);
    else if (slot.level == free_cities) effects.Run(Step::free_cities_player, id);
}

// Linux XP2 RVA 0x29f6bb0
void Initializer::InitializePlayers() {
    for (Id id = 0; id < 64; ++id) {
        if (config.slots[id].IsParticipant()) InitializePlayer(id);
    }
    if (auto* ai = boundGlobalAi(*this)) ai->WaitForJobs();
    else effects.Run(Step::wait_ai_jobs);
    for (Id id = 0; id < 64; ++id) {
        if (config.slots[id].IsParticipant() && processor.players[id].valid) {
            effects.Run(Step::player_signal, id);
            GetSignals().player_initialized.Emit(&players[id]);
        }
    }
    InitializeLists();
    InitializeLocalPlayer();
}

// Linux XP2 RVA 0x29f5830
void Initializer::InitializeAISystems() {
    effects.Run(Step::global_ai_systems);
    if (auto* active = GameCore::Context::Globals::GetGame();
        active && active->HasGlobalAi() && active->GetGlobalAi().IsInitialized() &&
        GameCore::Context::Globals::GetContext() && &GameCore::Context::Globals::GetContext()->GetStream().game == this)
        active->GetGlobalAi().InitializeAiSystems();
    for (Id id : lists.alive) {
        auto& actor = players.at(id);
        if (actor.ai_control && actor.ai_control->owner == &actor && actor.ai_control->IsInitialized())
            actor.GetAiControlManager().InitializePostLoad();
        else
            effects.Run(Step::ai_post_load, id);
    }
    for (Id id : lists.barbarians) {
        for (Id other : lists.ever_alive) {
            const auto level = config.slots[other].level;
            if (level != barbarian && level != free_cities) effects.Run(Step::war, id, other);
        }
    }
    for (Id id : lists.free) {
        for (Id other : lists.ever_majors) {
            if (config.slots[other].level != free_cities) effects.Run(Step::war, id, other);
        }
    }
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b30de0
void Instance::InitializeAgenda(Simulation::Initialization::Id agenda) {
    const auto* rules = game ? game->agenda_rules : nullptr;
    const bool external = rules && rules->ai_instanced && rules->ai_initialized && rules->notify;
    auto* cityManager = GetCityManager();
    const bool cityAI = cityManager && cityManager->IsInitialized();
    const bool economicAI = cityManager && GetEconomicAI().IsInitialized() && GetEconomicAI().m_player == this;
    const bool cultureAI = this->culture_ai && GetCultureAI().readyForAgendas(*this);
    const bool researchAI = research_ai && GetResearchAI().readyForAgendas(*this);
    const bool native = (military_ai || grand_strategic_ai || behavior_trees || cityAI ||
                         cultureAI || m_pkDiplomaticAi || economicAI || researchAI || m_pkHomelandAI || m_pkTacticalAI) &&
                        AI::GlobalAi::IsInstanced() && AI::GlobalAi::Get().IsInitialized();
    if (!external && !native) return;
    using enum Simulation::Initialization::PlayerPart;
    for (auto part : {city_manager, culture_ai, diplomatic, economic, grand_strategic,
                      homeland, military, research, tactical, behavior_trees}) {
        if (native && part == city_manager && cityAI)
            cityManager->AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == culture_ai && cultureAI)
            GetCultureAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == diplomatic && m_pkDiplomaticAi && GetDiplomaticAI().GetPlayer() == this)
            GetDiplomaticAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == economic && economicAI)
            GetEconomicAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == grand_strategic && grand_strategic_ai && grand_strategic_ai->boundTo(*this))
            GetGrandStrategicAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == homeland && m_pkHomelandAI && m_pkHomelandAI->boundTo(*this))
            GetHomelandAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == military && military_ai && military_ai->boundTo(*this))
            GetMilitaryAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == research && researchAI)
            GetResearchAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == tactical && m_pkTacticalAI && m_pkTacticalAI->boundTo(*this))
            GetTacticalAI().AddPlayerAgenda(AgendaTypes{agenda});
        else if (native && part == behavior_trees && this->behavior_trees &&
                 GetBehaviorTreeManager().GetOwner() == this)
            GetBehaviorTreeManager().AddPlayerAgenda(AgendaTypes{agenda});
        else if (external)
            rules->notify(part, *this, agenda);
    }
}

// Linux XP2 RVA 0x2b31780
bool Instance::IsAgendaAllowed(Simulation::Initialization::Id agenda) const {
    for (Simulation::Initialization::Id held : agendas) {
        if (held == -1) continue;
        if (!game || !game->agenda_rules) throw std::logic_error("missing agenda definitions");
        const auto& row = game->agenda_rules->agendas.at(held);
        for (Simulation::Initialization::Id other : row.first_exclusions) if (other != -1 && other == agenda) return false;
        for (Simulation::Initialization::Id other : row.second_exclusions) if (other != -1 && other == agenda) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b318a0
bool Instance::AddAgenda(Simulation::Initialization::Id agenda, Simulation::Initialization::Id visibility) {
    if (!IsAgendaAllowed(agenda)) return false;
    std::size_t i = 0;
    for (; i < agendas.size(); ++i) {
        if (agendas[i] == agenda) return false;
        if (agendas[i] == -1) break;
    }
    if (i == agendas.size()) {
        agendas.push_back(agenda);
        agenda_visibility.push_back(visibility);
    } else {
        agendas[i] = agenda;
        agenda_visibility.at(i) = visibility;
    }
    InitializeAgenda(agenda);
    if (game) {
        if (game->agenda_rules && game->agenda_rules->report)
            game->agenda_rules->report(0x7124e66b, GetID(), agenda);
        game->GetSignals().player_agenda_added.Emit(this, agenda, visibility);
    }
    return true;
}

} // namespace GameCore::Player

namespace Simulation::Initialization {

namespace {

auto first_agenda(World::EventChoices& choices, Id id) {
    return std::ranges::find(choices.weights, id, &World::WeightedIndex::index);
}

// Only integer inputs occur in the XP2 Q8 products here.
Id agenda_product(Id a, Id b) {
    return static_cast<Id>(static_cast<Hash>(a) * static_cast<Hash>(b) << 8);
}

bool apply_agenda_preferences(const AgendaRules& rules, const GameCore::Player::Instance& player, Id leader,
                              const std::vector<Id>& used, World::EventChoices& pool,
                              World::EventChoices& guaranteed, std::vector<Id>& saved) {
    const auto it = rules.preferred_by_leader.find(leader);
    const std::vector<AgendaRules::Preference> empty;
    const auto& preferred = it == rules.preferred_by_leader.end() ? empty : it->second;
    const auto preference = [&](Id agenda) {
        return rules.preference ? rules.preference(player, agenda) : 0;
    };
    Id chance = 0, replaced = 0;
    for (auto [index, percent] : preferred) {
        if (index == -1) continue;
        auto item = first_agenda(pool, rules.random_rows.at(index).agenda);
        if (item == pool.weights.end()) continue;
        chance = static_cast<Id>(static_cast<Hash>(chance) + percent);
        replaced = static_cast<Id>(static_cast<Hash>(replaced) + item->weight);
    }
    for (auto item : pool.weights) {
        Id value = std::max(0, preference(item.index));
        chance = static_cast<Id>(static_cast<Hash>(chance) + value);
        replaced = static_cast<Id>(static_cast<Hash>(replaced) + value);
    }

    if (chance >= 100) {
        for (auto [index, percent] : preferred) {
            if (index != -1 && first_agenda(pool, rules.random_rows.at(index).agenda) != pool.weights.end())
                guaranteed.weights.push_back({index, percent});
        }
        for (auto item : pool.weights) {
            Id value = preference(item.index);
            if (value <= 0) continue;
            for (Id index : rules.agendas.at(item.index).random_rows)
                guaranteed.weights.push_back({index, value});
        }
        return true;
    }

    const Id base = static_cast<Id>(static_cast<Hash>(pool.GetTotalWeight()) - replaced);
    const Id remaining = static_cast<Id>(100u - chance);
    const Id extra = static_cast<Id>(static_cast<Hash>(base) * chance) / remaining;
    for (auto [index, percent] : preferred) {
        if (index == -1 || percent <= 0) continue;
        const auto& row = rules.random_rows.at(index);
        auto item = first_agenda(pool, row.agenda);
        if (item == pool.weights.end() || (row.game_limit >= 0 && used.at(row.agenda) >= row.game_limit))
            continue;
        const Id weight_q8 = agenda_product(percent, base) / remaining;
        if (weight_q8 > 256) {
            saved.at(row.agenda) = item->weight;
            item->weight = weight_q8 >> 8;
        }
    }
    for (auto candidate : pool.weights) {
        const Id value = preference(candidate.index);
        if (value <= 0) continue;
        for (Id index : rules.agendas.at(candidate.index).random_rows) {
            auto item = first_agenda(pool, index);
            if (item == pool.weights.end()) continue;
            const Id delta = agenda_product(value, static_cast<Id>(static_cast<Hash>(extra) + base)) >> 8;
            if (saved.at(index)) item->weight = static_cast<Id>(static_cast<Hash>(item->weight) + delta);
            else {
                saved.at(index) = item->weight;
                item->weight = delta;
            }
        }
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x29f7180
void Initializer::InitializePlayerRandomAgendas(Id count, const std::vector<Id>& tags,
                                                Id visibility, Id player) {
    if (config.world_builder || count <= 0) return;
    if (!agenda_rules) throw std::logic_error("missing random agenda definitions");
    const auto& rules = *agenda_rules;
    std::vector<Id> used(rules.agendas.size());
    for (Id id : GetWasEverAliveMajors()) {
        for (Id agenda : players[id].GetAgendas()) if (agenda != -1) ++used.at(agenda);
    }

    const Id era = find_index(config.eras, config.start_era);
    const bool obsolete = era >= 0 && static_cast<std::size_t>(era) < config.start_eras.size() &&
                          config.start_eras[era].IsObsoleteReligion();
    World::EventChoices pool;
    for (Id tag : tags) {
        for (Id agenda : rules.tags.at(tag)) {
            const auto& rows = rules.agendas.at(agenda).random_rows;
            const bool blocked = std::ranges::any_of(rows, [&](Id index) {
                const auto& row = rules.random_rows.at(index);
                return used.at(agenda) >= (row.game_limit < 0 ? 2 : row.game_limit) ||
                       (obsolete && row.requires_religion);
            });
            if (!blocked) pool.weights.push_back({agenda, 1});
        }
    }

    for (Id id : GetAliveMajors()) {
        auto& owner = players[id];
        if (player != -1 && player != owner.GetID()) continue;
        std::vector<Id> saved(used.size());
        World::EventChoices guaranteed;
        const Id leader = find_index(config.leaders, config.slots[id].leader);
        const bool use_guaranteed = leader != -1 &&
            apply_agenda_preferences(rules, owner, leader, used, pool, guaranteed, saved);
        const auto& choices = use_guaranteed ? guaranteed : pool;
        for (Id i = 0; i < count; ++i) {
            if (!use_guaranteed && pool.GetTotalWeight() <= 0) continue;
            Id pick = choices.ChooseByWeight(EditGameplay(*this));
            for (int draw = 1; draw < 5 && !owner.IsAgendaAllowed(pick); ++draw)
                pick = choices.ChooseByWeight(EditGameplay(*this));

            // Only the ordinary direct path interprets the pick as an agenda.
            // Fallback scans random rows, but a reached limit masks the original pick.
            const auto record_random_row = [&](Id index) {
                const auto& row = rules.random_rows.at(index);
                const Id n = ++used.at(index);
                if (row.game_limit >= 0 && n >= row.game_limit) {
                    auto item = first_agenda(pool, pick);
                    if (item != pool.weights.end()) item->weight = 0;
                }
            };
            const Id agenda = use_guaranteed ? rules.random_rows.at(pick).agenda : pick;
            if (!owner.AddAgenda(agenda, visibility)) {
                for (auto item : pool.weights) {
                    if (item.weight > 0 && owner.AddAgenda(rules.random_rows.at(item.index).agenda, visibility)) {
                        record_random_row(item.index);
                        break;
                    }
                }
            } else if (use_guaranteed) {
                record_random_row(pick);
            } else {
                const Id n = ++used.at(pick);
                for (Id index : rules.agendas.at(pick).random_rows) {
                    const Id limit = rules.random_rows.at(index).game_limit;
                    if (limit >= 0 && n >= limit) first_agenda(pool, pick)->weight = 0;
                }
            }
        }
        if (use_guaranteed) return;
        for (std::size_t index = 0; index < saved.size(); ++index) {
            if (saved[index] <= 0) continue;
            auto item = first_agenda(pool, static_cast<Id>(index));
            if (item != pool.weights.end() && item->weight > 0) item->weight = saved[index];
        }
    }
}

// Linux XP2 RVA 0x29f6d10
void Initializer::InitializePlayerHistoricalAgendas() {
    for (Id id : lists.majors) {
        const auto* context = GameCore::Context::Globals::GetContext();
        const bool live = context && &context->GetStream().game == this && context->GetDefinitions() &&
                          context->GetDefinitions()->GetAgendaDefinitions().GetCount() && players[id].game == this;
        const Id agenda = live ? int(GameCore::AI::GlobalAi::GetHistoricalAgenda(&players[id]))
                               : effects.HistoricalAgenda(id);
        if (agenda == -1) continue;
        if (agenda_rules) players[id].AddAgenda(agenda, 0);
        else effects.Run(Step::historical_agenda, id, agenda);
    }
}

// Linux XP2 RVA 0x29f70f0
void Initializer::InitializePlayerRandomAgendasForEra(Id era) {
    for (const auto& row : config.random_agendas) {
        if (row.era != era) continue;
        if (agenda_rules) InitializePlayerRandomAgendas(row.count, row.tags, row.visibility, -1);
        else effects.SelectRandomAgendas(row, -1);
    }
}

// Linux XP2 RVA 0x29f6d70
void Initializer::InitializePlayerRandomAgendas() {
    const Id start = find_index(config.eras, config.start_era);
    if (start < 0) throw std::invalid_argument("missing start era for random agendas");
    const Id chronology = config.eras[start].chronology;
    for (std::size_t i = 0; i < config.eras.size(); ++i) {
        if (config.eras[i].chronology <= chronology) {
            InitializePlayerRandomAgendasForEra(static_cast<Id>(i));
        }
    }
}

} // namespace Simulation::Initialization

namespace GameCore::Map {

// Linux XP2 RVA 0x2d13500
bool StartPosInfo::operator==(const StartPosInfo& other) const noexcept {
    return type == other.type && Index() == other.Index();
}

// Linux XP2 RVA 0x29fb750
const std::map<Simulation::Initialization::Id, Simulation::Initialization::StartPosInfo>& StartPositions::GetStartPositions() const {
    return game.starts.positions;
}

// Linux XP2 RVA 0x29fbe20
Simulation::Initialization::StartPosInfo StartPosInfo::Info(Simulation::Initialization::StartType type) {
    return {type, -1};
}

// Linux XP2 RVA 0x29fb850
Simulation::Initialization::StartPosInfo StartPosInfo::RandomMajor() {
    return Info(Simulation::Initialization::StartType::random_major);
}

// Linux XP2 RVA 0x29fb870
Simulation::Initialization::StartPosInfo StartPosInfo::RandomMinor() {
    return Info(Simulation::Initialization::StartType::random_minor);
}

// Linux XP2 RVA 0x2b35b50
Simulation::Initialization::StartPosInfo StartPosInfo::PlayerInfo(Simulation::Initialization::Id player) {
    return {Simulation::Initialization::StartType::player, player};
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

static Id start_index(const std::map<Hash, Id>& types, Hash key) {
    if (key >= types.size() && key <= 0x7ff) return -1;
    return find_index(types, key);
}

}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0f800
Simulation::Initialization::StartPosInfo StartPositions::Info(Leader leader) const {
    return {Simulation::Initialization::StartType::leader, Simulation::Initialization::start_index(game.config.leaders, leader.type)};
}

// Linux XP2 RVA 0x2d0f820
Simulation::Initialization::StartPosInfo StartPositions::Info(Civilization civ) const {
    return {Simulation::Initialization::StartType::civilization, Simulation::Initialization::start_index(game.config.civilizations, civ.type)};
}

// Linux XP2 RVA 0x29fb770
Simulation::Initialization::Id StartPositions::GetStartPositionCount(Leader leader) const {
    return game.starts.GetStartPositionCount(Info(leader));
}

// Linux XP2 RVA 0x29fb7a0
Simulation::Initialization::Id StartPositions::GetStartPositionByIndex(Simulation::Initialization::Id index, Leader leader) const {
    return game.starts.GetStartPositionByIndex(index, Info(leader));
}

// Linux XP2 RVA 0x29fb7e0
Simulation::Initialization::Id StartPositions::GetStartPositionCount(Civilization civ) const {
    return game.starts.GetStartPositionCount(Info(civ));
}

// Linux XP2 RVA 0x29fb810
Simulation::Initialization::Id StartPositions::GetStartPositionByIndex(Simulation::Initialization::Id index, Civilization civ) const {
    return game.starts.GetStartPositionByIndex(index, Info(civ));
}

// Linux XP2 RVA 0x2b32f20
void StartPositions::SetStartPosition(Simulation::Initialization::Id plot, Simulation::Initialization::Id player) {
    game.SetStartPosition(plot, StartPosInfo::PlayerInfo(player));
}

// Linux XP2 RVA 0x2d670f0
void StartPositions::SetStartPosition(Simulation::Initialization::Id plot, Leader leader) {
    game.SetStartPosition(plot, Info(leader));
}

// Linux XP2 RVA 0x2d67130
void StartPositions::SetStartPosition(Simulation::Initialization::Id plot, Civilization civ) {
    game.SetStartPosition(plot, Info(civ));
}

} // namespace GameCore::Map

namespace Simulation::Initialization {

// Linux XP2 RVA 0x2d0f390
Id StartPositioner::GetStartPosition(StartPosInfo info) const {
    for (const auto& [plot, value] : positions) {
        if (value == info) return plot;
    }
    return -1;
}

// Linux XP2 RVA 0x2d0f610
Id StartPositioner::GetStartPositionCount(StartPosInfo info) const {
    Id count = 0;
    for (const auto& entry : positions) {
        if (entry.second == info) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d0f6a0
Id StartPositioner::GetStartPositionByIndex(Id index, StartPosInfo info) const {
    for (const auto& [plot, value] : positions) {
        if (value != info) continue;
        if (index <= 0) return plot;
        --index;
    }
    return -1;
}

// Linux XP2 RVA 0x2d0f4e0
void Initializer::SetPlotStartPositionState(Id plot, bool starting) {
    if (!map || !map->GetPlot(plot)) return;
    if (starting) starts.starting_plots.insert(plot);
    else starts.starting_plots.erase(plot);
    effects.Run(Step::plot_start_state, plot, starting);
}

// Linux XP2 RVA 0x2d0f1d0
void Initializer::SetPlayerStartPositionConfig(Id id, Id plot) {
    if (id < 0 || id > scratch_id) return;
    const auto position = map && map->IsPlot(plot) ? map->GetPlotXY(plot) : invalid;
    config.EditPlayerConfiguration(id).SetStartingPosition(position);
    if (GetPlayer(id)) SetLocation(id, position);
    effects.Run(Step::position_configuration, id);
}

// Linux XP2 RVA 0x2d132f0
void Initializer::ClearPlayerStartPositionConfig(Id id) {
    SetPlayerStartPositionConfig(id, -1);
}

// Linux XP2 RVA 0x2d0f430
void Initializer::ClearStartPosition(Id plot) {
    const auto found = starts.positions.find(plot);
    if (found == starts.positions.end()) return;
    const StartPosInfo previous = found->second;
    starts.positions.erase(found);
    SetPlotStartPositionState(plot, false);
    if (previous.type == StartType::player) ClearPlayerStartPositionConfig(previous.Index());
}

// Linux XP2 RVA 0x2d0f2e0
void Initializer::SetStartPosition(Id plot, StartPosInfo info) {
    if (info.type == StartType::empty) {
        ClearStartPosition(plot);
        return;
    }
    if (info.type != StartType::random_major && info.type != StartType::random_minor) {
        const Id previous = starts.GetStartPosition(info);
        if (previous == plot) return;
        if (previous != -1) ClearStartPosition(previous);
    }
    auto& entry = starts.positions[plot];
    if (entry.type == StartType::player) ClearPlayerStartPositionConfig(entry.Index());
    entry = info;
    SetPlotStartPositionState(plot, true);
    if (info.type == StartType::player) SetPlayerStartPositionConfig(info.Index(), plot);
}

// Linux XP2 RVA 0x2b2c810
void Initializer::SetLocation(Id id, PlotCoord location) {
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    const auto configured = config.GetPlayerConfiguration(id).GetStartingPosition();
    if (configured != location) {
        if (!map) throw std::logic_error("setting a start position requires a map");
        if (location.IsValid()) {
            GameCore::Map::StartPositions{*this}.SetStartPosition(map->GetPlotIndex(location), id);
        } else if (configured.IsValid()) {
            ClearStartPosition(map->GetPlotIndex(configured));
        }
    }
    player.EditStartingValues().location = location;
}

// Linux XP2 RVA 0x29f62d0
void Initializer::PlaceOnSameTeam(Id first, Id second) {
    if (visibility && visibility->discovery && visibility->discovery->contacts) {
        auto& contacts = *visibility->discovery->contacts;
        auto& relations = contacts.relations;
        relations.SetPermanentAlliance(first, second, GetCurrentGameTurn());
        relations.SetPermanentAlliance(second, first, GetCurrentGameTurn());
        relations.player(first).RecheckVisibilityOn(second, contacts);
        relations.player(second).RecheckVisibilityOn(first, contacts);
        return;
    }
    effects.Run(Step::permanent_alliance, first, second);
    effects.Run(Step::permanent_alliance, second, first);
    effects.Run(Step::recheck_visibility, first, second);
    effects.Run(Step::recheck_visibility, second, first);
}

// Linux XP2 RVA 0x29f60c0
void Initializer::InitializeTeams() {
    std::vector<std::pair<Id, Id>> pairs;
    for (Id first : lists.alive) {
        const Id team = GetTeam(first);
        if (team == -1) continue;
        for (Id second : lists.alive) {
            if (first < second && GetTeam(second) == team) {
                pairs.emplace_back(first, second);
            }
        }
    }
    for (const auto& [first, second] : pairs) PlaceOnSameTeam(first, second);
}

// Linux XP2 RVA 0x29f5aa0
bool Initializer::InitializePlayersFromStartPositions(bool allow_assignment) {
    if (config.world_builder) return true;
    if (!map) throw std::logic_error("starting positions require a generated map");
    const auto settler_type = static_cast<Id>(GameCore::Utilities::MakeHash("UNIT_SETTLER"));
    const GameCore::Map::StartPositions positions{*this};
    const bool initially_empty = positions.GetStartPositions().empty();
    bool missing_plot = false;
    const auto choose = [&](const auto& source, auto info) {
        const Id count = source.GetStartPositionCount(info);
        if (!count) return Id{-1};
        const Id index = count == 1 ? 0 : GetRandNum(static_cast<std::uint16_t>(count));
        return source.GetStartPositionByIndex(index, info);
    };
    for (Id id : lists.alive) {
        const auto& slot = config.slots[id];
        const auto& player = players[id];
        if (slot.level == barbarian || player.location.IsValid()) continue;
        if (player.capital) {
            SetLocation(id, *player.capital);
        } else if (grants && !grants->State(id).units.empty()) {
            const auto& state = grants->State(id);
            // XP2 passes a raw hash to a predicate comparing numeric type IDs.
            const auto* match = state.Find(settler_type);
            if (!match) match = &state.units.begin()->second;
            SetLocation(id, match->operations.location);
        } else if (player.settler || player.first_unit) {
            SetLocation(id, player.settler ? *player.settler : *player.first_unit);
        } else if (slot.position.IsValid() && map->GetPlot(slot.position)) {
            SetLocation(id, slot.position);
        } else {
            Id plot = choose(positions, GameCore::Map::StartPositions::Leader{slot.leader});
            if (plot == -1) {
                plot = choose(positions, GameCore::Map::StartPositions::Civilization{slot.civilization});
            }
            if (plot == -1) {
                if (slot.level == free_cities) continue;
                plot = choose(starts, slot.IsMajor() ? StartPosInfo::RandomMajor() : StartPosInfo::RandomMinor());
            }
            if (map->IsPlot(plot)) SetLocation(id, map->GetPlotXY(plot));
            else missing_plot = true;
        }
    }
    bool success = true;
    if (missing_plot && allow_assignment && initially_empty) {
        if (map_scripts) {
            Generator generator(*this, "SetDefaultAssignedStartingPlots.lua");
            success = generator.AssignStartingPositions();
        } else {
            effects.Run(Step::create_generator);
            success = effects.AssignStartingPositions();
            effects.Run(Step::destroy_generator);
        }
    }
    for (Id id : lists.alive) {
        const Hash level = config.slots[id].level;
        if (level != barbarian && level != free_cities && !players[id].location.IsValid()) {
            success = false;
        }
    }
    if (!success) return false;
    for (Id id : lists.alive) {
        const Hash level = config.slots[id].level;
        if (level != barbarian && level != free_cities) {
            if (grants) grants->InitializeStartingState(id);
            else effects.Run(Step::starting_state, id);
        } else {
            const Id era = players[id].era;
            if (era != -1 && config.eras.at(era).chronology >= 2) {
                if (grants) {
                    grants->SetAllTechsByPreviousEra(id, era);
                    grants->SetAllCivicsByPreviousEra(id, era);
                } else {
                    effects.Run(Step::previous_techs, id, era);
                    effects.Run(Step::previous_civics, id, era);
                }
            }
        }
    }
    auto* active = GameCore::Context::Globals::GetGame();
    if (map_instance && GameCore::Context::Globals::GetMap() == map_instance &&
        active && active->HasGlobalAi() && active->GetGlobalAi().IsInitialized())
        active->GetGlobalAi().InitializeFromStartPositions();
    else
        effects.Run(Step::ai_start_positions);
    InitializeTeams();
    return true;
}

// Linux XP2 RVA 0x29f5a20
void Initializer::InitializeVictoryConditions() {
    if (victory) victory->InitializeGlobalDefeats();
    else effects.Run(Step::global_defeats);
    for (Id id : lists.alive) {
        if (victory) victory->InitializeRosterPlayer(id);
        else effects.Run(Step::player_victory, id);
    }
}

// Linux XP2 RVA 0x29fb890
MapParameters::MapParameters(Id width, Id height, Id top, Id bottom, bool wrap_x, bool wrap_y, Hash size)
    : width(width), height(height), top_latitude(top), bottom_latitude(bottom),
      wrap_x(wrap_x), wrap_y(wrap_y), size(size) {}

// Linux XP2 RVA 0x29fb8c0
bool Initializer::DisableVisibilityUpdateMessages(bool disabled) noexcept {
    return std::exchange(visibility_disabled, disabled);
}

// Linux XP2 RVA 0x29f6df0
bool Initializer::IsGenerating() const noexcept {
    return generating;
}

static Script classify_path(std::string_view path) {
    const auto dot = path.rfind('.');
    if (dot == std::string_view::npos) return Script::other;
    std::string extension(path.substr(dot));
    for (char& c : extension) {
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    }
    if (extension == ".lua") return Script::lua;
    if (extension == ".civ6map") return Script::world_builder_map;
    return Script::other;
}

// Linux XP2 RVA 0x29f5390
bool Initializer::ResolveScriptPath(std::string& path) const {
    const auto& map = config.GetMapConfiguration();
    if (!map.HasScript()) return false;
    wchar_t buffer[260]{};
    map.GetScript(buffer, std::size(buffer));
    path = std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.to_bytes(buffer);
    if (map_files && map_files->resolve) {
        if (auto resolved = map_files->resolve(path)) path = *resolved;
    }
    return true;
}

// Linux XP2 RVA 0x29f5480
bool Initializer::OpenWorldBuilderMap() {
    if (!map_files) return false;
    if (map_files->database_open && map_files->database_open()) return true;
    std::string path;
    return ResolveScriptPath(path) && classify_path(path) == Script::world_builder_map &&
           map_files->open && map_files->open(path);
}

// Linux XP2 RVA 0x29f55c0
void Initializer::CloseWorldBuilderMap() {
    effects.Run(Step::close_world_builder_map);
}

// Linux XP2 RVA 0x29f8300
bool Initializer::ResolveScriptedValues() {
    if (!OpenWorldBuilderMap() || !map_files->database_open || !map_files->database_open()) return true;
    GameCore::Configuration::Game::Instance source;
    map_files->read_players(source);
    auto remaining = static_cast<std::uint32_t>(config.city_state_count);
    for (Id id : source.participants) {
        if (!remaining) continue;
        const GameCore::Configuration::Player::Instance& slot = source.slots.at(id);
        if (!slot.IsMinor()) continue;
        Id destination = config.FindMatchingPlayer(slot);
        --remaining;
        if (destination == -1) destination = config.GetFirstAvailablePlayer();
        if (destination == -1) destination = config.GetFirstNotInUsePlayer();
        if (destination != -1) map_files->copy_values(config.slots.at(destination), slot);
    }
    config.UpdatePlayerLists();
    return true;
}

// Linux XP2 RVA 0x29f8640
bool Initializer::ResolveRandomLeaders(const RandomResolution& resolution) {
    const auto pool = resolution.all_leaders();
    bool success = true;
    for (Id id : config.participants) {
        success &= resolution.resolve_leader(id, config, pool);
    }
    return success;
}

// Linux XP2 RVA 0x29f8600
bool Initializer::ResolveRandomValues(const RandomResolution& resolution) {
    if (config.world_builder) return true;
    const bool leaders = ResolveRandomLeaders(resolution);
    const bool states = resolution.city_states(config);
    return leaders && states;
}

// Linux XP2 RVA 0x29f6380
bool Initializer::InitializeNewGame() {
    generating = true;
    if (config.world_builder) config.EditMapConfiguration().SetWorldBuilder(true);
    InitializeGameInstance();
    InitializePlayers();
    if (!config.world_builder) {
        InitializeAISystems();
        InitializePlayerHistoricalAgendas();
        InitializePlayerRandomAgendas();
    }
    parameters.emplace(0, 0, 90, -90, true, false, none);
    const bool previous = DisableVisibilityUpdateMessages(true);
    auto liveScripts = [this] {
        auto* context = GameCore::Context::Globals::GetContext();
        return context && context->scripting && GameCore::Context::Globals::GetScriptSystem() &&
               &context->GetStream().game == this;
    };
    bool success = false;
    std::string path;
    const Script script = map_files
        ? (ResolveScriptPath(path) ? classify_path(path) : Script::missing)
        : effects.ResolveScriptPath();
    if (script == Script::lua) {
        std::optional<Generator> generator;
        if (map_scripts) generator.emplace(*this, path);
        else effects.Run(Step::create_generator);
        if (config.world_builder) parameters->wrap_x = config.GetMapConfiguration().GetMapWorldWrap();
        if (generator) generator->GetMapInitData(*parameters, config.GetMapConfiguration().GetMapSize());
        else effects.Run(Step::map_init_data);
        Generator::GetRandom(*this).Reset(config.GetMapConfiguration().GetRandomSeed());
        if (map_instance) {
            map_instance->Initialize(*parameters);
        } else {
            effects.Run(Step::initialize_map);
            if (grants && map) {
                // Map::Instance::Initialize(parameters) sets up the surface before generation.
                grants->occupants.Initialize(map->GetGridWidth(), map->GetGridHeight());
                grants->occupants.AddLayer(0);
            }
            if (visibility) {
                if (!map) throw std::logic_error("visibility requires a map before generation");
                visibility->Initialize(map->GetGridWidth(), map->GetGridHeight(), map->IsWrapX(), map->IsWrapY());
            }
        }
        DisableVisibilityUpdateMessages(true);
        const bool generated = generator ? generator->GenerateRandomMap() : effects.GenerateRandomMap();
        if (!generated) {
            effects.ReportError(Error::generate_map, 0x5c1317d7);
        } else {
            effects.Run(Step::map_generated, 0x1386bf43);
            if (signals) GetSignals().map_generation_complete.Emit(0x1386bf43);
            success = InitializePlayersFromStartPositions(false);
            if (!success) effects.ReportError(Error::initialize_players, 0x5c1317d7);
        }
        if (!generator) effects.Run(Step::destroy_generator);
    } else if (script == Script::world_builder_map) {
        if (!OpenWorldBuilderMap()) {
            if (map_files && map_files->report_open_error) {
                map_files->report_open_error(path, 0xc6e8b941, 0x45f5245b);
            }
        } else {
            effects.Run(Step::resolve_player_remapping);
            effects.Run(Step::read_required_configuration);
            effects.Run(Step::read_game_state);
            effects.Run(Step::map_generated, 0x19a71e52);
            if (signals) GetSignals().map_generation_complete.Emit(0x19a71e52);
            DisableVisibilityUpdateMessages(true);
            success = InitializePlayersFromStartPositions(true);
            if (success) {
                path.replace(path.rfind('.'), std::string::npos, ".lua");
                if (liveScripts()) {
                    auto wide = std::wstring_convert<std::codecvt_utf8<wchar_t>>{}.from_bytes(path);
                    GameCore::Scripting::Manager::GetInstance().LoadState(wide.c_str(), false, false);
                } else {
                    map_files->load_state(path);
                }
            } else {
                effects.ReportError(Error::initialize_players, 0x5c1317d7);
            }
        }
    }
    if (success) {
        if (liveScripts()) GameCore::Scripting::Manager::GetInstance().LoadGameplayScripts();
        else effects.Run(Step::load_gameplay_scripts);
        if (!config.world_builder) InitializeVictoryConditions();
        if (!config.world_builder) {
            effects.Run(Step::new_game_lua);
            effects.Run(Step::new_game_signal);
        }
    }
    CloseWorldBuilderMap();
    DisableVisibilityUpdateMessages(previous);
    generating = false;
    return success;
}

} // namespace Simulation::Initialization

namespace GameCore::Configuration::Game {

const Simulation::PlotYield::PropertyMap* Instance::GameVariants() const {
    return GetRootValues().values.GetVariant(GameCore::Utilities::MakeHash("GAME_ROOT")).AsMap();
}

// Linux XP2 RVA 0x28e4750
const char* Instance::GetRuleSet() const {
    const auto* values = GameVariants();
    return values ? values->GetVariant(GameCore::Utilities::MakeHash("RULESET")).AsString() : nullptr;
}

// Linux XP2 RVA 0x28e4770
void Instance::SetRuleSet(const char* ruleset) {
    const auto key = GameCore::Utilities::MakeHash("RULESET");
    if (!ruleset && !GameVariants()) return;
    auto& child = EditRootValues().values[GameCore::Utilities::MakeHash("GAME_ROOT")];
    if (!child.AsMap()) {
        child.type = 10;
        child.entries = std::make_shared<Simulation::PlotYield::PropertyMap>();
    }
    if (ruleset) child.entries->SetVariant(key, ruleset);
    else child.entries->RemoveVariant(key);
}

// Linux XP2 RVA 0x28e4850
GameCore::TurnTimerTypes Instance::GetTurnTimerType() const {
    const auto* values = GameVariants();
    return static_cast<GameCore::TurnTimerTypes>(
        values ? values->GetVariant(GameCore::Utilities::MakeHash("TURN_TIMER_TYPE")).AsInt() : 0);
}

// Linux XP2 RVA 0x28e4d20
bool Instance::IsLAN() const {
    return GetGameValues().game_mode == 0x0138409a;
}

// Linux XP2 RVA 0x28e4e60
GameCore::Configuration::GameModeTypes Instance::GetGameMode() const {
    return static_cast<GameCore::Configuration::GameModeTypes>(GetGameValues().game_mode);
}

// Linux XP2 RVA 0x2c7e600
const Simulation::Initialization::ConfigurationRoot& Instance::GetRootValues() const {
    return *root_;
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Player {

// Linux XP2 RVA 0x28eb2f0
const char* Instance::GetCivilizationLevelTypeName() const {
    return level_name.empty() ? nullptr : level_name.c_str();
}

// Linux XP2 RVA 0x28ebf60
void Instance::SetStartingEraTypeName(const char* name) {
    const auto key = GameCore::Utilities::MakeHash("STARTING_ERA_TYPE_NAME");
    if (name && std::ranges::equal(std::string_view(name), std::string_view("UNDEFINED"),
                                   [](unsigned char a, char b) { return std::toupper(a) == b; })) {
        variants.RemoveVariant(key);
        starting_era_name.reset();
        era = 0;
    } else {
        starting_era_name = name ? name : "";
        variants.SetVariant(key, starting_era_name->c_str());
    }
}

// Linux XP2 RVA 0x28ec020
GameCore::PlayerColorTypes Instance::GetColor() const {
    return static_cast<GameCore::PlayerColorTypes>(color);
}

// Linux XP2 RVA 0x28ec0b0
const char* Instance::GetStartingEraTypeName(bool unresolved) const {
    if (!starting_era_name) {
        if (!unresolved) return nullptr;
        return variants.contains(GameCore::Utilities::MakeHash("STARTING_ERA_TYPE_NAME")) ? "DEFAULT" : "UNDEFINED";
    }
    return unresolved && starting_era_name->empty() ? "DEFAULT" : starting_era_name->c_str();
}

} // namespace GameCore::Configuration::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x22180c0
void StartEra::SetEraType(const char* value) {
    era_type = value ? value : "";
    type = value ? GameCore::Utilities::MakeHash(era_type.c_str()) : 0;
}

// Linux XP2 RVA 0x226ee30
void StartEra::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x226ee40
void StartEra::SetDistrictProductionRate(std::int32_t value) {
    district_production_rate = value;
}

// Linux XP2 RVA 0x226ee50
void StartEra::SetFaith(std::int32_t value) {
    faith = value;
}

// Linux XP2 RVA 0x226ee60
void StartEra::SetIsFirstTurnCivicChange(bool value) {
    first_turn_civic_change = value;
}

// Linux XP2 RVA 0x226ee70
void StartEra::SetGold(std::int32_t value) {
    gold = value;
}

// Linux XP2 RVA 0x226ee80
void StartEra::SetGrowthRate(std::int32_t value) {
    growth_rate = value;
}

// Linux XP2 RVA 0x226ee90
void StartEra::SetIsIgnoreGoodyHutTurn(bool value) {
    ignore_goody_hut_turn = value;
}

// Linux XP2 RVA 0x226eea0
void StartEra::SetIsObsoleteReligion(bool value) {
    obsolete_religion = value;
}

// Linux XP2 RVA 0x226eeb0
void StartEra::SetProductionRate(std::int32_t value) {
    production_rate = value;
}

// Linux XP2 RVA 0x226eec0
void StartEra::SetStartingAmenitiesCapital(std::int32_t value) {
    starting_amenities_capital = value;
}

// Linux XP2 RVA 0x226eed0
void StartEra::SetStartingAmenitiesOtherCities(std::int32_t value) {
    starting_amenities_other_cities = value;
}

// Linux XP2 RVA 0x226eee0
void StartEra::SetStartingHousingCapital(std::int32_t value) {
    starting_housing_capital = value;
}

// Linux XP2 RVA 0x226eef0
void StartEra::SetStartingHousingOtherCities(std::int32_t value) {
    starting_housing_other_cities = value;
}

// Linux XP2 RVA 0x226ef00
void StartEra::SetStartingMeleeStrengthMajor(std::int32_t value) {
    starting_melee_strength_major = value;
}

// Linux XP2 RVA 0x226ef10
void StartEra::SetStartingMeleeStrengthMinor(std::int32_t value) {
    starting_melee_strength_minor = value;
}

// Linux XP2 RVA 0x226ef20
void StartEra::SetStartingPopulationCapital(std::int32_t value) {
    starting_population_capital = value;
}

// Linux XP2 RVA 0x226ef30
void StartEra::SetStartingPopulationOtherCities(std::int32_t value) {
    starting_population_other_cities = value;
}

// Linux XP2 RVA 0x226ef40
void StartEra::SetStartingRangedStrengthMajor(std::int32_t value) {
    starting_ranged_strength_major = value;
}

// Linux XP2 RVA 0x226ef50
void StartEra::SetStartingRangedStrengthMinor(std::int32_t value) {
    starting_ranged_strength_minor = value;
}

// Linux XP2 RVA 0x226ef60
void StartEra::SetTiles(std::int32_t value) {
    tiles = value;
}

// Linux XP2 RVA 0x226ef70
void StartEra::SetYear(std::int32_t value) {
    year = value;
}

// Linux XP2 RVA 0x2291af0
std::int32_t StartEra::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x23065f0
void StartEra::SetCollectionIndex(std::uint32_t value) {
    collection_index = value;
}

// Linux XP2 RVA 0x231e540
void StartEra::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e570
const char* StartEra::GetTypeName() const {
    return era_type.c_str();
}

// Linux XP2 RVA 0x23210e0
void StartEra::SetEraReference(const GameCore::Definition::Era * eraReference) {
    era_reference = eraReference;
}

} // namespace GameCore::Definition

namespace GameCore::Player {

// Linux XP2 RVA 0x1fcc8d0
GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() {
    return *grand_strategic_ai;
}

// Linux XP2 RVA 0x1fcca90
GameCore::AI::Control::Manager & Instance::GetAiControlManager() {
    return *ai_control;
}

// Linux XP2 RVA 0x1fccde0
GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() {
    return *behavior_trees;
}

// Linux XP2 RVA 0x1fcce80
GameCore::AI::Military & Instance::GetMilitaryAI() {
    return *military_ai;
}

// Linux XP2 RVA 0x1fcd150
const GameCore::AI::Targets & Instance::GetTargets() const {
    return *external_targets;
}

// Linux XP2 RVA 0x1fceb10
GameCore::AI::CultureAi & Instance::GetCultureAI() {
    return *culture_ai;
}

// Linux XP2 RVA 0x1fcebf0
GameCore::AI::Research & Instance::GetResearchAI() { return *research_ai; }

// Linux XP2 RVA 0x1fd02a0
GameCore::Player::Signals & Instance::GetSignals() {
    return *player_signals;
}

// Linux XP2 RVA 0x1fe23c0
const GameCore::AI::GrandStrategic & Instance::GetGrandStrategicAI() const {
    return *grand_strategic_ai;
}

// Linux XP2 RVA 0x1fe2560
const GameCore::AI::Research & Instance::GetResearchAI() const { return *research_ai; }

// Linux XP2 RVA 0x1fe2580
const GameCore::AI::CultureAi & Instance::GetCultureAI() const {
    return *culture_ai;
}

// Linux XP2 RVA 0x1fe2640
const GameCore::AI::Military & Instance::GetMilitaryAI() const {
    return *military_ai;
}

// Linux XP2 RVA 0x1fe50a0
GameCore::AI::Economic& Instance::GetEconomicAI() {
    return GetCityManager()->economy;
}

// Linux XP2 RVA 0x1fe5110
const GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() const {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x1fe58f0
const GameCore::AI::Control::Manager & Instance::GetAiControlManager() const {
    return *ai_control;
}

// Linux XP2 RVA 0x2020230
GameCore::AI::Planning::Manager& Instance::EditUnitPlanning() {
    return *unit_planning;
}

// Linux XP2 RVA 0x2020280
GameCore::AI::Diplomatic & Instance::GetDiplomaticAI() {
    return *m_pkDiplomaticAi;
}

// Linux XP2 RVA 0x20204a0
GameCore::AI::Homeland & Instance::GetHomelandAI() {
    return *m_pkHomelandAI;
}

// Linux XP2 RVA 0x2020570
GameCore::AI::Tactical & Instance::GetTacticalAI() {
    return *m_pkTacticalAI;
}

// Linux XP2 RVA 0x208ea40
const GameCore::Player::WMDs & Instance::GetWMDs() const {
    return *m_pkWMDs;
}

// Linux XP2 RVA 0x20f31f0
const GameCore::AI::BehaviorTree::Manager & Instance::GetBehaviorTreeManager() const {
    return *behavior_trees;
}

// Linux XP2 RVA 0x21269d0
const GameCore::AI::InfluenceMap& Instance::GetInfluenceMap() const {
    return *influence_map;
}

// Linux XP2 RVA 0x2421ef0
GameCore::Player::WMDs & Instance::EditWMDs() {
    return *m_pkWMDs;
}

// Linux XP2 RVA 0x24245b0
Heroes& Instance::EditHeroes() {
    if (!m_pkHeroes) throw std::logic_error("missing player heroes component");
    return *m_pkHeroes;
}

// Linux XP2 RVA 0x265a690
const Heroes& Instance::GetHeroes() const {
    if (!m_pkHeroes) throw std::logic_error("missing player heroes component");
    return *m_pkHeroes;
}

// Linux XP2 RVA 0x2b30cd0
void Instance::InitializeAiSystems() {
    /* XP2 assembly
    0x2b30cd0: push   rbx
    0x2b30cd1: mov    rbx,rdi
    0x2b30cd4: call   1f14190 <GameCore::AI::GlobalAi::IsInstanced()@plt>
    0x2b30cd9: test   al,al
    0x2b30cdb: je     2b30ddd
    0x2b30ce1: call   1f5c540 <GameCore::AI::GlobalAi::Get()@plt>
    0x2b30ce6: mov    rdi,rax
    0x2b30ce9: call   1eb0d80 <GameCore::AI::GlobalAi::IsInitialized() const@plt>
    0x2b30cee: test   al,al
    0x2b30cf0: je     2b30ddd
    0x2b30cf6: mov    rdi,QWORD PTR [rbx+0x6b8]
    0x2b30cfd: mov    rsi,rbx
    0x2b30d00: call   1ef3fe0 <GameCore::AI::Control::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d05: mov    rdi,QWORD PTR [rbx+0x6a8]
    0x2b30d0c: mov    rsi,rbx
    0x2b30d0f: call   1e19310 <GameCore::AI::Planning::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d14: mov    rdi,QWORD PTR [rbx+0x6c0]
    0x2b30d1b: mov    rsi,rbx
    0x2b30d1e: call   1f90ad0 <GameCore::AI::InfluenceMap::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d23: mov    rdi,QWORD PTR [rbx+0x658]
    0x2b30d2a: mov    rsi,rbx
    0x2b30d2d: call   1f59e30 <GameCore::AI::CityManager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d32: mov    rdi,QWORD PTR [rbx+0x660]
    0x2b30d39: mov    rsi,rbx
    0x2b30d3c: call   1e9e270 <GameCore::AI::CultureAi::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d41: mov    rdi,QWORD PTR [rbx+0x668]
    0x2b30d48: mov    rsi,rbx
    0x2b30d4b: call   1eb1690 <GameCore::AI::Diplomatic::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d50: mov    rdi,QWORD PTR [rbx+0x670]
    0x2b30d57: mov    rsi,rbx
    0x2b30d5a: call   1f18260 <GameCore::AI::Economic::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d5f: mov    rdi,rbx
    0x2b30d62: call   1e8f930 <GameCore::AI::Governors::Edit(GameCore::Player::IInstance*)@plt>
    0x2b30d67: mov    rcx,QWORD PTR [rax]
    0x2b30d6a: mov    rdi,rax
    0x2b30d6d: mov    rsi,rbx
    0x2b30d70: call   QWORD PTR [rcx+0x10]
    0x2b30d73: mov    rdi,QWORD PTR [rbx+0x678]
    0x2b30d7a: mov    rsi,rbx
    0x2b30d7d: call   1f5f170 <GameCore::AI::GrandStrategic::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d82: mov    rdi,QWORD PTR [rbx+0x680]
    0x2b30d89: mov    rsi,rbx
    0x2b30d8c: call   1e69300 <GameCore::AI::Homeland::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30d91: mov    rdi,QWORD PTR [rbx+0x688]
    0x2b30d98: mov    rsi,rbx
    0x2b30d9b: call   1f86c30 <GameCore::AI::Military::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30da0: mov    rdi,QWORD PTR [rbx+0x690]
    0x2b30da7: mov    rsi,rbx
    0x2b30daa: call   1ec4660 <GameCore::AI::Research::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30daf: mov    rdi,QWORD PTR [rbx+0x698]
    0x2b30db6: mov    rsi,rbx
    0x2b30db9: call   1e12120 <GameCore::AI::Tactical::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30dbe: mov    rdi,QWORD PTR [rbx+0x6a0]
    0x2b30dc5: mov    rsi,rbx
    0x2b30dc8: call   1e05460 <GameCore::AI::Targets::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30dcd: mov    rdi,QWORD PTR [rbx+0x6b0]
    0x2b30dd4: mov    rsi,rbx
    0x2b30dd7: pop    rbx
    0x2b30dd8: jmp    1ec92f0 <GameCore::AI::BehaviorTree::Manager::Initialize(GameCore::Player::Instance*)@plt>
    0x2b30ddd: pop    rbx
    0x2b30dde: ret
    */
    if (!AI::GlobalAi::IsInstanced() || !AI::GlobalAi::Get().IsInitialized()) return;
    // Standalone component tests can borrow another game's definition context.
    // Only publish the complete service set for the active player storage.
    const auto* context = Context::Globals::GetContext();
    const bool activePlayer = owned_ai_systems && context && &context->GetStream().game == game;
    const bool activeSystems = activePlayer && ai_control && ai_control->IsInitialized();
    if (activePlayer) {
        const auto& slot = game->config.GetPlayerConfiguration(GetID());
        if (!slot.IsHuman() && (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
                                 IsFreeCities(game->config)))
            BindAiSystems();
    }
    auto* cities = GetCityManager();
    const bool targetAI = external_targets && cities && cities->district_strength && districts &&
                          districts->sites && game && game->map_instance && game->visibility;
    const bool startCities = cities && roster && !cities->IsInitialized();
    bool unitAI = false;
    if (game && ai_control && (unit_planning || influence_map || startCities || grand_strategic_ai ||
                               m_pkHomelandAI || m_pkTacticalAI || targetAI || behavior_trees)) {
        const auto& slot = game->config.GetPlayerConfiguration(GetID());
        unitAI = !slot.IsHuman() && (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian ||
                                     IsFreeCities(game->config));
        if (unitAI) {
            if (!player_signals) player_signals = std::make_unique<Player::Signals>();
            auto& control = GetAiControlManager();
            if (control.owner && control.owner != this) throw std::logic_error("foreign AI control manager");
            if (!control.IsInitialized()) control.Initialize(this);
            if (unit_planning) EditUnitPlanning().Initialize(this);
            if (influence_map && !influence_map->boundTo(*this)) {
                influence_map->Initialize(this);
                if (targetAI && external_targets->relations && game->map)
                    influence_map->bindGeneration(*districts->sites, *external_targets->relations, cities->district_strength);
            }
            if (startCities) cities->Initialize(this);
        }
    }
    if (culture_ai && game && !culture_ai->boundTo(*this)) {
        const auto& slot = game->config.GetPlayerConfiguration(GetID());
        if (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian || IsFreeCities(game->config))
            GetCultureAI().Initialize(this);
    }
    if (m_pkDiplomaticAi && game && (!activeSystems || m_pkDiplomaticAi->GetPlayer() != this)) {
        const auto& slot = game->config.GetPlayerConfiguration(GetID());
        if (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian || IsFreeCities(game->config))
            GetDiplomaticAI().Initialize(this);
    }
    // Economic is stored with the city pool here, but has its own startup and
    // player listeners. A roster or city control manager may arrive later.
    if (cities && game && !game->config.GetPlayerConfiguration(GetID()).IsHuman())
        GetEconomicAI().Initialize(this);
    // 0x2b30d62 accesses the AI component after Economic, before GrandStrategic.
    if (game) AI::Governors::Attach(*this);
    if (unitAI && grand_strategic_ai && !grand_strategic_ai->boundTo(*this) &&
        Context::Globals::GetContext() && Context::Globals::GetDefinitions())
        GetGrandStrategicAI().Initialize(this);
    if (unitAI && m_pkHomelandAI) GetHomelandAI().Initialize(this);
    if (military_ai && (!activeSystems || !military_ai->boundTo(*this))) GetMilitaryAI().Initialize(this);
    if (research_ai && game) {
        const auto& slot = game->config.GetPlayerConfiguration(GetID());
        if (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian || IsFreeCities(game->config))
            GetResearchAI().Initialize(this);
    }
    if (unitAI && m_pkTacticalAI) GetTacticalAI().Initialize(this);
    // 0x2b30dc8 follows Tactical even for players with no tactical services.
    // The host supplies the same district world and strength inputs as CityBuild.
    if (targetAI && !external_targets->IsInitialized()) {
        const auto& slot = game->config.GetPlayerConfiguration(GetID());
        if (slot.IsMinor() || slot.level == Simulation::Initialization::barbarian || IsFreeCities(game->config)) {
            if (!player_signals) player_signals = std::make_unique<Player::Signals>();
            if (!external_targets->Initialize(this, *districts->sites, *cities->district_strength))
                throw std::logic_error("invalid NPC target world");
        }
    }
    // 0x2b30dd8 tail-calls tree initialization after the military and target listeners.
    if (unitAI && behavior_trees && (!activeSystems || behavior_trees->GetOwner() != this))
        GetBehaviorTreeManager().Initialize(this);
}

// Linux XP2 RVA 0x2b32ae0
GameCore::AI::Espionage & Instance::GetEspionageAI() {
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    return manager.GetEspionageAi(PlayerTypes{GetID()});
}

// Linux XP2 RVA 0x2b32b20
const GameCore::AI::Espionage & Instance::GetEspionageAI() const {
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetEspionageManager();
    return manager.GetEspionageAi(PlayerTypes{GetID()});
}

// Linux XP2 RVA 0x2b32b60
GameCore::AI::Religious & Instance::GetReligiousAI() {
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    return manager.GetReligiousAi(PlayerTypes{GetID()});
}

// Linux XP2 RVA 0x2b32ba0
const GameCore::AI::Religious & Instance::GetReligiousAI() const {
    auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetReligiousManager();
    return manager.GetReligiousAi(PlayerTypes{GetID()});
}

// Linux XP2 RVA 0x2cd3630
GameCore::Player::PlayerID Instance::GetComponentID() const {
    return {GameCore::PlayerTypes(id), 0, GameCore::Player::ComponentID::PLAYER};
}

} // namespace GameCore::Player

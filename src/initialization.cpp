#include "c6/initialization.hpp"
#include "c6/pillage.hpp"
#include "c6/message_stream.hpp"
#include "c6/property_stream.hpp"
#include "c6/cleanup_orders.hpp"
#include "c6/player_events.hpp"
#include "c6/player_stream.hpp"
#include "c6/game_instance.hpp"
#include "c6/map_generation.hpp"
#include "c6/map_instance.hpp"
#include "c6/city_commands.hpp"
#include "c6/production.hpp"
#include "c6/unit_commands.hpp"
#include "c6/messages.hpp"
#include "c6/unit_operations.hpp"
#include "c6/calendar.hpp"
#include "c6/capabilities.hpp"
#include "c6/victory.hpp"
#include "c6/discovery.hpp"
#include "c6/contact.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>
#include <codecvt>
#include <locale>
#include <stdexcept>
#include <sstream>
#include <utility>

namespace c6::initialization {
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

// Linux XP2 RVA 0x28ead70
Slot::Slot() = default;

Slot::Slot(Id status, Hash civilization, Hash leader, Hash level, Id team, Hash handicap,
           Hash era, bool alive, PlotCoord position) : Slot() {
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
Slot& Slot::operator=(const Slot& other) {
    EditValues() = other.GetValues();
    return *this;
}

// The parent owns one typed store per player key. Return its live slot so
// repeated initialization reuses any values already entered for that key.
// Linux XP2 RVA 0x28ead90
Slot& Slot::Initialize(Configuration& parent, Id id) {
    auto& players = parent.EditRootValues().players;
    const Hash key = static_cast<Hash>(id);
    Slot& slot = key < players.size() ? players[key] : parent.fallback;
    slot.id_ = id;
    return slot;
}

// Linux XP2 RVA 0x263d860
Id Slot::GetID() const noexcept { return id_; }

// Linux XP2 RVA 0x29fbd40
const SlotValues& Slot::GetValues() const noexcept { return *this; }

// Linux XP2 RVA 0x29fbd30
SlotValues& Slot::EditValues() noexcept { return *this; }

// Linux XP2 RVA 0x28eb040
Hash Slot::GetCivilizationTypeID() const noexcept { return civilization; }

// Linux XP2 RVA 0x28eb070
const char* Slot::GetCivilizationTypeName(bool unresolved) const noexcept {
    return type_name(civilization_name, unresolved);
}

// Linux XP2 RVA 0x28eb1d0
std::string_view Slot::GetCivilizationDescription() const noexcept { return description; }

// Linux XP2 RVA 0x28eb220
std::string_view Slot::GetCivilizationShortDescription() const noexcept { return short_description; }

// Linux XP2 RVA 0x28eb2c0
Hash Slot::GetCivilizationLevelTypeID() const noexcept { return level; }

// Linux XP2 RVA 0x28eb710
Hash Slot::GetLeaderTypeID() const noexcept { return leader; }

// Linux XP2 RVA 0x28eb740
const char* Slot::GetLeaderTypeName(bool unresolved) const noexcept {
    return type_name(leader_name, unresolved);
}

// Linux XP2 RVA 0x28ebc70
std::string_view Slot::GetLeaderName() const noexcept {
    if (display_name.empty()) return GetCivilizationShortDescription();
    return display_name;
}

// Linux XP2 RVA 0x28ebcb0
Hash Slot::GetLeaderRandomPoolID() const noexcept { return leader_pool; }

// Linux XP2 RVA 0x28ebd50
std::string_view Slot::GetNickName() const noexcept { return nickname; }

// Linux XP2 RVA 0x28ebe00
std::string_view Slot::GetSlotName() const noexcept {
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
std::string_view Slot::GetPlayerName(const Configuration& config) const noexcept {
    switch (GetSlotStatus()) {
    case 1: case 5: return GetLeaderName();
    case 3: return config.IsAnyMultiplayer() ? GetNickName() : GetLeaderName();
    default: return GetSlotName();
    }
}

// Linux XP2 RVA 0x28ebf10
Hash Slot::GetAgendaTypeID() const noexcept { return agenda; }

// Linux XP2 RVA 0x28ebff0
Hash Slot::GetHandicapTypeID() const noexcept { return handicap; }

// Linux XP2 RVA 0x28ec050
Hash Slot::GetStartingEraTypeID() const {
    if (!starting_era_name) return era;
    if (starting_era_name->empty()) return none;
    const Hash type = MakeHash(starting_era_name->c_str());
    if (type == 0x23e4013a) return none;
    return type == 0x45e1d15f ? 0 : type;
}

// Linux XP2 RVA 0x28ebe70
Id Slot::GetSlotStatus() const noexcept { return status; }

// Linux XP2 RVA 0x28ebea0
bool Slot::IsHumanRequired() const noexcept { return human_required; }

// Linux XP2 RVA 0x28ec130
PlotCoord Slot::GetStartingPosition() const noexcept { return position; }

// Linux XP2 RVA 0x28eb9d0
void Slot::SetColor(Hash value) noexcept { color = value; }

// Linux XP2 RVA 0x28ec2d0
void Slot::SetHidden(bool value) noexcept { hidden = value; }

// Linux XP2 RVA 0x28ec2f0
void Slot::SetAlive(bool value) noexcept { alive = value; }

// Linux XP2 RVA 0x28ec110
void Slot::SetHumanRequired(bool value) noexcept { human_required = value; }

// Linux XP2 RVA 0x28ec170
void Slot::SetStartingPosition(PlotCoord value) noexcept { position = value; }

// Linux XP2 RVA 0x28eb200
void Slot::SetCivilizationDescription(const char* text) { description = text ? text : ""; }

// Linux XP2 RVA 0x28eb250
void Slot::SetCivilizationShortDescription(const char* text) { short_description = text ? text : ""; }

// Linux XP2 RVA 0x28eb2a0
void Slot::SetCivilizationAdjective(const char* text) { civilization_adjective = text ? text : ""; }

// Linux XP2 RVA 0x28eb310
void Slot::SetCivilizationLevelTypeName(const char* name) {
    level_name = name ? name : "";
    level = level_name.empty() ? none : MakeHash(level_name.c_str());
}

// Linux XP2 RVA 0x28eb9f0
void Slot::SetAgendaTypeName(const char* name) {
    if (!name || !*name) {
        agenda_name = "";
        agenda = none;
    } else if (std::ranges::equal(std::string_view(name), std::string_view("UNDEFINED"),
                                  [](char a, char b) {
                                      return (a >= 'a' && a <= 'z' ? a - 'a' + 'A' : a) == b;
                                  })) {
        agenda_name.reset();
        agenda = 0;
    } else {
        agenda_name = name;
        agenda = MakeHash(agenda_name->c_str());
    }
}

// Linux XP2 RVA 0x28ebc50
void Slot::SetLeaderName(const char* text) { display_name = text ? text : ""; }

// Linux XP2 RVA 0x28ebae0
bool Slot::SetLeaderDefaults(const Configuration& config) {
    const Hash type = GetLeaderTypeID();
    if (missing(type)) {
        SetLeaderName(nullptr);
        SetAgendaTypeName(nullptr);
        return true;
    }
    const auto row = config.leader_display_names.find(type);
    if (row != config.leader_display_names.end() && display_name.empty())
        SetLeaderName(row->second.c_str());

    const char* name = GetLeaderTypeName(false);
    const auto& rows = config.historical_agendas;
    const auto match = name ? rows.find(name) : rows.end();
    SetAgendaTypeName(match == rows.end() ? nullptr : match->second.c_str());
    return true;
}

// Linux XP2 RVA 0x28e4460
Configuration::Configuration() { Initialize(); }

// Linux XP2 RVA 0x28e46d0
Configuration::~Configuration() = default;

namespace {
using Properties = plot_yield::PropertyMap;

Properties copy_properties(const Properties& source, unsigned depth = 0) {
    if (depth > 64) throw std::invalid_argument("configuration nesting");
    auto copy = source;
    for (auto& [key, value] : copy)
        if (value.entries) value.entries = std::make_shared<Properties>(copy_properties(*value.entries, depth + 1));
    return copy;
}

const plot_yield::Property* lookup(const Properties& values, const char* name) {
    const auto it = values.find(MakeHash(name));
    return it == values.end() ? nullptr : &it->second;
}

bool flag(const plot_yield::Property& v) {
    return bool(cleanup_orders::Property{v.type, v.bits, v.flags});
}

void decode_slot(Slot& slot, Properties values) {
    slot.EditValues() = SlotValues{};
    slot.color = 0;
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
        message_stream::Read(data, slot.position.x);
        message_stream::Read(data, slot.position.y);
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
void load_root(Configuration& config, Properties root) {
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
        auto child = root.extract(MakeHash(name.c_str()));
        if (child.empty()) decode_slot(slot, {});
        else {
            if (!child.mapped().AsMap()) throw std::invalid_argument("invalid player configuration");
            decode_slot(slot, std::move(*child.mapped().entries));
        }
    }
    config.EditGameValues() = game;
    config.EditRootValues().values = std::move(root);
}
} // namespace

// Linux XP2 RVA 0x28e5350
Configuration& Configuration::operator=(const plot_yield::PropertyMap& values) {
    AllocateMap();
    load_root(*this, copy_properties(values));
    Initialize();
    return *this;
}

// Linux XP2 RVA 0x28ec380
std::istream& operator>>(std::istream& in, Slot& slot) {
    Properties values;
    message_stream::ReadProperties(in, values);
    decode_slot(slot, std::move(values));
    return in;
}

// Linux XP2 RVA 0x28e5a10
std::istream& operator>>(std::istream& in, Configuration& config) {
    Id version;
    message_stream::Read(in, version);
    config.AllocateMap();
    Properties values;
    message_stream::ReadProperties(in, values);
    load_root(config, std::move(values));
    config.Initialize();
    Hash count;
    message_stream::Read(in, count);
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
void Configuration::bind_participants() {
    participant_slots_.clear();
    for (Id id : participants) participant_slots_.push_back(&slots.at(id));
}

Configuration::Configuration(const Configuration& other) : ConfigurationState(other) {
    AllocateMap();
    root_->values = copy_properties(other.root_->values);
    root_->map.Initialize(root_->values);
    InitializeGameVariants();
    bind_participants();
}

Configuration& Configuration::operator=(const Configuration& other) {
    if (this == &other) return *this;
    ConfigurationState::operator=(other);
    root_->values = copy_properties(other.root_->values);
    root_->map.Initialize(root_->values);
    bind_participants();
    return *this;
}

// Linux XP2 RVA 0x28e5390
void Configuration::AllocateMap() {
    if (!root_) root_.emplace(slots);
}

// Linux XP2 RVA 0x28e54d0
void Configuration::InitializeGameVariants() {
    auto& root = EditRootValues();
    if (!root.game) root.game = this;
}

// Linux XP2 RVA 0x28e4540
void Configuration::Initialize() {
    AllocateMap();
    for (Id id = 0; id < static_cast<Id>(slots.size()); ++id) Slot::Initialize(*this, id);
    Slot::Initialize(*this, -1);
    root_->map.Initialize(root_->values);
    UpdatePlayerLists();
    InitializeGameVariants();
}

// Linux XP2 RVA 0x263d8a0
ConfigurationRoot& Configuration::EditRootValues() noexcept { return *root_; }

// Linux XP2 RVA 0x29fbd50
GameValues& Configuration::EditGameValues() noexcept { return *root_->game; }

// Linux XP2 RVA 0x2792270
const std::vector<const Slot*>& Configuration::GetParticipants() const noexcept {
    return participant_slots_;
}

// Linux XP2 RVA 0x28e8990
const GameValues& Configuration::GetGameValues() const noexcept { return *root_->game; }

// Linux XP2 RVA 0x263da90
const PlayerSlots& Configuration::GetPlayers() const noexcept { return slots; }

// Linux XP2 RVA 0x263d830
PlayerSlots& Configuration::EditPlayers() noexcept { return slots; }

// Linux XP2 RVA 0x28e8a80
const MapConfiguration& Configuration::GetMapConfiguration() const noexcept { return root_->map; }

// Linux XP2 RVA 0x28eabf0
MapConfiguration& Configuration::EditMapConfiguration() noexcept { return root_->map; }

// Linux XP2 RVA 0x2003e70
const std::vector<Id>& Configuration::GetParticipantsIDs() const noexcept { return participants; }

// Linux XP2 RVA 0x28e47b0
Id Configuration::GetStoredStartTurn() const noexcept {
    return GetGameValues().resolved_start_turn.value_or(0);
}

// Linux XP2 RVA 0x28e47d0
Id Configuration::GetStoredStartYear() const noexcept { return GetGameValues().start_year.value_or(0); }

// Linux XP2 RVA 0x28e47f0
bool Configuration::HasStartYear() const noexcept { return GetGameValues().start_year.has_value(); }

// Linux XP2 RVA 0x28e4810
Hash Configuration::GetTurnLimitType() const noexcept { return GetGameValues().turn_limit; }

// Linux XP2 RVA 0x28e4830
Id Configuration::GetMaxTurns() const noexcept { return GetGameValues().max_turns; }

// Linux XP2 RVA 0x28e49a0
Hash Configuration::GetStartEra() const noexcept { return GetGameValues().start_era; }

// Linux XP2 RVA 0x28e4a20
Hash Configuration::GetSyncRandomSeed() const noexcept { return GetGameValues().sync_seed; }

// Linux XP2 RVA 0x28e4e30
Id Configuration::GetRealism() const noexcept { return GetGameValues().realism.value_or(2); }

// Linux XP2 RVA 0x28e4cb0
Hash Configuration::GetHandicapType() const noexcept { return GetGameValues().handicap; }

// Linux XP2 RVA 0x28e4960
Hash Configuration::GetGameSpeedType() const noexcept { return GetGameValues().speed; }

// Linux XP2 RVA 0x28e4980
Hash Configuration::GetCalendarType() const noexcept { return GetGameValues().calendar; }

// Linux XP2 RVA 0x28e4cd0
bool Configuration::IsQuickMovement() const noexcept { return GetGameValues().quick_movement; }

// Linux XP2 RVA 0x28e4d50
bool Configuration::IsSynchronousMultiplayer() const noexcept {
    return IsHotseat() || IsPlayByCloud();
}

// Linux XP2 RVA 0x28e5640
Configuration& EditInstance(Initializer& game) noexcept { return game.config; }

// Linux XP2 RVA 0x28e5630
const Configuration& GetInstance(const Initializer& game) noexcept { return game.config; }

// Linux XP2 RVA 0x28ec1a0
bool Slot::IsParticipant() const noexcept {
    return status == 1 || status == 3;
}

// Linux XP2 RVA 0x28ec1c0
bool Slot::IsPossibleParticipant() const noexcept {
    return status == 0 || status == 1 || status == 3 || status == 5;
}

// Linux XP2 RVA 0x28ec1e0
bool Slot::IsAvailable() const noexcept {
    return status == 0 || status == 5;
}

// Linux XP2 RVA 0x28ec220
bool Slot::IsObserver() const noexcept {
    return status == 4;
}

// Linux XP2 RVA 0x28ec200
bool Slot::IsInUse() const noexcept {
    return IsPossibleParticipant() || IsObserver();
}

// Linux XP2 RVA 0x28ec350
bool Slot::IsMinor() const noexcept {
    return level == religion::minor_level;
}

// Linux XP2 RVA 0x28ec230
bool Slot::IsHuman() const noexcept {
    return status == 3;
}

// Linux XP2 RVA 0x28eb9c0
bool Slot::IsMajor() const noexcept {
    return level == major;
}

// XP2 indexes the inline vector directly. The address for index 64
// coincides with the separately initialized configuration fallback.
// Linux XP2 RVA 0x29fbd20
Slot& Configuration::EditPlayerConfiguration(Hash index) {
    if (index == slots.size()) return fallback;
    return slots.at(index);
}

// Linux XP2 RVA 0x28e4e80
bool Configuration::IsWorldBuilderEditor() const noexcept {
    return world_builder;
}

// Linux XP2 RVA 0x28e5420
void Configuration::UpdatePlayerLists() {
    participants.clear();
    participant_slots_.clear();
    for (const auto& slot : slots) {
        if (!slot.IsParticipant()) continue;
        participants.push_back(slot.GetID());
        participant_slots_.push_back(&slot);
    }
}

// Linux XP2 RVA 0x28e4fa0
Id Configuration::GetFirstAvailablePlayer() const noexcept {
    for (Id id = 0; id < static_cast<Id>(slots.size()); ++id) {
        if (slots[id].IsAvailable()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x28e5010
Id Configuration::GetFirstNotInUsePlayer() const noexcept {
    for (Id id = 0; id < static_cast<Id>(slots.size()); ++id) {
        if (!slots[id].IsInUse()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x29f8530
Id Configuration::FindMatchingPlayer(const Slot& source) const {
    for (Id id : participants) {
        const Slot& slot = slots.at(id);
        if (slot.level == source.level && slot.civilization == source.civilization &&
            slot.leader == source.leader) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x28e48b0
bool Configuration::IsNetworkMultiplayer() const noexcept {
    return game_mode == 0xe75806e8 || game_mode == 0x0138409a ||
           game_mode == 0x07cd5e0a || game_mode == 0x453f23e2;
}

// Linux XP2 RVA 0x28e4870
Hash Configuration::GetTurnPhaseType() const noexcept {
    return IsNetworkMultiplayer() ? network_phase_type : TurnPhase::local;
}

// Linux XP2 RVA 0x28e4cf0
bool Configuration::IsAnyMultiplayer() const noexcept {
    return game_mode != 0xe9685ee7;
}

// Linux XP2 RVA 0x28e4d70
bool Configuration::IsHotseat() const noexcept {
    return game_mode == 0x0c67cee3;
}

// Linux XP2 RVA 0x2306b20
Hash StartEra::GetTypeHash() const { return type; }

// Linux XP2 RVA 0x2965070
const char* StartEra::GetEraType() const { return era_type.c_str(); }

// Linux XP2 RVA 0x28e5c80
Hash StartEra::GetEraTypeHash() const { return type; }

// Linux XP2 RVA 0x2b2c2d0
Id StartEra::GetFaith() const { return faith; }

// Linux XP2 RVA 0x2b2c2c0
Id StartEra::GetGold() const { return gold; }

// Linux XP2 RVA 0x2b2c610
Id StartEra::GetGrowthRate() const { return growth_rate; }

// Linux XP2 RVA 0x2b2c600
bool StartEra::IsIgnoreGoodyHutTurn() const { return ignore_goody_hut_turn; }

// Linux XP2 RVA 0x29d4480
bool StartEra::IsObsoleteReligion() const { return obsolete_religion; }

// Linux XP2 RVA 0x2b2c620
Id StartEra::GetProductionRate() const { return production_rate; }

// Linux XP2 RVA 0x2b2c5d0
Id StartEra::GetStartingAmenitiesCapital() const { return starting_amenities_capital; }

// Linux XP2 RVA 0x2b2c5e0
Id StartEra::GetStartingAmenitiesOtherCities() const { return starting_amenities_other_cities; }

// Linux XP2 RVA 0x2b2c5b0
Id StartEra::GetStartingHousingCapital() const { return starting_housing_capital; }

// Linux XP2 RVA 0x2b2c5c0
Id StartEra::GetStartingHousingOtherCities() const { return starting_housing_other_cities; }

// Linux XP2 RVA 0x2b2c390
Id StartEra::GetStartingMeleeStrengthMajor() const { return starting_melee_strength_major; }

// Linux XP2 RVA 0x2b2c450
Id StartEra::GetStartingMeleeStrengthMinor() const { return starting_melee_strength_minor; }

// Linux XP2 RVA 0x2b2c590
Id StartEra::GetStartingPopulationCapital() const { return starting_population_capital; }

// Linux XP2 RVA 0x2b2c5a0
Id StartEra::GetStartingPopulationOtherCities() const { return starting_population_other_cities; }

// Linux XP2 RVA 0x2b2c3a0
Id StartEra::GetStartingRangedStrengthMajor() const { return starting_ranged_strength_major; }

// Linux XP2 RVA 0x2b2c460
Id StartEra::GetStartingRangedStrengthMinor() const { return starting_ranged_strength_minor; }

// Linux XP2 RVA 0x2b2c5f0
Id StartEra::GetTiles() const { return tiles; }

// Linux XP2 RVA 0x2965080
Id StartEra::GetYear() const { return year; }

// Linux XP2 RVA 0x2b31550
bool Player::IsAI(const Configuration& config) const {
    return !config.GetPlayerConfiguration(id).IsHuman();
}

// Linux XP2 RVA 0x2b2c630
Id StartEra::GetDistrictProductionRate() const { return district_production_rate; }

// Linux XP2 RVA 0x2b2bf10
Id Initializer::GetDistrictProductionRate(const Configuration& config) {
    const Hash key = config.start_era;
    if (key >= config.eras.size() && !IsHash(key)) return 1;
    const Id index = find_index(config.eras, key);
    const Id row = find_index(config.start_eras, static_cast<Hash>(index));
    return row == -1 ? 1 : config.start_eras[row].GetDistrictProductionRate();
}

// Linux XP2 RVA 0x28e49c0
void Configuration::SetStartEra(Hash type) {
    const Id index = find_index(start_eras, type);
    if (index != -1) start_era = start_eras[index].GetTypeHash();
}

// Linux XP2 RVA 0x29f56d0
void Configuration::ValidateConfiguration() {
    if (start_era != none && find_index(start_eras, start_era) == -1) {
        SetStartEra(start_eras.empty() ? none : start_eras.front().type);
    }
}

// Linux XP2 RVA 0x29f55d0
Id Configuration::GetStartYear() const {
    if (HasStartYear()) return GetStoredStartYear();
    if (start_era != none) {
        for (const auto& row : start_eras) {
            if (row.GetEraTypeHash() == start_era) return row.GetYear();
        }
    }
    return -4000;
}

// Linux XP2 RVA 0x29f5680
Id Configuration::GetStartTurn() const {
    const Id year = GetStartYear();
    if (turn_from_date) return turn_from_date(GetCalendarType(), year, 0, GetGameSpeedType(), GetStartEra());
    return c6::GetTurnFromDate(*this, year, 0);
}

// Linux XP2 RVA 0x2661420
Id Configuration::CalculateMaxTurn() const noexcept {
    if (turn_limit == none || turn_limit == 0x809925de) return 0;
    if (turn_limit == 0x026a0850) return max_turns > 0 ? max_turns : 500;
    std::uint32_t total = 0;
    if (!speed_turns.empty()) {
        for (const auto& turns : speed_turns) total += turns.value_or(0);
    } else if (const Id index = find_index(game_speeds, speed); index != -1) {
        for (const auto& row : game_speeds[index].increments) total += row.turns;
    }
    return static_cast<Id>(total) > 0 ? static_cast<Id>(total) : 500;
}

// Linux XP2 RVA 0x290caf0
void Initializer::InitializeSyncRandomSeed(Random* stream, Id seed) noexcept {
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

// Linux XP2 RVA 0x26614e0
void Initializer::InitializeBaseComponents() {
    for (Hash i = 0; i < (components ? components->GetComponentCount() : effects.ComponentCount()); ++i) {
        if (components) components->EditComponentByIndex(i)->Initialize();
        else effects.Run(Step::initialize_component, static_cast<Id>(i));
    }
}

// Linux XP2 RVA 0x2d77d80
void Initializer::InitializeComponents() {
    InitializeBaseComponents();
    effects.Run(Step::register_xp2_commands);
    auto* city_registry = city_commands;
    if (!city_registry && components) city_registry = CityCommandRegistry::Edit(*components);
    if (city_registry) city_registry->RegisterXP2();
    auto* city_ops = city_operations;
    if (!city_ops && components) city_ops = CityOperationManager::Edit(*components);
    if (city_ops) {
        CityBuildOperation::RegisterBase(*city_ops);
        CityBuildOperation::RegisterXP2(*city_ops);
    }
    if (operations) {
        if (operation_worlds) operations->RegisterXP2(*operation_worlds);
        else operations->RegisterXP2();
    }
    if (commands) commands->RegisterXP2Upgrade();
}

// Linux XP2 RVA 0x2661530
bool Initializer::IsInitialized() const noexcept { return initialized; }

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
    if (state && state->map_initialized.signal) state->map_initialized.Unsubscribe();
    if (state || !signals) signals = make_signals();
    effects.Run(Step::create_signals);
    if (state) {
        state->effects = std::make_unique<modifiers::ModifierSystem>();
        game_effects = state->effects.get();
    } else effects.Run(Step::create_game_effects);
    effects.Run(Step::global_parameters);
    if (capability_manager) capability_manager->Initialize(config);
    else effects.Run(Step::capabilities);
    if (components) {
        components->rules->Initialize();
        auto* rules = diplomacy::DiplomacyRules::Get(*components->rules);
        auto* relations = diplomacy::DiplomaticRelations::Edit(*components);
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
            [state](map::Instance* map) { state->OnMapInitialized(map); });
    else effects.Run(Step::subscribe_map_initialized);
    effects.Run(Step::formation_movement);
    effects.Run(Step::trade_movement);
    effects.Run(Step::uninitialize_global_ai);
    if (effects.AIActive()) effects.Run(Step::initialize_global_ai);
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
    effects.Run(Step::game_summary);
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
    effects.Run(Step::analysis);
    if (effects.AIActive()) effects.Run(Step::ai_analyzers);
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
Player* Initializer::AllocateInstance(Id id) {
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
            for (const auto& row : manager->entries) attached.AddComponent(row.create());
        }
        if (!attached.GetAIComponentCount()) {
            for (const auto& row : manager->ai_entries) attached.AddAIComponent(row.create());
        }
    } else {
        effects.Run(Step::create_player_components, id);
    }
    return instance;
}

// Linux XP2 RVA 0x2b51180
Player* Initializer::ManagerInitializePlayer(const PlayerParameters& parameters) {
    const Id id = parameters.id;
    if (!IsPlayerManagerInitialized()) return nullptr;
    auto* player = AllocateInstance(id);
    if (player) {
        InitializePlayerInstance(parameters);
        InitializeLists();
        if (visibility) visibility->InitializePlayer(id);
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
std::vector<Id>& Initializer::EditTeamPlayers(Id team) {
    return lists.teams[team];
}

// Linux XP2 RVA 0x2b52940
const std::vector<Id>* Initializer::GetTeamPlayers(Id team) const {
    const auto& teams = GetTeamPlayersMap();
    const auto it = teams.find(team);
    return it == teams.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2b529b0
Id Initializer::GetListTeamID(const std::vector<Id>* members) const {
    return !members || members->empty() ? -1 : GetTeam(members->front());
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
        if (!(id == scratch_id ? scratch_player : players[id]).WasEverAlive()) continue;
        lists.ever_alive.push_back(id);
        if (slot.IsMajor()) {
            lists.ever_majors.push_back(id);
            if (const Id team = GetTeam(id); team != -1) EditTeamPlayers(team).push_back(id);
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
    if (auto* events = player.EditEvents()) events->local.era_changed.Emit(id, next);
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
    effects.Run(Step::wait_ai_jobs);
    for (Id id = 0; id < 64; ++id) {
        if (config.slots[id].IsParticipant() && processor.players[id].valid) {
            effects.Run(Step::player_signal, id);
        }
    }
    InitializeLists();
    InitializeLocalPlayer();
}

// Linux XP2 RVA 0x29f5830
void Initializer::InitializeAISystems() {
    effects.Run(Step::global_ai_systems);
    for (Id id : lists.alive) effects.Run(Step::ai_post_load, id);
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

// Linux XP2 RVA 0x2b30de0
void Player::InitializeAgenda(Id agenda) {
    const auto* rules = game ? game->agenda_rules : nullptr;
    if (!rules || !rules->ai_instanced || !rules->ai_initialized || !rules->notify) return;
    using enum PlayerPart;
    for (auto part : {city_manager, culture_ai, diplomatic, economic, grand_strategic,
                      homeland, military, research, tactical, behavior_trees}) {
        rules->notify(part, *this, agenda);
    }
}

// Linux XP2 RVA 0x2b31780
bool Player::IsAgendaAllowed(Id agenda) const {
    for (Id held : agendas) {
        if (held == -1) continue;
        if (!game || !game->agenda_rules) throw std::logic_error("missing agenda definitions");
        const auto& row = game->agenda_rules->agendas.at(held);
        for (Id other : row.first_exclusions) if (other != -1 && other == agenda) return false;
        for (Id other : row.second_exclusions) if (other != -1 && other == agenda) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b318a0
bool Player::AddAgenda(Id agenda, Id visibility) {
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

namespace {

auto first_agenda(world::EventChoices& choices, Id id) {
    return std::ranges::find(choices.weights, id, &world::WeightedIndex::index);
}

// Only integer inputs occur in the XP2 Q8 products here.
Id agenda_product(Id a, Id b) {
    return static_cast<Id>(static_cast<Hash>(a) * static_cast<Hash>(b) << 8);
}

bool apply_agenda_preferences(const AgendaRules& rules, const Player& player, Id leader,
                              const std::vector<Id>& used, world::EventChoices& pool,
                              world::EventChoices& guaranteed, std::vector<Id>& saved) {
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
    world::EventChoices pool;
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
        world::EventChoices guaranteed;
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
        const Id agenda = effects.HistoricalAgenda(id);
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

// Linux XP2 RVA 0x2d13500
bool StartPosInfo::operator==(const StartPosInfo& other) const noexcept {
    return type == other.type && index == other.index;
}

// Linux XP2 RVA 0x29fb750
const std::map<Id, StartPosInfo>& StartPositions::GetStartPositions() const {
    return game.starts.positions;
}

// Linux XP2 RVA 0x29fbe20
StartPosInfo StartPositions::Info(StartType type) {
    return {type, -1};
}

// Linux XP2 RVA 0x29fb850
StartPosInfo StartPositions::RandomMajor() {
    return Info(StartType::random_major);
}

// Linux XP2 RVA 0x29fb870
StartPosInfo StartPositions::RandomMinor() {
    return Info(StartType::random_minor);
}

// Linux XP2 RVA 0x2b35b50
StartPosInfo StartPositions::PlayerInfo(Id player) {
    return {StartType::player, player};
}

static Id start_index(const std::map<Hash, Id>& types, Hash key) {
    if (key >= types.size() && key <= 0x7ff) return -1;
    return find_index(types, key);
}

// Linux XP2 RVA 0x2d0f800
StartPosInfo StartPositions::Info(Leader leader) const {
    return {StartType::leader, start_index(game.config.leaders, leader.type)};
}

// Linux XP2 RVA 0x2d0f820
StartPosInfo StartPositions::Info(Civilization civ) const {
    return {StartType::civilization, start_index(game.config.civilizations, civ.type)};
}

// Linux XP2 RVA 0x29fb770
Id StartPositions::GetStartPositionCount(Leader leader) const {
    return game.starts.GetStartPositionCount(Info(leader));
}

// Linux XP2 RVA 0x29fb7a0
Id StartPositions::GetStartPositionByIndex(Id index, Leader leader) const {
    return game.starts.GetStartPositionByIndex(index, Info(leader));
}

// Linux XP2 RVA 0x29fb7e0
Id StartPositions::GetStartPositionCount(Civilization civ) const {
    return game.starts.GetStartPositionCount(Info(civ));
}

// Linux XP2 RVA 0x29fb810
Id StartPositions::GetStartPositionByIndex(Id index, Civilization civ) const {
    return game.starts.GetStartPositionByIndex(index, Info(civ));
}

// Linux XP2 RVA 0x2b32f20
void StartPositions::SetStartPosition(Id plot, Id player) {
    game.SetStartPosition(plot, PlayerInfo(player));
}

// Linux XP2 RVA 0x2d670f0
void StartPositions::SetStartPosition(Id plot, Leader leader) {
    game.SetStartPosition(plot, Info(leader));
}

// Linux XP2 RVA 0x2d67130
void StartPositions::SetStartPosition(Id plot, Civilization civ) {
    game.SetStartPosition(plot, Info(civ));
}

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
    if (previous.type == StartType::player) ClearPlayerStartPositionConfig(previous.index);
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
    if (entry.type == StartType::player) ClearPlayerStartPositionConfig(entry.index);
    entry = info;
    SetPlotStartPositionState(plot, true);
    if (info.type == StartType::player) SetPlayerStartPositionConfig(info.index, plot);
}

// Linux XP2 RVA 0x2b2c810
void Initializer::SetLocation(Id id, PlotCoord location) {
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    const auto configured = config.GetPlayerConfiguration(id).GetStartingPosition();
    if (configured != location) {
        if (!map) throw std::logic_error("setting a start position requires a map");
        if (location.IsValid()) {
            StartPositions{*this}.SetStartPosition(map->GetPlotIndex(location), id);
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
    const auto settler_type = static_cast<Id>(MakeHash("UNIT_SETTLER"));
    const StartPositions positions{*this};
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
            Id plot = choose(positions, StartPositions::Leader{slot.leader});
            if (plot == -1) {
                plot = choose(positions, StartPositions::Civilization{slot.civilization});
            }
            if (plot == -1) {
                if (slot.level == free_cities) continue;
                plot = choose(starts, slot.IsMajor() ? positions.RandomMajor() : positions.RandomMinor());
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
    Configuration source;
    map_files->read_players(source);
    auto remaining = static_cast<std::uint32_t>(config.city_state_count);
    for (Id id : source.participants) {
        if (!remaining) continue;
        const Slot& slot = source.slots.at(id);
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
                grants->occupants.AddLayer(0, *map);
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
                map_files->load_state(path);
            } else {
                effects.ReportError(Error::initialize_players, 0x5c1317d7);
            }
        }
    }
    if (success) {
        effects.Run(Step::load_gameplay_scripts);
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

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Configuration::Game::Instance
// XP2 pending 0x28e45f0
c6::initialization::Configuration::Configuration(c6::initialization::Configuration::MapType * pkVariants, bool bOwnsValues) {
    throw "TODO: reconstruct 0x28e45f0";
}
// XP2 pending 0x28e4750
const char * c6::initialization::Configuration::GetRuleSet() const {
    throw "TODO: reconstruct 0x28e4750";
}
// XP2 pending 0x28e4770
void c6::initialization::Configuration::SetRuleSet(const char * pszRuleset) {
    throw "TODO: reconstruct 0x28e4770";
}
// XP2 pending 0x28e4850
GameCore::TurnTimerTypes c6::initialization::Configuration::GetTurnTimerType() const {
    throw "TODO: reconstruct 0x28e4850";
}
// XP2 pending 0x28e4d20
bool c6::initialization::Configuration::IsLAN() const {
    throw "TODO: reconstruct 0x28e4d20";
}
// XP2 pending 0x28e4e60
GameCore::Configuration::GameModeTypes c6::initialization::Configuration::GetGameMode() const {
    throw "TODO: reconstruct 0x28e4e60";
}
// XP2 pending 0x2c7e600
const c6::initialization::Configuration::MapType & c6::initialization::Configuration::GetRootValues() const {
    throw "TODO: reconstruct 0x2c7e600";
}
// XP2 pending 0x28e4f50
uint c6::initialization::Configuration::GetAvailablePlayerCount() const {
    throw "TODO: reconstruct 0x28e4f50";
}
// XP2 pending 0x28e5080
uint c6::initialization::Configuration::GetInUsePlayerCount() const {
    throw "TODO: reconstruct 0x28e5080";
}
// XP2 pending 0x28e50d0
uint c6::initialization::Configuration::GetHumanPlayerCount() const {
    throw "TODO: reconstruct 0x28e50d0";
}
// XP2 pending 0x28e5120
uint c6::initialization::Configuration::GetAIPlayerCount() const {
    throw "TODO: reconstruct 0x28e5120";
}
// XP2 pending 0x28e51c0
uint c6::initialization::Configuration::GetObserverCount() const {
    throw "TODO: reconstruct 0x28e51c0";
}
// XP2 pending 0x28e5210
bool c6::initialization::Configuration::IsValidTeam(GameCore::TeamTypes eTeam) const {
    throw "TODO: reconstruct 0x28e5210";
}
// XP2 pending 0x28e5270
uint c6::initialization::Configuration::GetTeamPlayerCount(GameCore::TeamTypes eTeam) const {
    throw "TODO: reconstruct 0x28e5270";
}
// XP2 pending 0x28e52f0
Localization::String c6::initialization::Configuration::GetTeamName(GameCore::TeamTypes eTeam) const {
    throw "TODO: reconstruct 0x28e52f0";
}
// XP2 pending 0x28e4730
c6::initialization::Configuration::MapType * c6::initialization::Configuration::DisconnectValues() {
    throw "TODO: reconstruct 0x28e4730";
}
// XP2 pending 0x28e5650
std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > c6::initialization::Configuration::GetRequiredMods() const {
    throw "TODO: reconstruct 0x28e5650";
}
// XP2 pending 0x28e57e0
std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > c6::initialization::Configuration::GetEnabledMods() const {
    throw "TODO: reconstruct 0x28e57e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Configuration::Player::Instance
// XP2 pending 0x28eae80
void c6::initialization::Slot::UnInitialize() {
    throw "TODO: reconstruct 0x28eae80";
}
// XP2 pending 0x28eb2f0
const char * c6::initialization::Slot::GetCivilizationLevelTypeName() const {
    throw "TODO: reconstruct 0x28eb2f0";
}
// XP2 pending 0x28ebf40
const char * c6::initialization::Slot::GetAgendaTypeName() const {
    throw "TODO: reconstruct 0x28ebf40";
}
// XP2 pending 0x28ec020
GameCore::PlayerColorTypes c6::initialization::Slot::GetColor() const {
    throw "TODO: reconstruct 0x28ec020";
}
// XP2 pending 0x28ec0b0
const char * c6::initialization::Slot::GetStartingEraTypeName(bool bReturnUnresolvedTypes) const {
    throw "TODO: reconstruct 0x28ec0b0";
}
// XP2 pending 0x28ec240
bool c6::initialization::Slot::IsAI() const {
    throw "TODO: reconstruct 0x28ec240";
}
// XP2 pending 0x28ec250
bool c6::initialization::Slot::IsClosed() const {
    throw "TODO: reconstruct 0x28ec250";
}
// XP2 pending 0x28ec260
bool c6::initialization::Slot::IsLocked() const {
    throw "TODO: reconstruct 0x28ec260";
}
// XP2 pending 0x28ec280
void c6::initialization::Slot::SetLocked(bool bState) {
    throw "TODO: reconstruct 0x28ec280";
}
// XP2 pending 0x28ec310
bool c6::initialization::Slot::IsAlive() const {
    throw "TODO: reconstruct 0x28ec310";
}
// XP2 pending 0x28ec340
bool c6::initialization::Slot::IsBarbarian() const {
    throw "TODO: reconstruct 0x28ec340";
}
// XP2 pending 0x28ebf60
void c6::initialization::Slot::SetStartingEraTypeName(const char * pszTypeName) {
    throw "TODO: reconstruct 0x28ebf60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartEra
// XP2 pending 0x226edf0
c6::initialization::StartEra::StartEra() {
    throw "TODO: reconstruct 0x226edf0";
}
// XP2 pending 0x2280590
c6::initialization::StartEra::~StartEra() {
    throw "TODO: reconstruct 0x2280590";
}
// XP2 pending 0x22805c0
c6::initialization::StartEra::~StartEra() {
    throw "TODO: reconstruct 0x22805c0";
}
// XP2 pending 0x2291af0
int32 c6::initialization::StartEra::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2291af0";
}
// XP2 pending 0x226ee30
void c6::initialization::StartEra::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226ee30";
}
// XP2 pending 0x23065f0
void c6::initialization::StartEra::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x23065f0";
}
// XP2 pending 0x231e570
const char * c6::initialization::StartEra::GetTypeName() const {
    throw "TODO: reconstruct 0x231e570";
}
// XP2 pending 0x226ee40
void c6::initialization::StartEra::SetDistrictProductionRate(int32 districtProductionRate) {
    throw "TODO: reconstruct 0x226ee40";
}
// XP2 pending 0x22180c0
void c6::initialization::StartEra::SetEraType(const char * eraType) {
    throw "TODO: reconstruct 0x22180c0";
}
// XP2 pending 0x226ee50
void c6::initialization::StartEra::SetFaith(int32 faith) {
    throw "TODO: reconstruct 0x226ee50";
}
// XP2 pending 0x226ee60
void c6::initialization::StartEra::SetIsFirstTurnCivicChange(bool firstTurnCivicChange) {
    throw "TODO: reconstruct 0x226ee60";
}
// XP2 pending 0x226ee70
void c6::initialization::StartEra::SetGold(int32 gold) {
    throw "TODO: reconstruct 0x226ee70";
}
// XP2 pending 0x226ee80
void c6::initialization::StartEra::SetGrowthRate(int32 growthRate) {
    throw "TODO: reconstruct 0x226ee80";
}
// XP2 pending 0x226ee90
void c6::initialization::StartEra::SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn) {
    throw "TODO: reconstruct 0x226ee90";
}
// XP2 pending 0x226eea0
void c6::initialization::StartEra::SetIsObsoleteReligion(bool obsoleteReligion) {
    throw "TODO: reconstruct 0x226eea0";
}
// XP2 pending 0x226eeb0
void c6::initialization::StartEra::SetProductionRate(int32 productionRate) {
    throw "TODO: reconstruct 0x226eeb0";
}
// XP2 pending 0x226eec0
void c6::initialization::StartEra::SetStartingAmenitiesCapital(int32 startingAmenitiesCapital) {
    throw "TODO: reconstruct 0x226eec0";
}
// XP2 pending 0x226eed0
void c6::initialization::StartEra::SetStartingAmenitiesOtherCities(int32 startingAmenitiesOtherCities) {
    throw "TODO: reconstruct 0x226eed0";
}
// XP2 pending 0x226eee0
void c6::initialization::StartEra::SetStartingHousingCapital(int32 startingHousingCapital) {
    throw "TODO: reconstruct 0x226eee0";
}
// XP2 pending 0x226eef0
void c6::initialization::StartEra::SetStartingHousingOtherCities(int32 startingHousingOtherCities) {
    throw "TODO: reconstruct 0x226eef0";
}
// XP2 pending 0x226ef00
void c6::initialization::StartEra::SetStartingMeleeStrengthMajor(int32 startingMeleeStrengthMajor) {
    throw "TODO: reconstruct 0x226ef00";
}
// XP2 pending 0x226ef10
void c6::initialization::StartEra::SetStartingMeleeStrengthMinor(int32 startingMeleeStrengthMinor) {
    throw "TODO: reconstruct 0x226ef10";
}
// XP2 pending 0x226ef20
void c6::initialization::StartEra::SetStartingPopulationCapital(int32 startingPopulationCapital) {
    throw "TODO: reconstruct 0x226ef20";
}
// XP2 pending 0x226ef30
void c6::initialization::StartEra::SetStartingPopulationOtherCities(int32 startingPopulationOtherCities) {
    throw "TODO: reconstruct 0x226ef30";
}
// XP2 pending 0x226ef40
void c6::initialization::StartEra::SetStartingRangedStrengthMajor(int32 startingRangedStrengthMajor) {
    throw "TODO: reconstruct 0x226ef40";
}
// XP2 pending 0x226ef50
void c6::initialization::StartEra::SetStartingRangedStrengthMinor(int32 startingRangedStrengthMinor) {
    throw "TODO: reconstruct 0x226ef50";
}
// XP2 pending 0x226ef60
void c6::initialization::StartEra::SetTiles(int32 tiles) {
    throw "TODO: reconstruct 0x226ef60";
}
// XP2 pending 0x226ef70
void c6::initialization::StartEra::SetYear(int32 year) {
    throw "TODO: reconstruct 0x226ef70";
}
// XP2 pending 0x23210e0
void c6::initialization::StartEra::SetEraReference(const GameCore::Definition::Era * eraReference) {
    throw "TODO: reconstruct 0x23210e0";
}
// XP2 pending 0x231e540
void c6::initialization::StartEra::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231e540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Instance
// XP2 pending 0x2b2f4a0
c6::initialization::Player::~Player() {
    throw "TODO: reconstruct 0x2b2f4a0";
}
// XP2 pending 0x2cd3630
GameCore::Player::PlayerID c6::initialization::Player::GetComponentID() const {
    throw "TODO: reconstruct 0x2cd3630";
}
// XP2 pending 0x2b31a90
const char * c6::initialization::Player::GetName() const {
    throw "TODO: reconstruct 0x2b31a90";
}
// XP2 pending 0x2b31ab0
const char * c6::initialization::Player::GetCivilizationDescription() const {
    throw "TODO: reconstruct 0x2b31ab0";
}
// XP2 pending 0x2974bb0
GameCore::Player::NameManager & c6::initialization::Player::EditNameManager() {
    throw "TODO: reconstruct 0x2974bb0";
}
// XP2 pending 0x27a30a0
const GameCore::Player::NameManager & c6::initialization::Player::GetNameManager() const {
    throw "TODO: reconstruct 0x27a30a0";
}
// XP2 pending 0x2421ef0
GameCore::Player::WMDs & c6::initialization::Player::EditWMDs() {
    throw "TODO: reconstruct 0x2421ef0";
}
// XP2 pending 0x208ea40
const GameCore::Player::WMDs & c6::initialization::Player::GetWMDs() const {
    throw "TODO: reconstruct 0x208ea40";
}
// XP2 pending 0x24245b0
GameCore::Player::Heroes & c6::initialization::Player::EditHeroes() {
    throw "TODO: reconstruct 0x24245b0";
}
// XP2 pending 0x265a690
const GameCore::Player::Heroes & c6::initialization::Player::GetHeroes() const {
    throw "TODO: reconstruct 0x265a690";
}
// XP2 pending 0x1fd02a0
GameCore::Player::Signals & c6::initialization::Player::GetSignals() {
    throw "TODO: reconstruct 0x1fd02a0";
}
// XP2 pending 0x2b312f0
bool c6::initialization::Player::RestoreVisualState() {
    throw "TODO: reconstruct 0x2b312f0";
}
// XP2 pending 0x2b31410
bool c6::initialization::Player::RestoreVisibility() {
    throw "TODO: reconstruct 0x2b31410";
}
// XP2 pending 0x1fceb10
GameCore::AI::CultureAi & c6::initialization::Player::GetCultureAI() {
    throw "TODO: reconstruct 0x1fceb10";
}
// XP2 pending 0x2020280
GameCore::AI::Diplomatic & c6::initialization::Player::GetDiplomaticAI() {
    throw "TODO: reconstruct 0x2020280";
}
// XP2 pending 0x1fe50a0
GameCore::AI::Economic & c6::initialization::Player::GetEconomicAI() {
    throw "TODO: reconstruct 0x1fe50a0";
}
// XP2 pending 0x2b32ae0
GameCore::AI::Espionage & c6::initialization::Player::GetEspionageAI() {
    throw "TODO: reconstruct 0x2b32ae0";
}
// XP2 pending 0x1fcc8d0
GameCore::AI::GrandStrategic & c6::initialization::Player::GetGrandStrategicAI() {
    throw "TODO: reconstruct 0x1fcc8d0";
}
// XP2 pending 0x20204a0
GameCore::AI::Homeland & c6::initialization::Player::GetHomelandAI() {
    throw "TODO: reconstruct 0x20204a0";
}
// XP2 pending 0x1fcce80
GameCore::AI::Military & c6::initialization::Player::GetMilitaryAI() {
    throw "TODO: reconstruct 0x1fcce80";
}
// XP2 pending 0x2b32b60
GameCore::AI::Religious & c6::initialization::Player::GetReligiousAI() {
    throw "TODO: reconstruct 0x2b32b60";
}
// XP2 pending 0x1fcebf0
GameCore::AI::Research & c6::initialization::Player::GetResearchAI() {
    throw "TODO: reconstruct 0x1fcebf0";
}
// XP2 pending 0x2020570
GameCore::AI::Tactical & c6::initialization::Player::GetTacticalAI() {
    throw "TODO: reconstruct 0x2020570";
}
// XP2 pending 0x1fccde0
GameCore::AI::BehaviorTree::Manager & c6::initialization::Player::GetBehaviorTreeManager() {
    throw "TODO: reconstruct 0x1fccde0";
}
// XP2 pending 0x1fcca90
GameCore::AI::Control::Manager & c6::initialization::Player::GetAiControlManager() {
    throw "TODO: reconstruct 0x1fcca90";
}
// XP2 pending 0x2020230
GameCore::AI::Planning::Manager & c6::initialization::Player::EditUnitPlanning() {
    throw "TODO: reconstruct 0x2020230";
}
// XP2 pending 0x1fe58f0
const GameCore::AI::Control::Manager & c6::initialization::Player::GetAiControlManager() const {
    throw "TODO: reconstruct 0x1fe58f0";
}
// XP2 pending 0x20f31f0
const GameCore::AI::BehaviorTree::Manager & c6::initialization::Player::GetBehaviorTreeManager() const {
    throw "TODO: reconstruct 0x20f31f0";
}
// XP2 pending 0x1fe2580
const GameCore::AI::CultureAi & c6::initialization::Player::GetCultureAI() const {
    throw "TODO: reconstruct 0x1fe2580";
}
// XP2 pending 0x1fe5110
const GameCore::AI::Diplomatic & c6::initialization::Player::GetDiplomaticAI() const {
    throw "TODO: reconstruct 0x1fe5110";
}
// XP2 pending 0x208ea90
const GameCore::AI::Economic & c6::initialization::Player::GetEconomicAI() const {
    throw "TODO: reconstruct 0x208ea90";
}
// XP2 pending 0x2b32b20
const GameCore::AI::Espionage & c6::initialization::Player::GetEspionageAI() const {
    throw "TODO: reconstruct 0x2b32b20";
}
// XP2 pending 0x1fe23c0
const GameCore::AI::GrandStrategic & c6::initialization::Player::GetGrandStrategicAI() const {
    throw "TODO: reconstruct 0x1fe23c0";
}
// XP2 pending 0x1fe2640
const GameCore::AI::Military & c6::initialization::Player::GetMilitaryAI() const {
    throw "TODO: reconstruct 0x1fe2640";
}
// XP2 pending 0x2b32ba0
const GameCore::AI::Religious & c6::initialization::Player::GetReligiousAI() const {
    throw "TODO: reconstruct 0x2b32ba0";
}
// XP2 pending 0x1fe2560
const GameCore::AI::Research & c6::initialization::Player::GetResearchAI() const {
    throw "TODO: reconstruct 0x1fe2560";
}
// XP2 pending 0x21269d0
const GameCore::AI::InfluenceMap & c6::initialization::Player::GetInfluenceMap() const {
    throw "TODO: reconstruct 0x21269d0";
}
// XP2 pending 0x1fcd150
const GameCore::AI::Targets & c6::initialization::Player::GetTargets() const {
    throw "TODO: reconstruct 0x1fcd150";
}
// XP2 pending 0x2b30cd0
void c6::initialization::Player::InitializeAiSystems() {
    throw "TODO: reconstruct 0x2b30cd0";
}
#endif // XP2 scaffold

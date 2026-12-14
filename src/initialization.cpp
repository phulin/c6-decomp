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
    /* XP2 assembly
    0x28e45f0: push   rbp
    0x28e45f1: push   r15
    0x28e45f3: push   r14
    0x28e45f5: push   r13
    0x28e45f7: push   r12
    0x28e45f9: push   rbx
    0x28e45fa: push   rax
    0x28e45fb: mov    r12d,edx
    0x28e45fe: mov    r13,rsi
    0x28e4601: mov    rbx,rdi
    0x28e4604: call   1f18200 <Data::TypedVariantManager::TypedVariantManager()@plt>
    0x28e4609: lea    rbp,[rbx+0x90]
    0x28e4610: mov    rdi,rbp
    0x28e4613: call   1ee4bc0 <eastl::fixed_vector<GameCore::Configuration::Player::Instance, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x28e4618: lea    rdi,[rbx+0x8b8]
    0x28e461f: mov    QWORD PTR [rsp],rbp
    0x28e4623: call   1e7bf00 <GameCore::Configuration::Player::Instance::Instance()@plt>
    0x28e4628: lea    r15,[rbx+0x8d8]
    0x28e462f: mov    rdi,r15
    0x28e4632: call   1e2d780 <eastl::fixed_vector<GameCore::PlayerTypes, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x28e4637: lea    rbp,[rbx+0xa00]
    0x28e463e: mov    rdi,rbp
    0x28e4641: call   1ed2b20 <eastl::fixed_vector<GameCore::Configuration::Player::Instance const*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x28e4646: lea    rdi,[rbx+0xc28]
    0x28e464d: call   1ef53b0 <GameCore::Configuration::Map::Instance::Instance()@plt>
    0x28e4652: lea    r14,[rbx+0xc38]
    0x28e4659: mov    rdi,r14
    0x28e465c: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x28e4661: mov    QWORD PTR [rbx+0x80],r13
    0x28e4668: mov    BYTE PTR [rbx+0xc90],r12b
    0x28e466f: mov    rdi,rbx
    0x28e4672: call   1e7fd40 <GameCore::Configuration::Game::Instance::Initialize()@plt>
    0x28e4677: add    rsp,0x8
    0x28e467b: pop    rbx
    0x28e467c: pop    r12
    0x28e467e: pop    r13
    0x28e4680: pop    r14
    0x28e4682: pop    r15
    0x28e4684: pop    rbp
    0x28e4685: ret
    0x28e4686: mov    r12,rax
    0x28e4689: mov    rdi,r14
    0x28e468c: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x28e4691: jmp    28e46a0
    0x28e4693: mov    r12,rax
    0x28e4696: jmp    28e46a8
    0x28e4698: mov    r12,rax
    0x28e469b: jmp    28e46be
    0x28e469d: mov    r12,rax
    0x28e46a0: mov    rdi,rbp
    0x28e46a3: call   1e680d0 <eastl::vector<GameCore::Configuration::Player::Instance const*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x28e46a8: mov    rdi,r15
    0x28e46ab: call   1ee08f0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 64ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x28e46b0: jmp    28e46b5
    0x28e46b2: mov    r12,rax
    0x28e46b5: mov    rdi,QWORD PTR [rsp]
    0x28e46b9: call   1e5e600 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x28e46be: mov    rdi,rbx
    0x28e46c1: call   1fb8ed8 <Data::VariantManager::~VariantManager()@plt>
    0x28e46c6: mov    rdi,r12
    0x28e46c9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28e45f0";
}
// XP2 pending 0x28e4750
const char * c6::initialization::Configuration::GetRuleSet() const {
    /* XP2 assembly
    0x28e4750: push   rax
    0x28e4751: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4758: mov    rax,QWORD PTR [rdi]
    0x28e475b: mov    rcx,QWORD PTR [rip+0x122a46e]        # 3b0ebd0 <GameCore::Configuration::Game::Key_RuleSet-0xf4ff8>
    0x28e4762: mov    esi,DWORD PTR [rcx]
    0x28e4764: call   QWORD PTR [rax+0x70]
    0x28e4767: mov    rdi,rax
    0x28e476a: pop    rax
    0x28e476b: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    throw "TODO: reconstruct 0x28e4750";
}
// XP2 pending 0x28e4770
void c6::initialization::Configuration::SetRuleSet(const char * pszRuleset) {
    /* XP2 assembly
    0x28e4770: mov    rax,rsi
    0x28e4773: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e477a: test   rax,rax
    0x28e477d: je     28e4797
    0x28e477f: mov    rcx,QWORD PTR [rdi]
    0x28e4782: mov    rcx,QWORD PTR [rcx+0xb8]
    0x28e4789: mov    rdx,QWORD PTR [rip+0x122a440]        # 3b0ebd0 <GameCore::Configuration::Game::Key_RuleSet-0xf4ff8>
    0x28e4790: mov    esi,DWORD PTR [rdx]
    0x28e4792: mov    rdx,rax
    0x28e4795: jmp    rcx
    0x28e4797: mov    rax,QWORD PTR [rdi]
    0x28e479a: mov    rax,QWORD PTR [rax+0x148]
    0x28e47a1: mov    rcx,QWORD PTR [rip+0x122a428]        # 3b0ebd0 <GameCore::Configuration::Game::Key_RuleSet-0xf4ff8>
    0x28e47a8: mov    esi,DWORD PTR [rcx]
    0x28e47aa: jmp    rax
    */
    throw "TODO: reconstruct 0x28e4770";
}
// XP2 pending 0x28e4850
GameCore::TurnTimerTypes c6::initialization::Configuration::GetTurnTimerType() const {
    /* XP2 assembly
    0x28e4850: push   rax
    0x28e4851: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4858: mov    rax,QWORD PTR [rdi]
    0x28e485b: mov    rcx,QWORD PTR [rip+0x123191e]        # 3b16180 <GameCore::Configuration::Game::Key_TurnTimerType-0xeda5c>
    0x28e4862: mov    esi,DWORD PTR [rcx]
    0x28e4864: call   QWORD PTR [rax+0x70]
    0x28e4867: mov    rdi,rax
    0x28e486a: pop    rax
    0x28e486b: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    */
    throw "TODO: reconstruct 0x28e4850";
}
// XP2 pending 0x28e4d20
bool c6::initialization::Configuration::IsLAN() const {
    /* XP2 assembly
    0x28e4d20: push   rax
    0x28e4d21: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4d28: mov    rax,QWORD PTR [rdi]
    0x28e4d2b: mov    rcx,QWORD PTR [rip+0x1239e06]        # 3b1eb38 <GameCore::Configuration::Game::Key_GameMode-0xe50c8>
    0x28e4d32: mov    esi,DWORD PTR [rcx]
    0x28e4d34: call   QWORD PTR [rax+0x70]
    0x28e4d37: mov    rdi,rax
    0x28e4d3a: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x28e4d3f: cmp    eax,0x138409a
    0x28e4d44: sete   al
    0x28e4d47: pop    rcx
    0x28e4d48: ret
    */
    throw "TODO: reconstruct 0x28e4d20";
}
// XP2 pending 0x28e4e60
GameCore::Configuration::GameModeTypes c6::initialization::Configuration::GetGameMode() const {
    /* XP2 assembly
    0x28e4e60: push   rax
    0x28e4e61: mov    rdi,QWORD PTR [rdi+0x88]
    0x28e4e68: mov    rax,QWORD PTR [rdi]
    0x28e4e6b: mov    rcx,QWORD PTR [rip+0x1239cc6]        # 3b1eb38 <GameCore::Configuration::Game::Key_GameMode-0xe50c8>
    0x28e4e72: mov    esi,DWORD PTR [rcx]
    0x28e4e74: call   QWORD PTR [rax+0x70]
    0x28e4e77: mov    rdi,rax
    0x28e4e7a: pop    rax
    0x28e4e7b: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    */
    throw "TODO: reconstruct 0x28e4e60";
}
// XP2 pending 0x2c7e600
const c6::initialization::Configuration::MapType & c6::initialization::Configuration::GetRootValues() const {
    /* XP2 assembly
    0x2c7e600: mov    rax,QWORD PTR [rdi+0x80]
    0x2c7e607: ret
    */
    throw "TODO: reconstruct 0x2c7e600";
}
// XP2 pending 0x28e4f50
uint c6::initialization::Configuration::GetAvailablePlayerCount() const {
    /* XP2 assembly
    0x28e4f50: push   rbp
    0x28e4f51: push   r14
    0x28e4f53: push   rbx
    0x28e4f54: mov    rbp,rdi
    0x28e4f57: add    rbp,0x90
    0x28e4f5e: mov    rdi,rbp
    0x28e4f61: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e4f66: mov    rbx,rax
    0x28e4f69: mov    rdi,rbp
    0x28e4f6c: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e4f71: mov    r14,rax
    0x28e4f74: xor    ebp,ebp
    0x28e4f76: cmp    rbx,r14
    0x28e4f79: je     28e4f96
    0x28e4f7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e4f80: mov    rdi,rbx
    0x28e4f83: call   1e732a0 <GameCore::Configuration::Player::Instance::IsAvailable() const@plt>
    0x28e4f88: movzx  eax,al
    0x28e4f8b: add    ebp,eax
    0x28e4f8d: add    rbx,0x20
    0x28e4f91: cmp    r14,rbx
    0x28e4f94: jne    28e4f80
    0x28e4f96: mov    eax,ebp
    0x28e4f98: pop    rbx
    0x28e4f99: pop    r14
    0x28e4f9b: pop    rbp
    0x28e4f9c: ret
    */
    throw "TODO: reconstruct 0x28e4f50";
}
// XP2 pending 0x28e5080
uint c6::initialization::Configuration::GetInUsePlayerCount() const {
    /* XP2 assembly
    0x28e5080: push   rbp
    0x28e5081: push   r14
    0x28e5083: push   rbx
    0x28e5084: mov    rbp,rdi
    0x28e5087: add    rbp,0x90
    0x28e508e: mov    rdi,rbp
    0x28e5091: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e5096: mov    rbx,rax
    0x28e5099: mov    rdi,rbp
    0x28e509c: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e50a1: mov    r14,rax
    0x28e50a4: xor    ebp,ebp
    0x28e50a6: cmp    rbx,r14
    0x28e50a9: je     28e50c6
    0x28e50ab: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e50b0: mov    rdi,rbx
    0x28e50b3: call   1f52cc0 <GameCore::Configuration::Player::Instance::IsInUse() const@plt>
    0x28e50b8: movzx  eax,al
    0x28e50bb: add    ebp,eax
    0x28e50bd: add    rbx,0x20
    0x28e50c1: cmp    r14,rbx
    0x28e50c4: jne    28e50b0
    0x28e50c6: mov    eax,ebp
    0x28e50c8: pop    rbx
    0x28e50c9: pop    r14
    0x28e50cb: pop    rbp
    0x28e50cc: ret
    */
    throw "TODO: reconstruct 0x28e5080";
}
// XP2 pending 0x28e50d0
uint c6::initialization::Configuration::GetHumanPlayerCount() const {
    /* XP2 assembly
    0x28e50d0: push   rbp
    0x28e50d1: push   r14
    0x28e50d3: push   rbx
    0x28e50d4: mov    rbp,rdi
    0x28e50d7: add    rbp,0x90
    0x28e50de: mov    rdi,rbp
    0x28e50e1: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e50e6: mov    rbx,rax
    0x28e50e9: mov    rdi,rbp
    0x28e50ec: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e50f1: mov    r14,rax
    0x28e50f4: xor    ebp,ebp
    0x28e50f6: cmp    rbx,r14
    0x28e50f9: je     28e5116
    0x28e50fb: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e5100: mov    rdi,rbx
    0x28e5103: call   1f363a0 <GameCore::Configuration::Player::Instance::IsHuman() const@plt>
    0x28e5108: movzx  eax,al
    0x28e510b: add    ebp,eax
    0x28e510d: add    rbx,0x20
    0x28e5111: cmp    r14,rbx
    0x28e5114: jne    28e5100
    0x28e5116: mov    eax,ebp
    0x28e5118: pop    rbx
    0x28e5119: pop    r14
    0x28e511b: pop    rbp
    0x28e511c: ret
    */
    throw "TODO: reconstruct 0x28e50d0";
}
// XP2 pending 0x28e5120
uint c6::initialization::Configuration::GetAIPlayerCount() const {
    /* XP2 assembly
    0x28e5120: push   rbp
    0x28e5121: push   r14
    0x28e5123: push   rbx
    0x28e5124: mov    rbp,rdi
    0x28e5127: add    rbp,0x90
    0x28e512e: mov    rdi,rbp
    0x28e5131: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e5136: mov    rbx,rax
    0x28e5139: mov    rdi,rbp
    0x28e513c: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e5141: mov    r14,rax
    0x28e5144: xor    ebp,ebp
    0x28e5146: cmp    rbx,r14
    0x28e5149: je     28e5166
    0x28e514b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e5150: mov    rdi,rbx
    0x28e5153: call   1f29970 <GameCore::Configuration::Player::Instance::IsAI() const@plt>
    0x28e5158: movzx  eax,al
    0x28e515b: add    ebp,eax
    0x28e515d: add    rbx,0x20
    0x28e5161: cmp    r14,rbx
    0x28e5164: jne    28e5150
    0x28e5166: mov    eax,ebp
    0x28e5168: pop    rbx
    0x28e5169: pop    r14
    0x28e516b: pop    rbp
    0x28e516c: ret
    */
    throw "TODO: reconstruct 0x28e5120";
}
// XP2 pending 0x28e51c0
uint c6::initialization::Configuration::GetObserverCount() const {
    /* XP2 assembly
    0x28e51c0: push   rbp
    0x28e51c1: push   r14
    0x28e51c3: push   rbx
    0x28e51c4: mov    rbp,rdi
    0x28e51c7: add    rbp,0x90
    0x28e51ce: mov    rdi,rbp
    0x28e51d1: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e51d6: mov    rbx,rax
    0x28e51d9: mov    rdi,rbp
    0x28e51dc: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e51e1: mov    r14,rax
    0x28e51e4: xor    ebp,ebp
    0x28e51e6: cmp    rbx,r14
    0x28e51e9: je     28e5206
    0x28e51eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e51f0: mov    rdi,rbx
    0x28e51f3: call   1e0b900 <GameCore::Configuration::Player::Instance::IsObserver() const@plt>
    0x28e51f8: movzx  eax,al
    0x28e51fb: add    ebp,eax
    0x28e51fd: add    rbx,0x20
    0x28e5201: cmp    r14,rbx
    0x28e5204: jne    28e51f0
    0x28e5206: mov    eax,ebp
    0x28e5208: pop    rbx
    0x28e5209: pop    r14
    0x28e520b: pop    rbp
    0x28e520c: ret
    */
    throw "TODO: reconstruct 0x28e51c0";
}
// XP2 pending 0x28e5210
bool c6::initialization::Configuration::IsValidTeam(GameCore::TeamTypes eTeam) const {
    /* XP2 assembly
    0x28e5210: push   rbp
    0x28e5211: push   r14
    0x28e5213: push   rbx
    0x28e5214: mov    r14d,esi
    0x28e5217: mov    rbp,rdi
    0x28e521a: add    rbp,0x90
    0x28e5221: mov    rdi,rbp
    0x28e5224: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e5229: mov    rbx,rax
    0x28e522c: mov    rdi,rbp
    0x28e522f: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e5234: mov    rbp,rax
    0x28e5237: cmp    rbx,rbp
    0x28e523a: je     28e5262
    0x28e523c: nop    DWORD PTR [rax+0x0]
    0x28e5240: mov    rdi,rbx
    0x28e5243: call   1f3fa80 <GameCore::Configuration::Player::Instance::IsParticipant() const@plt>
    0x28e5248: test   al,al
    0x28e524a: je     28e5259
    0x28e524c: mov    rdi,rbx
    0x28e524f: call   1f315f0 <GameCore::Configuration::Player::Instance::GetTeam() const@plt>
    0x28e5254: cmp    eax,r14d
    0x28e5257: je     28e5266
    0x28e5259: add    rbx,0x20
    0x28e525d: cmp    rbp,rbx
    0x28e5260: jne    28e5240
    0x28e5262: xor    eax,eax
    0x28e5264: jmp    28e5268
    0x28e5266: mov    al,0x1
    0x28e5268: pop    rbx
    0x28e5269: pop    r14
    0x28e526b: pop    rbp
    0x28e526c: ret
    */
    throw "TODO: reconstruct 0x28e5210";
}
// XP2 pending 0x28e5270
uint c6::initialization::Configuration::GetTeamPlayerCount(GameCore::TeamTypes eTeam) const {
    /* XP2 assembly
    0x28e5270: push   rbp
    0x28e5271: push   r15
    0x28e5273: push   r14
    0x28e5275: push   rbx
    0x28e5276: push   rax
    0x28e5277: mov    r14d,esi
    0x28e527a: mov    rbp,rdi
    0x28e527d: add    rbp,0x90
    0x28e5284: mov    rdi,rbp
    0x28e5287: call   1eb9e20 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28e528c: mov    rbx,rax
    0x28e528f: mov    rdi,rbp
    0x28e5292: call   1f649f0 <eastl::vector<GameCore::Configuration::Player::Instance, eastl::fixed_vector_allocator<32ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28e5297: mov    rbp,rax
    0x28e529a: xor    r15d,r15d
    0x28e529d: cmp    rbx,rbp
    0x28e52a0: je     28e52d8
    0x28e52a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28e52b0: mov    rdi,rbx
    0x28e52b3: call   1f3fa80 <GameCore::Configuration::Player::Instance::IsParticipant() const@plt>
    0x28e52b8: test   al,al
    0x28e52ba: je     28e52cf
    0x28e52bc: mov    rdi,rbx
    0x28e52bf: call   1f315f0 <GameCore::Configuration::Player::Instance::GetTeam() const@plt>
    0x28e52c4: xor    ecx,ecx
    0x28e52c6: cmp    eax,r14d
    0x28e52c9: sete   cl
    0x28e52cc: add    r15d,ecx
    0x28e52cf: add    rbx,0x20
    0x28e52d3: cmp    rbp,rbx
    0x28e52d6: jne    28e52b0
    0x28e52d8: mov    eax,r15d
    0x28e52db: add    rsp,0x8
    0x28e52df: pop    rbx
    0x28e52e0: pop    r14
    0x28e52e2: pop    r15
    0x28e52e4: pop    rbp
    0x28e52e5: ret
    */
    throw "TODO: reconstruct 0x28e5270";
}
// XP2 pending 0x28e52f0
Localization::String c6::initialization::Configuration::GetTeamName(GameCore::TeamTypes eTeam) const {
    /* XP2 assembly
    0x28e52f0: push   rbp
    0x28e52f1: push   rbx
    0x28e52f2: push   rax
    0x28e52f3: mov    ebp,edx
    0x28e52f5: mov    rbx,rdi
    0x28e52f8: cmp    ebp,0xffffffff
    0x28e52fb: je     28e5318
    0x28e52fd: lea    rsi,[rip+0x640371]        # 2f25675 <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xb85>
    0x28e5304: mov    rdi,rbx
    0x28e5307: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28e530c: mov    rdi,rbx
    0x28e530f: mov    esi,ebp
    0x28e5311: call   1f7d3d0 <Localization::String::PushArgument(int)@plt>
    0x28e5316: jmp    28e5327
    0x28e5318: lea    rsi,[rip+0x640340]        # 2f2565f <typeinfo name for GameCore::Combat::Manager::DetonateWMD(GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::PlotCoord const&)::$_0+0xb6f>
    0x28e531f: mov    rdi,rbx
    0x28e5322: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x28e5327: mov    rax,rbx
    0x28e532a: add    rsp,0x8
    0x28e532e: pop    rbx
    0x28e532f: pop    rbp
    0x28e5330: ret
    0x28e5331: mov    rbp,rax
    0x28e5334: mov    rdi,rbx
    0x28e5337: call   1e2f960 <Localization::String::~String()@plt>
    0x28e533c: mov    rdi,rbp
    0x28e533f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28e52f0";
}
// XP2 pending 0x28e4730
c6::initialization::Configuration::MapType * c6::initialization::Configuration::DisconnectValues() {
    /* XP2 assembly
    0x28e4730: push   rbx
    0x28e4731: mov    rbx,QWORD PTR [rdi+0x80]
    0x28e4738: xorps  xmm0,xmm0
    0x28e473b: movups XMMWORD PTR [rdi+0x80],xmm0
    0x28e4742: call   1e7fd40 <GameCore::Configuration::Game::Instance::Initialize()@plt>
    0x28e4747: mov    rax,rbx
    0x28e474a: pop    rbx
    0x28e474b: ret
    */
    throw "TODO: reconstruct 0x28e4730";
}
// XP2 pending 0x28e5650
std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > c6::initialization::Configuration::GetRequiredMods() const {
    /* XP2 assembly
    0x28e5650: push   rbp
    0x28e5651: push   r15
    0x28e5653: push   r14
    0x28e5655: push   r13
    0x28e5657: push   r12
    0x28e5659: push   rbx
    0x28e565a: sub    rsp,0x18
    0x28e565e: mov    r14,rdi
    0x28e5661: xorps  xmm0,xmm0
    0x28e5664: movups XMMWORD PTR [r14],xmm0
    0x28e5668: mov    QWORD PTR [r14+0x10],0x0
    0x28e5670: mov    rdi,QWORD PTR [rsi+0x88]
    0x28e5677: mov    rax,QWORD PTR [rdi]
    0x28e567a: mov    rcx,QWORD PTR [rip+0x122352f]        # 3b08bb0 <GameCore::Configuration::Game::Key_RequiredMods-0xfb060>
    0x28e5681: mov    esi,DWORD PTR [rcx]
    0x28e5683: call   QWORD PTR [rax+0x68]
    0x28e5686: test   rax,rax
    0x28e5689: je     28e57ac
    0x28e568f: mov    rdi,rax
    0x28e5692: call   1e2e080 <Data::TypedVariant::operator Data::TypedVariantVector const*() const@plt>
    0x28e5697: mov    r13,rax
    0x28e569a: test   r13,r13
    0x28e569d: je     28e57ac
    0x28e56a3: mov    rdi,r13
    0x28e56a6: call   1e2aee0 <Data::TypedVariantVector::GetSize() const@plt>
    0x28e56ab: mov    r15d,eax
    0x28e56ae: mov    esi,r15d
    0x28e56b1: mov    rdi,r14
    0x28e56b4: call   1efc610 <std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::reserve(unsigned long)@plt>
    0x28e56b9: test   r15d,r15d
    0x28e56bc: je     28e57ac
    0x28e56c2: xor    ebp,ebp
    0x28e56c4: mov    rbx,QWORD PTR [rip+0x12380ad]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e56cb: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e56d0: mov    rdi,r13
    0x28e56d3: mov    esi,ebp
    0x28e56d5: call   1e3b460 <Data::TypedVariantVector::GetVariant(unsigned int) const@plt>
    0x28e56da: test   rax,rax
    0x28e56dd: je     28e57a0
    0x28e56e3: mov    rdi,rax
    0x28e56e6: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e56eb: mov    r12,rax
    0x28e56ee: test   r12,r12
    0x28e56f1: je     28e57a0
    0x28e56f7: mov    rax,QWORD PTR [r12]
    0x28e56fb: mov    esi,DWORD PTR [rbx]
    0x28e56fd: mov    rdi,r12
    0x28e5700: call   QWORD PTR [rax+0x60]
    0x28e5703: test   rax,rax
    0x28e5706: je     28e57a0
    0x28e570c: mov    rdi,rax
    0x28e570f: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e5714: mov    QWORD PTR [rsp+0x10],rax
    0x28e5719: test   rax,rax
    0x28e571c: je     28e57a0
    0x28e5722: lea    rax,[rip+0x517629]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28e5729: mov    QWORD PTR [rsp+0x8],rax
    0x28e572e: mov    rax,QWORD PTR [r12]
    0x28e5732: mov    rcx,QWORD PTR [rip+0x1231ab7]        # 3b171f0 <GameCore::Configuration::Game::Key_ModTitle_Loc-0xeca28>
    0x28e5739: mov    esi,DWORD PTR [rcx]
    0x28e573b: mov    rdi,r12
    0x28e573e: call   QWORD PTR [rax+0x60]
    0x28e5741: mov    rbx,rax
    0x28e5744: test   rbx,rbx
    0x28e5747: je     28e5763
    0x28e5749: mov    rdi,rbx
    0x28e574c: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e5751: test   rax,rax
    0x28e5754: je     28e5763
    0x28e5756: mov    rdi,rbx
    0x28e5759: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e575e: mov    QWORD PTR [rsp+0x8],rax
    0x28e5763: mov    rax,QWORD PTR [r14+0x8]
    0x28e5767: cmp    rax,QWORD PTR [r14+0x10]
    0x28e576b: jae    28e5785
    0x28e576d: mov    rcx,QWORD PTR [rsp+0x10]
    0x28e5772: mov    QWORD PTR [rax],rcx
    0x28e5775: mov    rcx,QWORD PTR [rsp+0x8]
    0x28e577a: mov    QWORD PTR [rax+0x8],rcx
    0x28e577e: add    QWORD PTR [r14+0x8],0x10
    0x28e5783: jmp    28e5797
    0x28e5785: mov    rdi,r14
    0x28e5788: lea    rsi,[rsp+0x10]
    0x28e578d: lea    rdx,[rsp+0x8]
    0x28e5792: call   1ef80c0 <void std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::__emplace_back_slow_path<char const*&, char const*&>(char const*&, char const*&)@plt>
    0x28e5797: mov    rbx,QWORD PTR [rip+0x1237fda]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e579e: xchg   ax,ax
    0x28e57a0: add    ebp,0x1
    0x28e57a3: cmp    ebp,r15d
    0x28e57a6: jb     28e56d0
    0x28e57ac: mov    rax,r14
    0x28e57af: add    rsp,0x18
    0x28e57b3: pop    rbx
    0x28e57b4: pop    r12
    0x28e57b6: pop    r13
    0x28e57b8: pop    r14
    0x28e57ba: pop    r15
    0x28e57bc: pop    rbp
    0x28e57bd: ret
    0x28e57be: jmp    28e57c8
    0x28e57c0: jmp    28e57c8
    0x28e57c2: jmp    28e57c8
    0x28e57c4: jmp    28e57c8
    0x28e57c6: jmp    28e57c8
    0x28e57c8: mov    rbx,rax
    0x28e57cb: mov    rdi,r14
    0x28e57ce: call   1ec4d90 <std::__1::__vector_base<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::~__vector_base()@plt>
    0x28e57d3: mov    rdi,rbx
    0x28e57d6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28e5650";
}
// XP2 pending 0x28e57e0
std::__1::vector<std::__1::pair<const char *, const char *>, std::__1::allocator<std::__1::pair<const char *, const char *> > > c6::initialization::Configuration::GetEnabledMods() const {
    /* XP2 assembly
    0x28e57e0: push   rbp
    0x28e57e1: push   r15
    0x28e57e3: push   r14
    0x28e57e5: push   r13
    0x28e57e7: push   r12
    0x28e57e9: push   rbx
    0x28e57ea: sub    rsp,0x18
    0x28e57ee: mov    r14,rdi
    0x28e57f1: xorps  xmm0,xmm0
    0x28e57f4: movups XMMWORD PTR [r14],xmm0
    0x28e57f8: mov    QWORD PTR [r14+0x10],0x0
    0x28e5800: mov    rdi,QWORD PTR [rsi+0x88]
    0x28e5807: mov    rax,QWORD PTR [rdi]
    0x28e580a: mov    rcx,QWORD PTR [rip+0x122e9a7]        # 3b141b8 <GameCore::Configuration::Game::Key_EnabledMods-0xefa64>
    0x28e5811: mov    esi,DWORD PTR [rcx]
    0x28e5813: call   QWORD PTR [rax+0x68]
    0x28e5816: test   rax,rax
    0x28e5819: je     28e593c
    0x28e581f: mov    rdi,rax
    0x28e5822: call   1e2e080 <Data::TypedVariant::operator Data::TypedVariantVector const*() const@plt>
    0x28e5827: mov    r13,rax
    0x28e582a: test   r13,r13
    0x28e582d: je     28e593c
    0x28e5833: mov    rdi,r13
    0x28e5836: call   1e2aee0 <Data::TypedVariantVector::GetSize() const@plt>
    0x28e583b: mov    r15d,eax
    0x28e583e: mov    esi,r15d
    0x28e5841: mov    rdi,r14
    0x28e5844: call   1efc610 <std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::reserve(unsigned long)@plt>
    0x28e5849: test   r15d,r15d
    0x28e584c: je     28e593c
    0x28e5852: xor    ebp,ebp
    0x28e5854: mov    rbx,QWORD PTR [rip+0x1237f1d]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e585b: nop    DWORD PTR [rax+rax*1+0x0]
    0x28e5860: mov    rdi,r13
    0x28e5863: mov    esi,ebp
    0x28e5865: call   1e3b460 <Data::TypedVariantVector::GetVariant(unsigned int) const@plt>
    0x28e586a: test   rax,rax
    0x28e586d: je     28e5930
    0x28e5873: mov    rdi,rax
    0x28e5876: call   1f49100 <Data::TypedVariant::operator Data::TypedVariantMap const*() const@plt>
    0x28e587b: mov    r12,rax
    0x28e587e: test   r12,r12
    0x28e5881: je     28e5930
    0x28e5887: mov    rax,QWORD PTR [r12]
    0x28e588b: mov    esi,DWORD PTR [rbx]
    0x28e588d: mov    rdi,r12
    0x28e5890: call   QWORD PTR [rax+0x60]
    0x28e5893: test   rax,rax
    0x28e5896: je     28e5930
    0x28e589c: mov    rdi,rax
    0x28e589f: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e58a4: mov    QWORD PTR [rsp+0x10],rax
    0x28e58a9: test   rax,rax
    0x28e58ac: je     28e5930
    0x28e58b2: lea    rax,[rip+0x517499]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28e58b9: mov    QWORD PTR [rsp+0x8],rax
    0x28e58be: mov    rax,QWORD PTR [r12]
    0x28e58c2: mov    rcx,QWORD PTR [rip+0x1231927]        # 3b171f0 <GameCore::Configuration::Game::Key_ModTitle_Loc-0xeca28>
    0x28e58c9: mov    esi,DWORD PTR [rcx]
    0x28e58cb: mov    rdi,r12
    0x28e58ce: call   QWORD PTR [rax+0x60]
    0x28e58d1: mov    rbx,rax
    0x28e58d4: test   rbx,rbx
    0x28e58d7: je     28e58f3
    0x28e58d9: mov    rdi,rbx
    0x28e58dc: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e58e1: test   rax,rax
    0x28e58e4: je     28e58f3
    0x28e58e6: mov    rdi,rbx
    0x28e58e9: call   1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28e58ee: mov    QWORD PTR [rsp+0x8],rax
    0x28e58f3: mov    rax,QWORD PTR [r14+0x8]
    0x28e58f7: cmp    rax,QWORD PTR [r14+0x10]
    0x28e58fb: jae    28e5915
    0x28e58fd: mov    rcx,QWORD PTR [rsp+0x10]
    0x28e5902: mov    QWORD PTR [rax],rcx
    0x28e5905: mov    rcx,QWORD PTR [rsp+0x8]
    0x28e590a: mov    QWORD PTR [rax+0x8],rcx
    0x28e590e: add    QWORD PTR [r14+0x8],0x10
    0x28e5913: jmp    28e5927
    0x28e5915: mov    rdi,r14
    0x28e5918: lea    rsi,[rsp+0x10]
    0x28e591d: lea    rdx,[rsp+0x8]
    0x28e5922: call   1ef80c0 <void std::__1::vector<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::__emplace_back_slow_path<char const*&, char const*&>(char const*&, char const*&)@plt>
    0x28e5927: mov    rbx,QWORD PTR [rip+0x1237e4a]        # 3b1d778 <GameCore::Configuration::Game::Key_ModID-0xe649c>
    0x28e592e: xchg   ax,ax
    0x28e5930: add    ebp,0x1
    0x28e5933: cmp    ebp,r15d
    0x28e5936: jb     28e5860
    0x28e593c: mov    rax,r14
    0x28e593f: add    rsp,0x18
    0x28e5943: pop    rbx
    0x28e5944: pop    r12
    0x28e5946: pop    r13
    0x28e5948: pop    r14
    0x28e594a: pop    r15
    0x28e594c: pop    rbp
    0x28e594d: ret
    0x28e594e: jmp    28e5958
    0x28e5950: jmp    28e5958
    0x28e5952: jmp    28e5958
    0x28e5954: jmp    28e5958
    0x28e5956: jmp    28e5958
    0x28e5958: mov    rbx,rax
    0x28e595b: mov    rdi,r14
    0x28e595e: call   1ec4d90 <std::__1::__vector_base<std::__1::pair<char const*, char const*>, std::__1::allocator<std::__1::pair<char const*, char const*> > >::~__vector_base()@plt>
    0x28e5963: mov    rdi,rbx
    0x28e5966: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28e57e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Configuration::Player::Instance
// XP2 pending 0x28eae80
void c6::initialization::Slot::UnInitialize() {
    /* XP2 assembly
    0x28eae80: push   r14
    0x28eae82: push   rbx
    0x28eae83: push   rax
    0x28eae84: mov    rbx,rdi
    0x28eae87: mov    esi,0x2
    0x28eae8c: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x28eae91: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eae95: mov    rax,QWORD PTR [rdi]
    0x28eae98: mov    r14,QWORD PTR [rip+0x12348a9]        # 3b1f748 <GameCore::Configuration::Player::Key_CivilizationTypeID-0xe5678>
    0x28eae9f: mov    esi,DWORD PTR [r14]
    0x28eaea2: call   QWORD PTR [rax+0x148]
    0x28eaea8: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaeac: mov    rax,QWORD PTR [rdi]
    0x28eaeaf: mov    rcx,QWORD PTR [rip+0x1223dda]        # 3b0ec90 <GameCore::Configuration::Player::Key_CivilizationTypeName-0xf6134>
    0x28eaeb6: mov    esi,DWORD PTR [rcx]
    0x28eaeb8: call   QWORD PTR [rax+0x148]
    0x28eaebe: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaec2: mov    rax,QWORD PTR [rdi]
    0x28eaec5: mov    esi,DWORD PTR [r14]
    0x28eaec8: call   QWORD PTR [rax+0x148]
    0x28eaece: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaed2: mov    rax,QWORD PTR [rdi]
    0x28eaed5: mov    rcx,QWORD PTR [rip+0x122bcac]        # 3b16b88 <GameCore::Configuration::Player::Key_CivilizationDescription-0xee240>
    0x28eaedc: mov    esi,DWORD PTR [rcx]
    0x28eaede: call   QWORD PTR [rax+0x148]
    0x28eaee4: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaee8: mov    rax,QWORD PTR [rdi]
    0x28eaeeb: mov    rcx,QWORD PTR [rip+0x1228fbe]        # 3b13eb0 <GameCore::Configuration::Player::Key_CivilizationShortDescription-0xf0f1c>
    0x28eaef2: mov    esi,DWORD PTR [rcx]
    0x28eaef4: call   QWORD PTR [rax+0x148]
    0x28eaefa: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaefe: mov    rax,QWORD PTR [rdi]
    0x28eaf01: mov    rcx,QWORD PTR [rip+0x121bf50]        # 3b06e58 <GameCore::Configuration::Player::Key_LeaderTypeID-0xfdf78>
    0x28eaf08: mov    esi,DWORD PTR [rcx]
    0x28eaf0a: call   QWORD PTR [rax+0x148]
    0x28eaf10: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf14: mov    rax,QWORD PTR [rdi]
    0x28eaf17: mov    rcx,QWORD PTR [rip+0x121b502]        # 3b06420 <GameCore::Configuration::Player::Key_LeaderTypeName-0xfe9b4>
    0x28eaf1e: mov    esi,DWORD PTR [rcx]
    0x28eaf20: call   QWORD PTR [rax+0x148]
    0x28eaf26: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf2a: mov    rax,QWORD PTR [rdi]
    0x28eaf2d: mov    rcx,QWORD PTR [rip+0x1235a94]        # 3b209c8 <GameCore::Configuration::Player::Key_LeaderDescription-0xe4410>
    0x28eaf34: mov    esi,DWORD PTR [rcx]
    0x28eaf36: call   QWORD PTR [rax+0x148]
    0x28eaf3c: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf40: mov    rax,QWORD PTR [rdi]
    0x28eaf43: mov    rcx,QWORD PTR [rip+0x1220fee]        # 3b0bf38 <GameCore::Configuration::Player::Key_LeaderShortDescription-0xf8ea4>
    0x28eaf4a: mov    esi,DWORD PTR [rcx]
    0x28eaf4c: call   QWORD PTR [rax+0x148]
    0x28eaf52: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf56: mov    rax,QWORD PTR [rdi]
    0x28eaf59: mov    rcx,QWORD PTR [rip+0x121f428]        # 3b0a388 <GameCore::Configuration::Player::Key_LeaderName-0xfaa58>
    0x28eaf60: mov    esi,DWORD PTR [rcx]
    0x28eaf62: call   QWORD PTR [rax+0x148]
    0x28eaf68: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf6c: mov    rax,QWORD PTR [rdi]
    0x28eaf6f: mov    rcx,QWORD PTR [rip+0x121f5ba]        # 3b0a530 <GameCore::Configuration::Player::Key_LeaderRandomPoolID-0xfa8b4>
    0x28eaf76: mov    esi,DWORD PTR [rcx]
    0x28eaf78: call   QWORD PTR [rax+0x148]
    0x28eaf7e: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf82: mov    rax,QWORD PTR [rdi]
    0x28eaf85: mov    rcx,QWORD PTR [rip+0x122a424]        # 3b153b0 <GameCore::Configuration::Player::Key_Team-0xefa38>
    0x28eaf8c: mov    esi,DWORD PTR [rcx]
    0x28eaf8e: call   QWORD PTR [rax+0x148]
    0x28eaf94: mov    rdi,QWORD PTR [rbx+0x10]
    0x28eaf98: mov    rax,QWORD PTR [rdi]
    0x28eaf9b: mov    rax,QWORD PTR [rax+0x148]
    0x28eafa2: mov    rcx,QWORD PTR [rip+0x1236067]        # 3b21010 <GameCore::Configuration::Player::Key_NickName-0xe3ddc>
    0x28eafa9: mov    esi,DWORD PTR [rcx]
    0x28eafab: add    rsp,0x8
    0x28eafaf: pop    rbx
    0x28eafb0: pop    r14
    0x28eafb2: jmp    rax
    */
    throw "TODO: reconstruct 0x28eae80";
}
// XP2 pending 0x28eb2f0
const char * c6::initialization::Slot::GetCivilizationLevelTypeName() const {
    /* XP2 assembly
    0x28eb2f0: push   rax
    0x28eb2f1: mov    rdi,QWORD PTR [rdi+0x10]
    0x28eb2f5: mov    rax,QWORD PTR [rdi]
    0x28eb2f8: mov    rcx,QWORD PTR [rip+0x122d8a1]        # 3b18ba0 <GameCore::Configuration::Player::Key_CivilizationLevelTypeName-0xec258>
    0x28eb2ff: mov    esi,DWORD PTR [rcx]
    0x28eb301: call   QWORD PTR [rax+0x70]
    0x28eb304: mov    rdi,rax
    0x28eb307: pop    rax
    0x28eb308: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    throw "TODO: reconstruct 0x28eb2f0";
}
// XP2 pending 0x28ebf40
const char * c6::initialization::Slot::GetAgendaTypeName() const {
    /* XP2 assembly
    0x28ebf40: push   rax
    0x28ebf41: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ebf45: mov    rax,QWORD PTR [rdi]
    0x28ebf48: mov    rcx,QWORD PTR [rip+0x121bca1]        # 3b07bf0 <GameCore::Configuration::Player::Key_AgendaTypeName-0xfd214>
    0x28ebf4f: mov    esi,DWORD PTR [rcx]
    0x28ebf51: call   QWORD PTR [rax+0x70]
    0x28ebf54: mov    rdi,rax
    0x28ebf57: pop    rax
    0x28ebf58: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    */
    throw "TODO: reconstruct 0x28ebf40";
}
// XP2 pending 0x28ec020
GameCore::PlayerColorTypes c6::initialization::Slot::GetColor() const {
    /* XP2 assembly
    0x28ec020: push   rax
    0x28ec021: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec025: mov    rax,QWORD PTR [rdi]
    0x28ec028: mov    rcx,QWORD PTR [rip+0x121fe31]        # 3b0be60 <GameCore::Configuration::Player::Key_PlayerColorType-0xf8fac>
    0x28ec02f: mov    esi,DWORD PTR [rcx]
    0x28ec031: call   QWORD PTR [rax+0x68]
    0x28ec034: test   rax,rax
    0x28ec037: je     28ec042
    0x28ec039: mov    rdi,rax
    0x28ec03c: pop    rax
    0x28ec03d: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28ec042: xor    eax,eax
    0x28ec044: pop    rcx
    0x28ec045: ret
    */
    throw "TODO: reconstruct 0x28ec020";
}
// XP2 pending 0x28ec0b0
const char * c6::initialization::Slot::GetStartingEraTypeName(bool bReturnUnresolvedTypes) const {
    /* XP2 assembly
    0x28ec0b0: push   rax
    0x28ec0b1: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec0b5: mov    rax,QWORD PTR [rdi]
    0x28ec0b8: mov    rcx,QWORD PTR [rip+0x121f189]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ec0bf: test   esi,esi
    0x28ec0c1: je     28ec0ed
    0x28ec0c3: mov    esi,DWORD PTR [rcx]
    0x28ec0c5: call   QWORD PTR [rax+0x68]
    0x28ec0c8: test   rax,rax
    0x28ec0cb: je     28ec0fb
    0x28ec0cd: mov    rdi,rax
    0x28ec0d0: call   1f9cda0 <char const* Data::TypedVariant::GetAs<char>() const@plt>
    0x28ec0d5: test   rax,rax
    0x28ec0d8: je     28ec104
    0x28ec0da: cmp    BYTE PTR [rax],0x0
    0x28ec0dd: lea    rcx,[rip+0x652259]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x28ec0e4: cmovne rcx,rax
    0x28ec0e8: mov    rax,rcx
    0x28ec0eb: pop    rcx
    0x28ec0ec: ret
    0x28ec0ed: mov    esi,DWORD PTR [rcx]
    0x28ec0ef: call   QWORD PTR [rax+0x70]
    0x28ec0f2: mov    rdi,rax
    0x28ec0f5: pop    rax
    0x28ec0f6: jmp    1f73750 <Data::TypedVariant::operator char const*() const@plt>
    0x28ec0fb: lea    rax,[rip+0x639c78]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x28ec102: pop    rcx
    0x28ec103: ret
    0x28ec104: lea    rax,[rip+0x652232]        # 2f3e33d <typeinfo name for GameCore::Message::Slot<GameCore::Game::Fallout::Manager, void, GameCore::Map::Instance*>(GameCore::Game::Fallout::Manager*, void (GameCore::Game::Fallout::Manager::*)(GameCore::Map::Instance*))::{lambda(GameCore::Map::Instance*)#1}+0x327d>
    0x28ec10b: pop    rcx
    0x28ec10c: ret
    */
    throw "TODO: reconstruct 0x28ec0b0";
}
// XP2 pending 0x28ec240
bool c6::initialization::Slot::IsAI() const {
    /* XP2 assembly
    0x28ec240: push   rax
    0x28ec241: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x28ec246: cmp    eax,0x1
    0x28ec249: sete   al
    0x28ec24c: pop    rcx
    0x28ec24d: ret
    */
    throw "TODO: reconstruct 0x28ec240";
}
// XP2 pending 0x28ec250
bool c6::initialization::Slot::IsClosed() const {
    /* XP2 assembly
    0x28ec250: push   rax
    0x28ec251: call   1fb9118 <GameCore::Configuration::Player::Instance::GetSlotStatus() const@plt>
    0x28ec256: cmp    eax,0x2
    0x28ec259: sete   al
    0x28ec25c: pop    rcx
    0x28ec25d: ret
    */
    throw "TODO: reconstruct 0x28ec250";
}
// XP2 pending 0x28ec260
bool c6::initialization::Slot::IsLocked() const {
    /* XP2 assembly
    0x28ec260: push   rax
    0x28ec261: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec265: mov    rax,QWORD PTR [rdi]
    0x28ec268: mov    rcx,QWORD PTR [rip+0x1222201]        # 3b0e470 <GameCore::Configuration::Player::Key_IsLocked-0xf69ac>
    0x28ec26f: mov    esi,DWORD PTR [rcx]
    0x28ec271: call   QWORD PTR [rax+0x70]
    0x28ec274: mov    rdi,rax
    0x28ec277: pop    rax
    0x28ec278: jmp    1ed1610 <Data::TypedVariant::operator bool() const@plt>
    */
    throw "TODO: reconstruct 0x28ec260";
}
// XP2 pending 0x28ec280
void c6::initialization::Slot::SetLocked(bool bState) {
    /* XP2 assembly
    0x28ec280: mov    eax,esi
    0x28ec282: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec286: mov    rcx,QWORD PTR [rdi]
    0x28ec289: mov    rcx,QWORD PTR [rcx+0x88]
    0x28ec290: mov    rdx,QWORD PTR [rip+0x12221d9]        # 3b0e470 <GameCore::Configuration::Player::Key_IsLocked-0xf69ac>
    0x28ec297: mov    esi,DWORD PTR [rdx]
    0x28ec299: mov    edx,eax
    0x28ec29b: jmp    rcx
    */
    throw "TODO: reconstruct 0x28ec280";
}
// XP2 pending 0x28ec310
bool c6::initialization::Slot::IsAlive() const {
    /* XP2 assembly
    0x28ec310: push   rax
    0x28ec311: mov    rdi,QWORD PTR [rdi+0x10]
    0x28ec315: mov    rax,QWORD PTR [rdi]
    0x28ec318: mov    rcx,QWORD PTR [rip+0x121aaf1]        # 3b06e10 <GameCore::Configuration::Player::Key_IsAlive-0xfe014>
    0x28ec31f: mov    esi,DWORD PTR [rcx]
    0x28ec321: call   QWORD PTR [rax+0x68]
    0x28ec324: test   rax,rax
    0x28ec327: je     28ec338
    0x28ec329: mov    rdi,rax
    0x28ec32c: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x28ec331: test   eax,eax
    0x28ec333: setne  al
    0x28ec336: pop    rcx
    0x28ec337: ret
    0x28ec338: mov    al,0x1
    0x28ec33a: pop    rcx
    0x28ec33b: ret
    */
    throw "TODO: reconstruct 0x28ec310";
}
// XP2 pending 0x28ec340
bool c6::initialization::Slot::IsBarbarian() const {
    /* XP2 assembly
    0x28ec340: push   rax
    0x28ec341: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x28ec346: cmp    eax,0xd959ec24
    0x28ec34b: sete   al
    0x28ec34e: pop    rcx
    0x28ec34f: ret
    */
    throw "TODO: reconstruct 0x28ec340";
}
// XP2 pending 0x28ebf60
void c6::initialization::Slot::SetStartingEraTypeName(const char * pszTypeName) {
    /* XP2 assembly
    0x28ebf60: push   r14
    0x28ebf62: push   rbx
    0x28ebf63: push   rax
    0x28ebf64: mov    rbx,rsi
    0x28ebf67: mov    r14,rdi
    0x28ebf6a: test   rbx,rbx
    0x28ebf6d: je     28ebfa3
    0x28ebf6f: cmp    BYTE PTR [rbx],0x0
    0x28ebf72: je     28ebfa3
    0x28ebf74: lea    rdi,[rip+0x639dff]        # 2f25d7a <GameCore::Configuration::Game::CurrentVersion+0x49e>
    0x28ebf7b: mov    rsi,rbx
    0x28ebf7e: call   1e80620 <Platform::_stricmp(char const*, char const*)@plt>
    0x28ebf83: mov    rdi,QWORD PTR [r14+0x10]
    0x28ebf87: test   eax,eax
    0x28ebf89: je     28ebfca
    0x28ebf8b: mov    rax,QWORD PTR [rdi]
    0x28ebf8e: mov    rax,QWORD PTR [rax+0xb8]
    0x28ebf95: mov    rcx,QWORD PTR [rip+0x121f2ac]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ebf9c: mov    esi,DWORD PTR [rcx]
    0x28ebf9e: mov    rdx,rbx
    0x28ebfa1: jmp    28ebfc1
    0x28ebfa3: mov    rdi,QWORD PTR [r14+0x10]
    0x28ebfa7: mov    rax,QWORD PTR [rdi]
    0x28ebfaa: mov    rax,QWORD PTR [rax+0xb8]
    0x28ebfb1: mov    rcx,QWORD PTR [rip+0x121f290]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ebfb8: mov    esi,DWORD PTR [rcx]
    0x28ebfba: lea    rdx,[rip+0x510d91]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x28ebfc1: add    rsp,0x8
    0x28ebfc5: pop    rbx
    0x28ebfc6: pop    r14
    0x28ebfc8: jmp    rax
    0x28ebfca: mov    rax,QWORD PTR [rdi]
    0x28ebfcd: mov    rax,QWORD PTR [rax+0x148]
    0x28ebfd4: mov    rcx,QWORD PTR [rip+0x121f26d]        # 3b0b248 <GameCore::Configuration::Player::Key_StartingEraTypeName-0xf9bc0>
    0x28ebfdb: mov    esi,DWORD PTR [rcx]
    0x28ebfdd: add    rsp,0x8
    0x28ebfe1: pop    rbx
    0x28ebfe2: pop    r14
    0x28ebfe4: jmp    rax
    */
    throw "TODO: reconstruct 0x28ebf60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::StartEra
// XP2 pending 0x226edf0
c6::initialization::StartEra::StartEra() {
    /* XP2 assembly
    0x226edf0: push   r14
    0x226edf2: push   rbx
    0x226edf3: push   rax
    0x226edf4: mov    rbx,rdi
    0x226edf7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226edfc: mov    rax,QWORD PTR [rip+0x18a1005]        # 3b0fe08 <vtable for GameCore::Definition::StartEra+0xe86a0>
    0x226ee03: add    rax,0x10
    0x226ee07: mov    QWORD PTR [rbx],rax
    0x226ee0a: lea    rdi,[rbx+0x60]
    0x226ee0e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226ee13: add    rsp,0x8
    0x226ee17: pop    rbx
    0x226ee18: pop    r14
    0x226ee1a: ret
    0x226ee1b: mov    r14,rax
    0x226ee1e: mov    rdi,rbx
    0x226ee21: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226ee26: mov    rdi,r14
    0x226ee29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x226edf0";
}
// XP2 pending 0x2280590
c6::initialization::StartEra::~StartEra() {
    /* XP2 assembly
    0x2280590: push   rbx
    0x2280591: mov    rbx,rdi
    0x2280594: mov    rax,QWORD PTR [rip+0x188f86d]        # 3b0fe08 <vtable for GameCore::Definition::StartEra+0xe86a0>
    0x228059b: add    rax,0x10
    0x228059f: mov    QWORD PTR [rbx],rax
    0x22805a2: lea    rdi,[rbx+0x60]
    0x22805a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22805ab: mov    rdi,rbx
    0x22805ae: pop    rbx
    0x22805af: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280590";
}
// XP2 pending 0x22805c0
c6::initialization::StartEra::~StartEra() {
    /* XP2 assembly
    0x22805c0: push   rbx
    0x22805c1: mov    rbx,rdi
    0x22805c4: call   1e05d60 <GameCore::Definition::StartEra::~StartEra()@plt>
    0x22805c9: mov    rdi,rbx
    0x22805cc: pop    rbx
    0x22805cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x22805c0";
}
// XP2 pending 0x2291af0
int32 c6::initialization::StartEra::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291af0: mov    eax,DWORD PTR [rdi+0x10]
    0x2291af3: ret
    */
    throw "TODO: reconstruct 0x2291af0";
}
// XP2 pending 0x226ee30
void c6::initialization::StartEra::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226ee30: mov    DWORD PTR [rdi+0x10],esi
    0x226ee33: ret
    */
    throw "TODO: reconstruct 0x226ee30";
}
// XP2 pending 0x23065f0
void c6::initialization::StartEra::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x23065f0: mov    DWORD PTR [rdi+0x14],esi
    0x23065f3: ret
    */
    throw "TODO: reconstruct 0x23065f0";
}
// XP2 pending 0x231e570
const char * c6::initialization::StartEra::GetTypeName() const {
    /* XP2 assembly
    0x231e570: add    rdi,0x60
    0x231e574: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231e570";
}
// XP2 pending 0x226ee40
void c6::initialization::StartEra::SetDistrictProductionRate(int32 districtProductionRate) {
    /* XP2 assembly
    0x226ee40: mov    DWORD PTR [rdi+0x1c],esi
    0x226ee43: ret
    */
    throw "TODO: reconstruct 0x226ee40";
}
// XP2 pending 0x22180c0
void c6::initialization::StartEra::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x22180c0: push   r14
    0x22180c2: push   rbx
    0x22180c3: push   rax
    0x22180c4: mov    rbx,rsi
    0x22180c7: mov    r14,rdi
    0x22180ca: lea    rdi,[r14+0x60]
    0x22180ce: test   rbx,rbx
    0x22180d1: je     22180e5
    0x22180d3: mov    rsi,rbx
    0x22180d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22180db: mov    rdi,rbx
    0x22180de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22180e3: jmp    22180ec
    0x22180e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22180ea: xor    eax,eax
    0x22180ec: mov    DWORD PTR [r14+0x18],eax
    0x22180f0: add    rsp,0x8
    0x22180f4: pop    rbx
    0x22180f5: pop    r14
    0x22180f7: ret
    */
    throw "TODO: reconstruct 0x22180c0";
}
// XP2 pending 0x226ee50
void c6::initialization::StartEra::SetFaith(int32 faith) {
    /* XP2 assembly
    0x226ee50: mov    DWORD PTR [rdi+0x20],esi
    0x226ee53: ret
    */
    throw "TODO: reconstruct 0x226ee50";
}
// XP2 pending 0x226ee60
void c6::initialization::StartEra::SetIsFirstTurnCivicChange(bool firstTurnCivicChange) {
    /* XP2 assembly
    0x226ee60: mov    al,BYTE PTR [rdi+0x68]
    0x226ee63: and    al,0xfe
    0x226ee65: or     al,sil
    0x226ee68: mov    BYTE PTR [rdi+0x68],al
    0x226ee6b: ret
    */
    throw "TODO: reconstruct 0x226ee60";
}
// XP2 pending 0x226ee70
void c6::initialization::StartEra::SetGold(int32 gold) {
    /* XP2 assembly
    0x226ee70: mov    DWORD PTR [rdi+0x24],esi
    0x226ee73: ret
    */
    throw "TODO: reconstruct 0x226ee70";
}
// XP2 pending 0x226ee80
void c6::initialization::StartEra::SetGrowthRate(int32 growthRate) {
    /* XP2 assembly
    0x226ee80: mov    DWORD PTR [rdi+0x28],esi
    0x226ee83: ret
    */
    throw "TODO: reconstruct 0x226ee80";
}
// XP2 pending 0x226ee90
void c6::initialization::StartEra::SetIsIgnoreGoodyHutTurn(bool ignoreGoodyHutTurn) {
    /* XP2 assembly
    0x226ee90: mov    al,BYTE PTR [rdi+0x68]
    0x226ee93: add    sil,sil
    0x226ee96: and    al,0xfd
    0x226ee98: or     al,sil
    0x226ee9b: mov    BYTE PTR [rdi+0x68],al
    0x226ee9e: ret
    */
    throw "TODO: reconstruct 0x226ee90";
}
// XP2 pending 0x226eea0
void c6::initialization::StartEra::SetIsObsoleteReligion(bool obsoleteReligion) {
    /* XP2 assembly
    0x226eea0: mov    al,BYTE PTR [rdi+0x68]
    0x226eea3: shl    sil,0x2
    0x226eea7: and    al,0xfb
    0x226eea9: or     al,sil
    0x226eeac: mov    BYTE PTR [rdi+0x68],al
    0x226eeaf: ret
    */
    throw "TODO: reconstruct 0x226eea0";
}
// XP2 pending 0x226eeb0
void c6::initialization::StartEra::SetProductionRate(int32 productionRate) {
    /* XP2 assembly
    0x226eeb0: mov    DWORD PTR [rdi+0x2c],esi
    0x226eeb3: ret
    */
    throw "TODO: reconstruct 0x226eeb0";
}
// XP2 pending 0x226eec0
void c6::initialization::StartEra::SetStartingAmenitiesCapital(int32 startingAmenitiesCapital) {
    /* XP2 assembly
    0x226eec0: mov    DWORD PTR [rdi+0x30],esi
    0x226eec3: ret
    */
    throw "TODO: reconstruct 0x226eec0";
}
// XP2 pending 0x226eed0
void c6::initialization::StartEra::SetStartingAmenitiesOtherCities(int32 startingAmenitiesOtherCities) {
    /* XP2 assembly
    0x226eed0: mov    DWORD PTR [rdi+0x34],esi
    0x226eed3: ret
    */
    throw "TODO: reconstruct 0x226eed0";
}
// XP2 pending 0x226eee0
void c6::initialization::StartEra::SetStartingHousingCapital(int32 startingHousingCapital) {
    /* XP2 assembly
    0x226eee0: mov    DWORD PTR [rdi+0x38],esi
    0x226eee3: ret
    */
    throw "TODO: reconstruct 0x226eee0";
}
// XP2 pending 0x226eef0
void c6::initialization::StartEra::SetStartingHousingOtherCities(int32 startingHousingOtherCities) {
    /* XP2 assembly
    0x226eef0: mov    DWORD PTR [rdi+0x3c],esi
    0x226eef3: ret
    */
    throw "TODO: reconstruct 0x226eef0";
}
// XP2 pending 0x226ef00
void c6::initialization::StartEra::SetStartingMeleeStrengthMajor(int32 startingMeleeStrengthMajor) {
    /* XP2 assembly
    0x226ef00: mov    DWORD PTR [rdi+0x40],esi
    0x226ef03: ret
    */
    throw "TODO: reconstruct 0x226ef00";
}
// XP2 pending 0x226ef10
void c6::initialization::StartEra::SetStartingMeleeStrengthMinor(int32 startingMeleeStrengthMinor) {
    /* XP2 assembly
    0x226ef10: mov    DWORD PTR [rdi+0x44],esi
    0x226ef13: ret
    */
    throw "TODO: reconstruct 0x226ef10";
}
// XP2 pending 0x226ef20
void c6::initialization::StartEra::SetStartingPopulationCapital(int32 startingPopulationCapital) {
    /* XP2 assembly
    0x226ef20: mov    DWORD PTR [rdi+0x48],esi
    0x226ef23: ret
    */
    throw "TODO: reconstruct 0x226ef20";
}
// XP2 pending 0x226ef30
void c6::initialization::StartEra::SetStartingPopulationOtherCities(int32 startingPopulationOtherCities) {
    /* XP2 assembly
    0x226ef30: mov    DWORD PTR [rdi+0x4c],esi
    0x226ef33: ret
    */
    throw "TODO: reconstruct 0x226ef30";
}
// XP2 pending 0x226ef40
void c6::initialization::StartEra::SetStartingRangedStrengthMajor(int32 startingRangedStrengthMajor) {
    /* XP2 assembly
    0x226ef40: mov    DWORD PTR [rdi+0x50],esi
    0x226ef43: ret
    */
    throw "TODO: reconstruct 0x226ef40";
}
// XP2 pending 0x226ef50
void c6::initialization::StartEra::SetStartingRangedStrengthMinor(int32 startingRangedStrengthMinor) {
    /* XP2 assembly
    0x226ef50: mov    DWORD PTR [rdi+0x54],esi
    0x226ef53: ret
    */
    throw "TODO: reconstruct 0x226ef50";
}
// XP2 pending 0x226ef60
void c6::initialization::StartEra::SetTiles(int32 tiles) {
    /* XP2 assembly
    0x226ef60: mov    DWORD PTR [rdi+0x58],esi
    0x226ef63: ret
    */
    throw "TODO: reconstruct 0x226ef60";
}
// XP2 pending 0x226ef70
void c6::initialization::StartEra::SetYear(int32 year) {
    /* XP2 assembly
    0x226ef70: mov    DWORD PTR [rdi+0x5c],esi
    0x226ef73: ret
    */
    throw "TODO: reconstruct 0x226ef70";
}
// XP2 pending 0x23210e0
void c6::initialization::StartEra::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x23210e0: mov    QWORD PTR [rdi+0x70],rsi
    0x23210e4: ret
    */
    throw "TODO: reconstruct 0x23210e0";
}
// XP2 pending 0x231e540
void c6::initialization::StartEra::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e540: push   r14
    0x231e542: push   rbx
    0x231e543: push   rax
    0x231e544: mov    r14,rsi
    0x231e547: mov    rbx,rdi
    0x231e54a: call   1e3f250 <GameCore::Definition::StartEra::GetTypeName() const@plt>
    0x231e54f: mov    rdi,rbx
    0x231e552: mov    rsi,r14
    0x231e555: mov    rdx,rax
    0x231e558: add    rsp,0x8
    0x231e55c: pop    rbx
    0x231e55d: pop    r14
    0x231e55f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Instance
// XP2 pending 0x2b2f4a0
c6::initialization::Player::~Player() {
    /* XP2 assembly
    0x2b2f4a0: push   rbx
    0x2b2f4a1: mov    rbx,rdi
    0x2b2f4a4: call   1fa05a0 <GameCore::Player::Instance::~Instance()@plt>
    0x2b2f4a9: mov    rdi,rbx
    0x2b2f4ac: pop    rbx
    0x2b2f4ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2b2f4a0";
}
// XP2 pending 0x2cd3630
GameCore::Player::PlayerID c6::initialization::Player::GetComponentID() const {
    /* XP2 assembly
    0x2cd3630: push   rbx
    0x2cd3631: mov    rbx,rdi
    0x2cd3634: mov    esi,DWORD PTR [rsi+0xe0]
    0x2cd363a: xor    edx,edx
    0x2cd363c: mov    ecx,0x12
    0x2cd3641: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2cd3646: mov    rax,rbx
    0x2cd3649: pop    rbx
    0x2cd364a: ret
    */
    throw "TODO: reconstruct 0x2cd3630";
}
// XP2 pending 0x2b31a90
const char * c6::initialization::Player::GetName() const {
    /* XP2 assembly
    0x2b31a90: push   rbx
    0x2b31a91: mov    rbx,rdi
    0x2b31a94: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2b31a99: mov    esi,DWORD PTR [rbx+0xe0]
    0x2b31a9f: mov    rdi,rax
    0x2b31aa2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b31aa7: mov    rdi,rax
    0x2b31aaa: pop    rbx
    0x2b31aab: jmp    1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    */
    throw "TODO: reconstruct 0x2b31a90";
}
// XP2 pending 0x2b31ab0
const char * c6::initialization::Player::GetCivilizationDescription() const {
    /* XP2 assembly
    0x2b31ab0: push   rbx
    0x2b31ab1: mov    rbx,rdi
    0x2b31ab4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2b31ab9: mov    esi,DWORD PTR [rbx+0xe0]
    0x2b31abf: mov    rdi,rax
    0x2b31ac2: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b31ac7: mov    rdi,rax
    0x2b31aca: pop    rbx
    0x2b31acb: jmp    1fb9280 <GameCore::Configuration::Player::Instance::GetCivilizationDescription() const@plt>
    */
    throw "TODO: reconstruct 0x2b31ab0";
}
// XP2 pending 0x2974bb0
GameCore::Player::NameManager & c6::initialization::Player::EditNameManager() {
    /* XP2 assembly
    0x2974bb0: mov    rax,QWORD PTR [rdi+0x6e0]
    0x2974bb7: ret
    */
    throw "TODO: reconstruct 0x2974bb0";
}
// XP2 pending 0x27a30a0
const GameCore::Player::NameManager & c6::initialization::Player::GetNameManager() const {
    /* XP2 assembly
    0x27a30a0: mov    rax,QWORD PTR [rdi+0x6e0]
    0x27a30a7: ret
    */
    throw "TODO: reconstruct 0x27a30a0";
}
// XP2 pending 0x2421ef0
GameCore::Player::WMDs & c6::initialization::Player::EditWMDs() {
    /* XP2 assembly
    0x2421ef0: mov    rax,QWORD PTR [rdi+0x760]
    0x2421ef7: ret
    */
    throw "TODO: reconstruct 0x2421ef0";
}
// XP2 pending 0x208ea40
const GameCore::Player::WMDs & c6::initialization::Player::GetWMDs() const {
    /* XP2 assembly
    0x208ea40: mov    rax,QWORD PTR [rdi+0x760]
    0x208ea47: ret
    */
    throw "TODO: reconstruct 0x208ea40";
}
// XP2 pending 0x24245b0
GameCore::Player::Heroes & c6::initialization::Player::EditHeroes() {
    /* XP2 assembly
    0x24245b0: mov    rax,QWORD PTR [rdi+0x770]
    0x24245b7: ret
    */
    throw "TODO: reconstruct 0x24245b0";
}
// XP2 pending 0x265a690
const GameCore::Player::Heroes & c6::initialization::Player::GetHeroes() const {
    /* XP2 assembly
    0x265a690: mov    rax,QWORD PTR [rdi+0x770]
    0x265a697: ret
    */
    throw "TODO: reconstruct 0x265a690";
}
// XP2 pending 0x1fd02a0
GameCore::Player::Signals & c6::initialization::Player::GetSignals() {
    /* XP2 assembly
    0x1fd02a0: mov    rax,QWORD PTR [rdi+0x7a0]
    0x1fd02a7: ret
    */
    throw "TODO: reconstruct 0x1fd02a0";
}
// XP2 pending 0x2b312f0
bool c6::initialization::Player::RestoreVisualState() {
    /* XP2 assembly
    0x2b312f0: push   r15
    0x2b312f2: push   r14
    0x2b312f4: push   r13
    0x2b312f6: push   r12
    0x2b312f8: push   rbx
    0x2b312f9: sub    rsp,0x10
    0x2b312fd: mov    r14,rdi
    0x2b31300: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2b31305: mov    r15,rax
    0x2b31308: mov    rdi,r15
    0x2b3130b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2b31310: mov    QWORD PTR [rsp+0x8],rax
    0x2b31315: mov    rdi,r15
    0x2b31318: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b3131d: mov    QWORD PTR [rsp],rax
    0x2b31321: lea    rdi,[rsp+0x8]
    0x2b31326: mov    rsi,rsp
    0x2b31329: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b3132e: mov    bl,0x1
    0x2b31330: test   al,al
    0x2b31332: je     2b31375
    0x2b31334: mov    bl,0x1
    0x2b31336: lea    r12,[rsp+0x8]
    0x2b3133b: mov    r13,rsp
    0x2b3133e: xchg   ax,ax
    0x2b31340: mov    rdi,r12
    0x2b31343: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b31348: mov    rdi,rax
    0x2b3134b: call   1e8d1b0 <GameCore::City::Instance::RestoreVisualState()@plt>
    0x2b31350: and    bl,al
    0x2b31352: mov    rdi,r12
    0x2b31355: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b3135a: mov    rdi,r15
    0x2b3135d: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b31362: mov    QWORD PTR [rsp],rax
    0x2b31366: mov    rdi,r12
    0x2b31369: mov    rsi,r13
    0x2b3136c: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31371: test   al,al
    0x2b31373: jne    2b31340
    0x2b31375: mov    rdi,r14
    0x2b31378: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2b3137d: mov    r14,rax
    0x2b31380: mov    rdi,r14
    0x2b31383: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2b31388: mov    QWORD PTR [rsp+0x8],rax
    0x2b3138d: mov    rdi,r14
    0x2b31390: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b31395: mov    QWORD PTR [rsp],rax
    0x2b31399: lea    rdi,[rsp+0x8]
    0x2b3139e: mov    rsi,rsp
    0x2b313a1: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b313a6: test   al,al
    0x2b313a8: je     2b313f5
    0x2b313aa: lea    r15,[rsp+0x8]
    0x2b313af: mov    r12,rsp
    0x2b313b2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b313c0: mov    rdi,r15
    0x2b313c3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b313c8: mov    rdi,rax
    0x2b313cb: call   1ed2ef0 <GameCore::Unit::Instance::RestoreVisualState()@plt>
    0x2b313d0: and    bl,al
    0x2b313d2: mov    rdi,r15
    0x2b313d5: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b313da: mov    rdi,r14
    0x2b313dd: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b313e2: mov    QWORD PTR [rsp],rax
    0x2b313e6: mov    rdi,r15
    0x2b313e9: mov    rsi,r12
    0x2b313ec: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b313f1: test   al,al
    0x2b313f3: jne    2b313c0
    0x2b313f5: mov    eax,ebx
    0x2b313f7: add    rsp,0x10
    0x2b313fb: pop    rbx
    0x2b313fc: pop    r12
    0x2b313fe: pop    r13
    0x2b31400: pop    r14
    0x2b31402: pop    r15
    0x2b31404: ret
    */
    throw "TODO: reconstruct 0x2b312f0";
}
// XP2 pending 0x2b31410
bool c6::initialization::Player::RestoreVisibility() {
    /* XP2 assembly
    0x2b31410: push   r15
    0x2b31412: push   r14
    0x2b31414: push   r13
    0x2b31416: push   r12
    0x2b31418: push   rbx
    0x2b31419: sub    rsp,0x10
    0x2b3141d: mov    r14,rdi
    0x2b31420: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2b31425: mov    r15,rax
    0x2b31428: mov    rdi,r15
    0x2b3142b: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x2b31430: mov    QWORD PTR [rsp+0x8],rax
    0x2b31435: mov    rdi,r15
    0x2b31438: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b3143d: mov    QWORD PTR [rsp],rax
    0x2b31441: lea    rdi,[rsp+0x8]
    0x2b31446: mov    rsi,rsp
    0x2b31449: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b3144e: mov    bl,0x1
    0x2b31450: test   al,al
    0x2b31452: je     2b31495
    0x2b31454: mov    bl,0x1
    0x2b31456: lea    r12,[rsp+0x8]
    0x2b3145b: mov    r13,rsp
    0x2b3145e: xchg   ax,ax
    0x2b31460: mov    rdi,r12
    0x2b31463: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b31468: mov    rdi,rax
    0x2b3146b: call   1f605e0 <GameCore::City::Instance::RestoreVisibility()@plt>
    0x2b31470: and    bl,al
    0x2b31472: mov    rdi,r12
    0x2b31475: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b3147a: mov    rdi,r15
    0x2b3147d: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2b31482: mov    QWORD PTR [rsp],rax
    0x2b31486: mov    rdi,r12
    0x2b31489: mov    rsi,r13
    0x2b3148c: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31491: test   al,al
    0x2b31493: jne    2b31460
    0x2b31495: mov    rdi,r14
    0x2b31498: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2b3149d: mov    r14,rax
    0x2b314a0: mov    rdi,r14
    0x2b314a3: call   1f84760 <GameCore::Player::Units::Begin()@plt>
    0x2b314a8: mov    QWORD PTR [rsp+0x8],rax
    0x2b314ad: mov    rdi,r14
    0x2b314b0: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b314b5: mov    QWORD PTR [rsp],rax
    0x2b314b9: lea    rdi,[rsp+0x8]
    0x2b314be: mov    rsi,rsp
    0x2b314c1: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b314c6: test   al,al
    0x2b314c8: je     2b31515
    0x2b314ca: lea    r15,[rsp+0x8]
    0x2b314cf: mov    r12,rsp
    0x2b314d2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2b314e0: mov    rdi,r15
    0x2b314e3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2b314e8: mov    rdi,rax
    0x2b314eb: call   1f1ab10 <GameCore::Unit::Instance::RestoreVisibility()@plt>
    0x2b314f0: and    bl,al
    0x2b314f2: mov    rdi,r15
    0x2b314f5: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2b314fa: mov    rdi,r14
    0x2b314fd: call   1e9f1d0 <GameCore::Player::Units::End()@plt>
    0x2b31502: mov    QWORD PTR [rsp],rax
    0x2b31506: mov    rdi,r15
    0x2b31509: mov    rsi,r12
    0x2b3150c: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2b31511: test   al,al
    0x2b31513: jne    2b314e0
    0x2b31515: mov    eax,ebx
    0x2b31517: add    rsp,0x10
    0x2b3151b: pop    rbx
    0x2b3151c: pop    r12
    0x2b3151e: pop    r13
    0x2b31520: pop    r14
    0x2b31522: pop    r15
    0x2b31524: ret
    */
    throw "TODO: reconstruct 0x2b31410";
}
// XP2 pending 0x1fceb10
GameCore::AI::CultureAi & c6::initialization::Player::GetCultureAI() {
    /* XP2 assembly
    0x1fceb10: mov    rax,QWORD PTR [rdi+0x660]
    0x1fceb17: ret
    */
    throw "TODO: reconstruct 0x1fceb10";
}
// XP2 pending 0x2020280
GameCore::AI::Diplomatic & c6::initialization::Player::GetDiplomaticAI() {
    /* XP2 assembly
    0x2020280: mov    rax,QWORD PTR [rdi+0x668]
    0x2020287: ret
    */
    throw "TODO: reconstruct 0x2020280";
}
// XP2 pending 0x1fe50a0
GameCore::AI::Economic & c6::initialization::Player::GetEconomicAI() {
    /* XP2 assembly
    0x1fe50a0: mov    rax,QWORD PTR [rdi+0x670]
    0x1fe50a7: ret
    */
    throw "TODO: reconstruct 0x1fe50a0";
}
// XP2 pending 0x2b32ae0
GameCore::AI::Espionage & c6::initialization::Player::GetEspionageAI() {
    /* XP2 assembly
    0x2b32ae0: push   r14
    0x2b32ae2: push   rbx
    0x2b32ae3: push   rax
    0x2b32ae4: mov    r14,rdi
    0x2b32ae7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32aec: mov    rdi,rax
    0x2b32aef: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32af4: mov    rdi,rax
    0x2b32af7: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x2b32afc: mov    rbx,rax
    0x2b32aff: mov    rdi,r14
    0x2b32b02: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32b07: mov    rdi,rbx
    0x2b32b0a: mov    esi,eax
    0x2b32b0c: add    rsp,0x8
    0x2b32b10: pop    rbx
    0x2b32b11: pop    r14
    0x2b32b13: jmp    1ec5ab0 <GameCore::AI::EspionageManager::GetEspionageAi(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2b32ae0";
}
// XP2 pending 0x1fcc8d0
GameCore::AI::GrandStrategic & c6::initialization::Player::GetGrandStrategicAI() {
    /* XP2 assembly
    0x1fcc8d0: mov    rax,QWORD PTR [rdi+0x678]
    0x1fcc8d7: ret
    */
    throw "TODO: reconstruct 0x1fcc8d0";
}
// XP2 pending 0x20204a0
GameCore::AI::Homeland & c6::initialization::Player::GetHomelandAI() {
    /* XP2 assembly
    0x20204a0: mov    rax,QWORD PTR [rdi+0x680]
    0x20204a7: ret
    */
    throw "TODO: reconstruct 0x20204a0";
}
// XP2 pending 0x1fcce80
GameCore::AI::Military & c6::initialization::Player::GetMilitaryAI() {
    /* XP2 assembly
    0x1fcce80: mov    rax,QWORD PTR [rdi+0x688]
    0x1fcce87: ret
    */
    throw "TODO: reconstruct 0x1fcce80";
}
// XP2 pending 0x2b32b60
GameCore::AI::Religious & c6::initialization::Player::GetReligiousAI() {
    /* XP2 assembly
    0x2b32b60: push   r14
    0x2b32b62: push   rbx
    0x2b32b63: push   rax
    0x2b32b64: mov    r14,rdi
    0x2b32b67: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32b6c: mov    rdi,rax
    0x2b32b6f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32b74: mov    rdi,rax
    0x2b32b77: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x2b32b7c: mov    rbx,rax
    0x2b32b7f: mov    rdi,r14
    0x2b32b82: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32b87: mov    rdi,rbx
    0x2b32b8a: mov    esi,eax
    0x2b32b8c: call   1e2ab80 <GameCore::AI::ReligiousManager::GetReligiousAi(GameCore::PlayerTypes)@plt>
    0x2b32b91: add    rsp,0x8
    0x2b32b95: pop    rbx
    0x2b32b96: pop    r14
    0x2b32b98: ret
    */
    throw "TODO: reconstruct 0x2b32b60";
}
// XP2 pending 0x1fcebf0
GameCore::AI::Research & c6::initialization::Player::GetResearchAI() {
    /* XP2 assembly
    0x1fcebf0: mov    rax,QWORD PTR [rdi+0x690]
    0x1fcebf7: ret
    */
    throw "TODO: reconstruct 0x1fcebf0";
}
// XP2 pending 0x2020570
GameCore::AI::Tactical & c6::initialization::Player::GetTacticalAI() {
    /* XP2 assembly
    0x2020570: mov    rax,QWORD PTR [rdi+0x698]
    0x2020577: ret
    */
    throw "TODO: reconstruct 0x2020570";
}
// XP2 pending 0x1fccde0
GameCore::AI::BehaviorTree::Manager & c6::initialization::Player::GetBehaviorTreeManager() {
    /* XP2 assembly
    0x1fccde0: mov    rax,QWORD PTR [rdi+0x6b0]
    0x1fccde7: ret
    */
    throw "TODO: reconstruct 0x1fccde0";
}
// XP2 pending 0x1fcca90
GameCore::AI::Control::Manager & c6::initialization::Player::GetAiControlManager() {
    /* XP2 assembly
    0x1fcca90: mov    rax,QWORD PTR [rdi+0x6b8]
    0x1fcca97: ret
    */
    throw "TODO: reconstruct 0x1fcca90";
}
// XP2 pending 0x2020230
GameCore::AI::Planning::Manager & c6::initialization::Player::EditUnitPlanning() {
    /* XP2 assembly
    0x2020230: mov    rax,QWORD PTR [rdi+0x6a8]
    0x2020237: ret
    */
    throw "TODO: reconstruct 0x2020230";
}
// XP2 pending 0x1fe58f0
const GameCore::AI::Control::Manager & c6::initialization::Player::GetAiControlManager() const {
    /* XP2 assembly
    0x1fe58f0: mov    rax,QWORD PTR [rdi+0x6b8]
    0x1fe58f7: ret
    */
    throw "TODO: reconstruct 0x1fe58f0";
}
// XP2 pending 0x20f31f0
const GameCore::AI::BehaviorTree::Manager & c6::initialization::Player::GetBehaviorTreeManager() const {
    /* XP2 assembly
    0x20f31f0: mov    rax,QWORD PTR [rdi+0x6b0]
    0x20f31f7: ret
    */
    throw "TODO: reconstruct 0x20f31f0";
}
// XP2 pending 0x1fe2580
const GameCore::AI::CultureAi & c6::initialization::Player::GetCultureAI() const {
    /* XP2 assembly
    0x1fe2580: mov    rax,QWORD PTR [rdi+0x660]
    0x1fe2587: ret
    */
    throw "TODO: reconstruct 0x1fe2580";
}
// XP2 pending 0x1fe5110
const GameCore::AI::Diplomatic & c6::initialization::Player::GetDiplomaticAI() const {
    /* XP2 assembly
    0x1fe5110: mov    rax,QWORD PTR [rdi+0x668]
    0x1fe5117: ret
    */
    throw "TODO: reconstruct 0x1fe5110";
}
// XP2 pending 0x208ea90
const GameCore::AI::Economic & c6::initialization::Player::GetEconomicAI() const {
    /* XP2 assembly
    0x208ea90: mov    rax,QWORD PTR [rdi+0x670]
    0x208ea97: ret
    */
    throw "TODO: reconstruct 0x208ea90";
}
// XP2 pending 0x2b32b20
const GameCore::AI::Espionage & c6::initialization::Player::GetEspionageAI() const {
    /* XP2 assembly
    0x2b32b20: push   r14
    0x2b32b22: push   rbx
    0x2b32b23: push   rax
    0x2b32b24: mov    r14,rdi
    0x2b32b27: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32b2c: mov    rdi,rax
    0x2b32b2f: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32b34: mov    rdi,rax
    0x2b32b37: call   1f34de0 <GameCore::AI::GlobalAi::GetEspionageManager()@plt>
    0x2b32b3c: mov    rbx,rax
    0x2b32b3f: mov    rdi,r14
    0x2b32b42: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32b47: mov    rdi,rbx
    0x2b32b4a: mov    esi,eax
    0x2b32b4c: add    rsp,0x8
    0x2b32b50: pop    rbx
    0x2b32b51: pop    r14
    0x2b32b53: jmp    1ec5ab0 <GameCore::AI::EspionageManager::GetEspionageAi(GameCore::PlayerTypes)@plt>
    */
    throw "TODO: reconstruct 0x2b32b20";
}
// XP2 pending 0x1fe23c0
const GameCore::AI::GrandStrategic & c6::initialization::Player::GetGrandStrategicAI() const {
    /* XP2 assembly
    0x1fe23c0: mov    rax,QWORD PTR [rdi+0x678]
    0x1fe23c7: ret
    */
    throw "TODO: reconstruct 0x1fe23c0";
}
// XP2 pending 0x1fe2640
const GameCore::AI::Military & c6::initialization::Player::GetMilitaryAI() const {
    /* XP2 assembly
    0x1fe2640: mov    rax,QWORD PTR [rdi+0x688]
    0x1fe2647: ret
    */
    throw "TODO: reconstruct 0x1fe2640";
}
// XP2 pending 0x2b32ba0
const GameCore::AI::Religious & c6::initialization::Player::GetReligiousAI() const {
    /* XP2 assembly
    0x2b32ba0: push   r14
    0x2b32ba2: push   rbx
    0x2b32ba3: push   rax
    0x2b32ba4: mov    r14,rdi
    0x2b32ba7: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2b32bac: mov    rdi,rax
    0x2b32baf: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2b32bb4: mov    rdi,rax
    0x2b32bb7: call   1e267a0 <GameCore::AI::GlobalAi::GetReligiousManager()@plt>
    0x2b32bbc: mov    rbx,rax
    0x2b32bbf: mov    rdi,r14
    0x2b32bc2: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2b32bc7: mov    rdi,rbx
    0x2b32bca: mov    esi,eax
    0x2b32bcc: call   1e2ab80 <GameCore::AI::ReligiousManager::GetReligiousAi(GameCore::PlayerTypes)@plt>
    0x2b32bd1: add    rsp,0x8
    0x2b32bd5: pop    rbx
    0x2b32bd6: pop    r14
    0x2b32bd8: ret
    */
    throw "TODO: reconstruct 0x2b32ba0";
}
// XP2 pending 0x1fe2560
const GameCore::AI::Research & c6::initialization::Player::GetResearchAI() const {
    /* XP2 assembly
    0x1fe2560: mov    rax,QWORD PTR [rdi+0x690]
    0x1fe2567: ret
    */
    throw "TODO: reconstruct 0x1fe2560";
}
// XP2 pending 0x21269d0
const GameCore::AI::InfluenceMap & c6::initialization::Player::GetInfluenceMap() const {
    /* XP2 assembly
    0x21269d0: mov    rax,QWORD PTR [rdi+0x6c0]
    0x21269d7: ret
    */
    throw "TODO: reconstruct 0x21269d0";
}
// XP2 pending 0x1fcd150
const GameCore::AI::Targets & c6::initialization::Player::GetTargets() const {
    /* XP2 assembly
    0x1fcd150: mov    rax,QWORD PTR [rdi+0x6a0]
    0x1fcd157: ret
    */
    throw "TODO: reconstruct 0x1fcd150";
}
// XP2 pending 0x2b30cd0
void c6::initialization::Player::InitializeAiSystems() {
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
    throw "TODO: reconstruct 0x2b30cd0";
}
#endif // XP2 scaffold

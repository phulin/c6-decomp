#include "Simulation/GameplayNotifications.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "Serialization/GameStream.hpp"
#include "Simulation/TurnEffects.hpp"
#include "Simulation/NotificationFactory.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Simulation/NotificationUpdate.hpp"
#include "Simulation/PlayerDecisions.hpp"
#include "GameCore/Reporting/Notification.hpp"

#include <algorithm>
#include <cstring>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace Simulation {

void NotificationParameters::SetInteger(std::uint32_t key, std::int32_t value) {
    integers[key] = value;
    switch (key) {
    case 0x8c468e3c: location = value; break;
    case 0xf6d3eebb: auto_activate = value != 0; break;
    case 0xc362976f: bypass_severity = value != 0; break;
    case 0x9f1b74c8: group = value; break;
    case 0x6d9142a6: severity = value; break;
    case 0x49ded3a6: check_expiry_on_add = value != 0; break;
    case 0xe43a0cf2: expire_delta = value; break;
    case 0x7e843212: expires_this_turn = value != 0; break;
    case 0x9595d793: expires_next_turn = value != 0; break;
    case 0x8f15b501: can_user_dismiss = value != 0; break;
    case 0x42fc7f19: allow_duplicates = value != 0; break;
    case 0x55c7a3f8: duplicate_key = value; break;
    case 0xf06a2af2: defeated_player = value; break;
    case 0x2c48e22f: request_defeat_session = value != 0; break;
    }
}

}

namespace GameCore::Reporting::Notification {

std::int32_t Instance::Integer(std::uint32_t key) const {
    const auto entry = integers.find(key);
    return entry == integers.end() ? 0 : entry->second;
}

} // namespace GameCore::Reporting::Notification

namespace Simulation {

namespace Reporting {

void RegisterFactory(GameCore::Reporting::Notification::Manager& manager,
                     NotificationFactory* create, std::initializer_list<unsigned> types) {
    auto pool = std::make_shared<GameCore::Reporting::Notification::PoolType>();
    for (const auto type : types) {
        const auto kind = DecisionType(type);
        manager.pools.try_emplace(kind, pool);
        manager.Register(kind, [pool, create](const AutoDecision& definition, const PlayerDecisions& player,
                                             const NotificationRequest& request) {
            return create(pool, definition, player, request);
        });
    }
}

namespace {

struct Overrides {
    const GameCore::Player::ComponentID* target = nullptr;
    const PlotCoord* location = nullptr;
    const std::string* message = nullptr;
    const std::string* summary = nullptr;
    const SavedText* message_text = nullptr;
    const SavedText* summary_text = nullptr;
};

GameCore::Player::ComponentID deliver(const Recipient& to, Type type, Overrides fields,
                           const NotificationParameters* parameters = nullptr,
                           std::initializer_list<const GameCore::Reporting::Value*> values = {}) {
    if (!to.manager.AcceptsNotifications(to.update)) return {};
    NotificationRequest request{.automatic = false, .map = to.map};
    if (parameters) request.parameters = *parameters;
    Data::TypedVariantVectorMap typed;
    for (const auto* item : values) typed.CreateVariant(item->GetKey()) = item->GetValue();
    if (typed.GetSize()) request.values = &typed;
    for (const auto& [key, value] : typed) {
        if (value.GetType() == Data::VariantValueType::dvt_UserType &&
            value.bytes.size() == sizeof(GameCore::Player::ComponentID)) {
            std::uint64_t bits;
            std::memcpy(&bits, value.bytes.data(), sizeof(bits));
            request.parameters.target.emplace(bits);
        } else if (value.GetType() == Data::VariantValueType::dvt_Coord2DInt32 &&
                   value.bytes.size() == sizeof(PlotCoord)) {
            if (key != 0x8c468e3c) throw std::invalid_argument("unsupported notification plot key");
            PlotCoord plot;
            std::memcpy(&plot, value.bytes.data(), sizeof(plot));
            request.parameters.integers.erase(key);
            request.parameters.location = plot;
        } else {
            request.parameters.SetInteger(key, value.AsInt());
        }
    }

    // Unlike the no-argument Send, these entry points create even without a
    // definition. The manager checks the resulting type again before addition.
    const auto found = std::ranges::find(to.definitions, type.kind, &AutoDecision::kind);
    const AutoDecision missing{type.kind, 0, false};
    const auto& definition = found == to.definitions.end() ? missing : *found;
    auto record = to.update.create ? to.update.create(definition, to.player)
                                   : to.manager.Create(definition, to.player, to.update, request);
    if (!record) return {};
    if (fields.target) {
        record->target = *fields.target;
        if (record->promotion) record->promotion->SetTarget(*fields.target);
    }
    if (fields.location) record->SetLocation(*fields.location);
    if (fields.message) record->SetMessage(*fields.message);
    if (fields.summary) record->SetSummary(*fields.summary);
    if (fields.message_text) {
        record->SetMessage(fields.message_text->key);
        record->message_arguments = fields.message_text->arguments;
    }
    if (fields.summary_text) {
        record->SetSummary(fields.summary_text->key);
        record->summary_arguments = fields.summary_text->arguments;
    }
    const bool known = std::ranges::find(to.definitions, static_cast<DecisionType>(record->type),
                                         &AutoDecision::kind) != to.definitions.end();
    return to.manager.Send(std::move(record), known, to.player, to.update, to.effects);
}

} // namespace

// Linux XP2 RVA 0x2d4b390
GameCore::Player::ComponentID Send(const Recipient& to, Type type) {
    return to.manager.Send(type.kind, type.subtype, to.definitions, to.player, to.update, to.effects);
}

// Linux XP2 RVA 0x2d4b3e0
GameCore::Player::ComponentID Send(const Recipient& to, Type type, GameCore::Player::ComponentID target) {
    return deliver(to, type, {&target});
}

// Linux XP2 RVA 0x2d4b510
GameCore::Player::ComponentID Send(const Recipient& to, Type type, GameCore::Player::ComponentID target,
                        const std::string& message, const std::string& summary) {
    return deliver(to, type, {&target, nullptr, &message, &summary});
}

// Linux XP2 RVA 0x2d4b5c0
GameCore::Player::ComponentID Send(const Recipient& to, Type type, GameCore::Player::ComponentID target, PlotCoord location,
                        const std::string& message, const std::string& summary) {
    return deliver(to, type, {&target, &location, &message, &summary});
}

// Linux XP2 RVA 0x2d4b680
GameCore::Player::ComponentID Send(const Recipient& to, Type type, PlotCoord location) {
    return deliver(to, type, {.location = &location});
}

// Linux XP2 RVA 0x2d4b710
GameCore::Player::ComponentID Send(const Recipient& to, Type type, PlotCoord location,
                        const std::string& message, const std::string& summary) {
    return deliver(to, type, {nullptr, &location, &message, &summary});
}

// Linux XP2 RVA 0x2d4bc60
GameCore::Player::ComponentID Send(const Recipient& to, Type type, const std::string& message,
                        const std::string& summary, GameCore::Reporting::Value first) {
    return deliver(to, type, {.message = &message, .summary = &summary}, nullptr, {&first});
}

// Linux XP2 RVA 0x2d4bd80
GameCore::Player::ComponentID Send(const Recipient& to, Type type, const std::string& message,
                        const std::string& summary, GameCore::Reporting::Value first, GameCore::Reporting::Value second) {
    return deliver(to, type, {.message = &message, .summary = &summary}, nullptr, {&first, &second});
}

// Linux XP2 RVA 0x2d4c040
GameCore::Player::ComponentID Send(const Recipient& to, Type type, const std::string& message, const std::string& summary,
                        GameCore::Reporting::Value first, GameCore::Reporting::Value second, GameCore::Reporting::Value third, GameCore::Reporting::Value fourth) {
    return deliver(to, type, {.message = &message, .summary = &summary}, nullptr, {&first, &second, &third, &fourth});
}

// Linux XP2 RVA 0x2d4c1e0
GameCore::Player::ComponentID Send(const Recipient& to, Type type, const NotificationParameters& parameters) {
    return deliver(to, type, {}, &parameters);
}

// Linux XP2 RVA 0x2d4c260
GameCore::Player::ComponentID Send(const Recipient& to, Type type, const std::string& message,
                        const std::string& summary, const NotificationParameters& parameters) {
    return deliver(to, type, {.message = &message, .summary = &summary}, &parameters);
}

} // namespace Reporting
} // namespace Simulation

namespace GameCore::Reporting {

// Linux XP2 RVA 0x2d4b2a0
unsigned int Value::GetKey() const {
    return key;
}

// Linux XP2 RVA 0x2d4c920
Value::~Value() {
    value.Clear();
}

// Linux XP2 RVA 0x2d4c970
Value::Value(unsigned int key, bool input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4c9b0
Value::Value(unsigned int key, int32_t input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4c9f0
Value::Value(unsigned int key, uint32_t input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4ca30
Value::Value(unsigned int key, float input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4ca80
Value::Value(unsigned int key, int64_t input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4cac0
Value::Value(unsigned int key, uint64_t input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4cb00
Value::Value(unsigned int key, const char* input) : key(key) {
    value.Set(input);
}

// Linux XP2 RVA 0x2d4cb40
Value::Value(unsigned int key, const char16_t* input) : key(key) {
    value.Set(input != nullptr);
}

} // namespace GameCore::Reporting

namespace Simulation::Reporting {

template<typename T>
static void set_buffer(Data::TypedVariant& value, Data::VariantValueType type,
                       const T* input, unsigned int count) {
    if (count > 0xffffff || (!input && count)) throw std::invalid_argument("invalid reporting buffer");
    value.type = static_cast<std::uint16_t>(type);
    std::string bytes;
    if (count) bytes.assign(reinterpret_cast<const char*>(input), sizeof(T) * count);
    value.SetValue(sizeof(T), count, std::move(bytes), count ? 0x01000000 : 0);
}

}

namespace GameCore::Reporting {

// Linux XP2 RVA 0x2d4cd70
Value::Value(unsigned int key, const GameCore::Player::ComponentID& target) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_UserType, &target, 1);
}

// Linux XP2 RVA 0x2d4cdd0
Value::Value(unsigned int key, const Simulation::PlotCoord& plot) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_Coord2DInt32, &plot, 1);
}

// Linux XP2 RVA 0x2d4cb90
Value::Value(unsigned int key, const bool* input, unsigned int count) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_Bool, input, count);
}

// Linux XP2 RVA 0x2d4cbe0
Value::Value(unsigned int key, const int32_t* input, unsigned int count) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_Int32, input, count);
}

// Linux XP2 RVA 0x2d4cc30
Value::Value(unsigned int key, const uint32_t* input, unsigned int count) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_UInt32, input, count);
}

// Linux XP2 RVA 0x2d4cc80
Value::Value(unsigned int key, const int64_t* input, unsigned int count) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_Int64, input, count);
}

// Linux XP2 RVA 0x2d4ccd0
Value::Value(unsigned int key, const uint64_t* input, unsigned int count) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_UInt64, input, count);
}

// Linux XP2 RVA 0x2d4cd20
Value::Value(unsigned int key, const float* input, unsigned int count) : key(key) {
    Simulation::Reporting::set_buffer(value, Data::VariantValueType::dvt_Float, input, count);
}

// Linux XP2 RVA 0x2d4ce30
Value::Value(unsigned int key, const Data::TypedVariant& input) : key(key) {
    value = input;
}

// Linux XP2 RVA 0x2d4ce80
Value::Value(unsigned int key, Data::TypedVariant* input) : key(key) {
    if (input) {
        value = std::move(*input);
        input->Clear();
    }
}

// Linux XP2 RVA 0x2d4b2b0
const Data::TypedVariant& Value::GetValue() const { return value; }

} // namespace GameCore::Reporting

namespace GameCore::Reporting::Notification {

static Player::ComponentID send_to_player(PlayerTypes player, Type type, Simulation::Reporting::Overrides fields,
                                           std::initializer_list<const Value*> values) {
    auto* context = Context::Globals::GetContext();
    if (!context) return {};
    auto& stream = context->GetStream();
    const int id = int(player);
    auto& slots = stream.turns.notifications;
    if (unsigned(id) >= slots.size() || !slots[id]) return {};
    const auto& slot = *slots[id];
    auto decisions = slot.decisions;
    decisions.player = id;
    decisions.turn = stream.game.GetCurrentGameTurn();
    return Simulation::Reporting::deliver(
        {slot.manager, decisions, slot.update, slot.effects, slot.update.automatic, stream.game.GetMap()},
        {Simulation::DecisionType(type.m_hType), type.m_hSubType}, fields, nullptr, values);
}

Simulation::Initialization::Initializer* ActiveGame() {
    auto* context = Context::Globals::GetContext();
    return context ? &context->GetStream().game : nullptr;
}

// Preserve the host's localization inputs for the same submission paths as
// the string overloads. A hidden hero supplies an empty parameter map.
Player::ComponentID Send(PlayerTypes player, Type type, const Simulation::SavedText& message,
                         const Simulation::SavedText& summary) {
    return send_to_player(player, type, {.message_text = &message, .summary_text = &summary}, {});
}

Player::ComponentID Send(PlayerTypes player, Type type, const Simulation::SavedText& message,
                         const Simulation::SavedText& summary, const Value& first, const Value& second) {
    return send_to_player(player, type, {.message_text = &message, .summary_text = &summary}, {&first, &second});
}

Player::ComponentID Send(PlayerTypes player, Type type, const Simulation::PlotCoord& location,
                         const Simulation::SavedText& message, const Simulation::SavedText& summary) {
    return send_to_player(player, type, {.location = &location, .message_text = &message, .summary_text = &summary}, {});
}

// Linux XP2 RVA 0x2d4b8a0
Player::ComponentID Send(PlayerTypes player, Type type, const Value& first, const Value& second) {
    return send_to_player(player, type, {}, {&first, &second});
}

// Linux XP2 RVA 0x2d4b9b0
Player::ComponentID Send(PlayerTypes player, Type type, const Value& first, const Value& second, const Value& third) {
    return send_to_player(player, type, {}, {&first, &second, &third});
}

} // namespace GameCore::Reporting::Notification

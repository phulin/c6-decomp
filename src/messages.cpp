#include "c6/messages.hpp"

#include "c6/city_command_requests.hpp"
#include "c6/city_operation_requests.hpp"
#include "c6/civics_commands.hpp"
#include "c6/deal_messages.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/player_operation_requests.hpp"
#include "c6/starting_grants.hpp"
#include "c6/unit_commands.hpp"
#include "c6/unit_operations.hpp"
#include "c6/victory.hpp"

#include <algorithm>
#include <array>
#include <stdexcept>

namespace c6 {
namespace wire = message_stream;

namespace {
// Linux XP2 RVA 0x20030c0
void WritePlayer(std::ostream& out, std::int32_t id) { wire::Write(out, id); }

// Linux XP2 RVA 0x1fe5ca0
void ReadPlayer(std::istream& in, std::int32_t& id) { wire::Read(in, id); }

// Linux XP2 RVA 0x2d28090
void WriteReason(std::ostream& out, std::uint32_t reason) { wire::Write(out, reason); }

// Linux XP2 RVA 0x2d280b0
void ReadReason(std::istream& in, std::uint32_t& reason) { wire::Read(in, reason); }
} // namespace

// Linux XP2 RVA 0x2d27a80
PlayerTurnComplete::PlayerTurnComplete() noexcept : player(-1), reason(0xb6fa1284) {}

// Linux XP2 RVA 0x2d27ac0
PlayerTurnComplete::PlayerTurnComplete(std::int32_t id) noexcept : player(id), reason(0xb6fa1284) {}

// Linux XP2 RVA 0x2d27b00
PlayerTurnComplete::PlayerTurnComplete(std::int32_t id, std::uint32_t why) noexcept
    : player(id), reason(why) {}

// Linux XP2 RVA 0x2d27b40
void PlayerTurnComplete::Init(std::int32_t id, std::uint32_t why) noexcept {
    player = id;
    reason = why;
}

// Linux XP2 RVA 0x2d28000
void PlayerTurnComplete::PutInBufferBody(std::ostream& out) const {
    WritePlayer(out, player);
    WriteReason(out, reason);
}

// Linux XP2 RVA 0x2d28030
void PlayerTurnComplete::SetFromBufferBody(std::istream& in) {
    ReadPlayer(in, player);
    ReadReason(in, reason);
}

// Linux XP2 RVA 0x2d28080
std::string_view PlayerTurnComplete::GetInstanceName() { return "PlayerTurnComplete"; }

// Linux XP2 RVA 0x2d280f0
std::unique_ptr<PlayerTurnComplete> PlayerTurnComplete::CreateMessage() {
    return std::make_unique<PlayerTurnComplete>();
}

// Linux XP2 RVA 0x2d28130
bool PlayerTurnComplete::GetUnreadiesTurn() const noexcept { return false; }

// Linux XP2 RVA 0x2d23230
GameTurnComplete::GameTurnComplete() noexcept : player(-1) {}

// Linux XP2 RVA 0x2d232a0
void GameTurnComplete::Init(std::int32_t id) noexcept { player = id; }

// Linux XP2 RVA 0x2d23310
void GameTurnComplete::PutInBufferBody(std::ostream& out) const { WritePlayer(out, player); }

// Linux XP2 RVA 0x2d23320
void GameTurnComplete::SetFromBufferBody(std::istream& in) { ReadPlayer(in, player); }

// Linux XP2 RVA 0x2d23350
std::string_view GameTurnComplete::GetInstanceName() { return name; }

// Linux XP2 RVA 0x2d23380
std::unique_ptr<GameTurnComplete> GameTurnComplete::CreateMessage() {
    return std::make_unique<GameTurnComplete>();
}

// Linux XP2 RVA 0x2d28470
void PlayerTurnUnready::PutInBufferBody(std::ostream& out) const { WritePlayer(out, player); }

// Linux XP2 RVA 0x2d28480
void PlayerTurnUnready::SetFromBufferBody(std::istream& in) { ReadPlayer(in, player); }

// Linux XP2 RVA 0x2d284b0
std::string_view PlayerTurnUnready::GetInstanceName() { return "PlayerTurnUnready"; }

// Linux XP2 RVA 0x2d284e0
std::unique_ptr<PlayerTurnUnready> PlayerTurnUnready::CreateMessage() {
    return std::make_unique<PlayerTurnUnready>();
}
} // namespace c6

namespace c6::messages {

// Linux XP2 RVA 0x281b720
bool PauseState::IsPaused() const { return paused; }

// Linux XP2 RVA 0x2661df0
void PauseState::SetPaused(bool value) {
    paused = value;
    if (changed) changed(0x562fd140, value);
}

// Linux XP2 RVA 0x2d230d0
GamePaused::GamePaused() : paused(false) {}

// Linux XP2 RVA 0x2d23100
GamePaused::GamePaused(bool value) : paused(value) {}

// Linux XP2 RVA 0x2d23140
void GamePaused::Execute(PauseState& state) const {
    if (state.IsPaused() != paused) state.SetPaused(paused);
}

// Linux XP2 RVA 0x2d23170
void GamePaused::PutInBufferBody(std::ostream& out) const { wire::Write(out, paused); }

// Linux XP2 RVA 0x2d23180
void GamePaused::SetFromBufferBody(std::istream& in) { wire::Read(in, paused); }

// Linux XP2 RVA 0x2d231b0
std::string_view GamePaused::GetInstanceName() { return "GamePaused"; }

// Linux XP2 RVA 0x2d231e0
std::unique_ptr<GamePaused> GamePaused::CreateMessage() { return std::make_unique<GamePaused>(); }

// Linux XP2 RVA 0x2d23220
bool GamePaused::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d26fb0
PlayerRetire::PlayerRetire() : player(-1) {}

// Linux XP2 RVA 0x2d26fe0
PlayerRetire::PlayerRetire(Id id) : player(id) {}

// Linux XP2 RVA 0x2d27020
void PlayerRetire::Init(Id id) { player = id; }

// Linux XP2 RVA 0x2d27030
void PlayerRetire::Execute(victory::VictoryManager& manager) const {
    if (Hash(player) < 64) manager.RetirePlayer(player);
}

// Linux XP2 RVA 0x2d27060
void PlayerRetire::PutInBufferBody(std::ostream& out) const { WritePlayer(out, player); }

// Linux XP2 RVA 0x2d27070
void PlayerRetire::SetFromBufferBody(std::istream& in) { ReadPlayer(in, player); }

// Linux XP2 RVA 0x2d270a0
std::string_view PlayerRetire::GetInstanceName() { return "PlayerRetire"; }

// Linux XP2 RVA 0x2d270d0
std::unique_ptr<PlayerRetire> PlayerRetire::CreateMessage() { return std::make_unique<PlayerRetire>(); }

// Linux XP2 RVA 0x2d27110
bool PlayerRetire::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d233d0
GameUpdate::GameUpdate() = default;

// Linux XP2 RVA 0x2d23400
GameUpdate::GameUpdate(Id id, bool allow_advance, Hash updates) {
    Init(id, allow_advance, updates);
}

// Linux XP2 RVA 0x2d23450
void GameUpdate::Init(Id id, bool allow_advance, Hash updates) {
    player = id;
    count = std::max(1u, updates);
    force = allow_advance;
}

// Linux XP2 RVA 0x2d23470
void GameUpdate::Execute(Processor& processor, TurnEffects& effects,
                         const std::function<void(Hash)>& notify) const {
    if (!processor.NeedsTurnAdvance() || force)
        for (auto n = count; n; --n) processor.GameUpdate(effects);
    if (notify) notify(0xb186b9fb);
}

// Linux XP2 RVA 0x2d236b0
void GameUpdate::PutInBufferBody(std::ostream& out) const {
    wire::Write(out, player);
    wire::Write(out, count);
    wire::Write(out, force);
}

// Linux XP2 RVA 0x2d236f0
void GameUpdate::SetFromBufferBody(std::istream& in) {
    wire::Read(in, player);
    wire::Read(in, count);
    wire::Read(in, force);
}

// Linux XP2 RVA 0x2d23760
std::string_view GameUpdate::GetInstanceName() { return "GameUpdate"; }

// Linux XP2 RVA 0x2d23790
std::unique_ptr<GameUpdate> GameUpdate::CreateMessage() { return std::make_unique<GameUpdate>(); }

// Linux XP2 RVA 0x2d237d0
bool GameUpdate::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d27770
PlayerSwap::PlayerSwap() = default;

// Linux XP2 RVA 0x2d277b0
PlayerSwap::PlayerSwap(Id player, Id other)
    : player(player), other(other) {}

// Linux XP2 RVA 0x2d277f0
void PlayerSwap::Execute(Session& session) const {
    if (Hash(player) >= 64 || Hash(other) >= 64) return;
    auto& slots = session.turns.slot_status;
    const auto first = slots[player], second = slots[other];
    if (first == 4 && second != 4 && second != 3) {
        slots[other] = 3;
    } else if (second == 4 && first != 4 && first != 3) {
        slots[player] = 3;
    } else {
        slots[other] = first;
        slots[player] = second;
    }
    if (session.slot_changed) {
        session.slot_changed(player);
        session.slot_changed(other);
    }
    if (session.connection) {
        session.connection(player, true);
        session.connection(other, true);
    }
    session.turns.GameUpdate(session.effects);
}

// Linux XP2 RVA 0x2d27980
void PlayerSwap::PutInBufferBody(std::ostream& out) const {
    WritePlayer(out, player);
    WritePlayer(out, other);
}

// Linux XP2 RVA 0x2d279b0
void PlayerSwap::SetFromBufferBody(std::istream& in) {
    ReadPlayer(in, player);
    ReadPlayer(in, other);
}

// Linux XP2 RVA 0x2d27a00
std::string_view PlayerSwap::GetInstanceName() { return "PlayerSwap"; }

// Linux XP2 RVA 0x2d27a30
std::unique_ptr<PlayerSwap> PlayerSwap::CreateMessage() { return std::make_unique<PlayerSwap>(); }

// Linux XP2 RVA 0x2d27a70
bool PlayerSwap::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d27120
PlayerSnapshotStatus::PlayerSnapshotStatus() = default;

// Linux XP2 RVA 0x2d27160
PlayerSnapshotStatus::PlayerSnapshotStatus(Id player, bool active, Id snapshot, bool flag)
    : player(player), active(active), snapshot(snapshot), flag(flag) {}

// Linux XP2 RVA 0x2d271c0
void PlayerSnapshotStatus::Execute(Session& session) const {
    if (Hash(player) >= 64 || !session.turns.network_multiplayer) return;
    if (active && Hash(snapshot) > 2) return;
    if (player == session.turns.local_player || !session.notify) return;
    const Hash type = !active ? 0x32adab1e : snapshot == 1 ? 0x8578b1f0 : 0x15d8627a;
    session.notify(type, player);
}

// Linux XP2 RVA 0x2d275e0
void PlayerSnapshotStatus::PutInBufferBody(std::ostream& out) const {
    WritePlayer(out, player);
    wire::Write(out, snapshot);
    wire::Write(out, active);
    wire::Write(out, flag);
}

// Linux XP2 RVA 0x2d27630
void PlayerSnapshotStatus::SetFromBufferBody(std::istream& in) {
    ReadPlayer(in, player);
    wire::Read(in, snapshot);
    wire::Read(in, active);
    wire::Read(in, flag);
}

// Linux XP2 RVA 0x2d276b0
std::string_view PlayerSnapshotStatus::GetInstanceName() { return "PlayerSnapshotStatus"; }

// Linux XP2 RVA 0x2d27720
std::unique_ptr<PlayerSnapshotStatus> PlayerSnapshotStatus::CreateMessage() { return std::make_unique<PlayerSnapshotStatus>(); }

// Linux XP2 RVA 0x2d27760
bool PlayerSnapshotStatus::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d264f0
PlayerConnectionChange::PlayerConnectionChange() = default;

// Linux XP2 RVA 0x2d26530
PlayerConnectionChange::PlayerConnectionChange(Id player, bool connected, bool flag)
    : player(player), connected(connected), flag(flag) {}

// Linux XP2 RVA 0x2d26580
void PlayerConnectionChange::Execute(Session& session) const {
    if (Hash(player) >= 64) return;
    auto& status = session.turns.slot_status[player];
    if (connected) {
        if (status != 4) {
            status = 3;
            if (session.slot_changed) session.slot_changed(player);
        }
        if (session.notify) session.notify(0xab88859d, player);
    } else {
        if (status == 4 || status == 1) return;
        if (session.notify) session.notify(flag ? 0xabd3c7ba : 0xe282348f, player);
        status = 1;
        if (session.slot_changed) session.slot_changed(player);
    }
    if (session.event) session.event(connected ? 0x7ecbee7d : 0x77d72c0d, player);
    if (session.connection) session.connection(player, connected);
    TriggerAIUpdate(session);
}

// Linux XP2 RVA 0x2d26ac0
void PlayerConnectionChange::TriggerAIUpdate(Session& session) const {
    if (!session.turns.IsNewTurn()) session.turns.GameUpdate(session.effects);
}

// Linux XP2 RVA 0x2d26ae0
void PlayerConnectionChange::PutInBufferBody(std::ostream& out) const {
    WritePlayer(out, player);
    wire::Write(out, connected);
    wire::Write(out, flag);
}

// Linux XP2 RVA 0x2d26b20
void PlayerConnectionChange::SetFromBufferBody(std::istream& in) {
    ReadPlayer(in, player);
    wire::Read(in, connected);
    wire::Read(in, flag);
}

// Linux XP2 RVA 0x2d26b90
std::string_view PlayerConnectionChange::GetInstanceName() { return "PlayerConnectionChange"; }

// Linux XP2 RVA 0x2d26bc0
std::unique_ptr<PlayerConnectionChange> PlayerConnectionChange::CreateMessage() { return std::make_unique<PlayerConnectionChange>(); }

// Linux XP2 RVA 0x2d26c00
bool PlayerConnectionChange::GetUnreadiesTurn() const { return false; }

// Linux XP2 RVA 0x2d21360
BaseMessage::BaseMessage(Hash type, std::string_view text) : hash(type), name(text) {}

// Linux XP2 RVA 0x2d25040
Hash BaseMessage::GetHash() const { return hash; }

// Linux XP2 RVA 0x2d25ba0
MessageEntry::MessageEntry() = default;

// Linux XP2 RVA 0x2d26300
MessageEntry::MessageEntry(const MessageEntry&) = default;

// Linux XP2 RVA 0x2d23910
void Manager::Initialize() {
    Uninitialize();
    RegisterMessage(PlayerRetire{});
    RegisterMessage(PlayerTurnComplete{});
    RegisterMessage(GameTurnComplete{});
    RegisterMessage(PlayerTurnUnready{});
    RegisterMessage(skip_turn::UnitOperation{});
    RegisterMessage(unit_commands::UnitCommand{});
    RegisterMessage(city_operations::Message{});
    RegisterMessage(city_command_requests::Message{});
    RegisterMessage(player_operations::Message{});
    RegisterMessage(civics_commands::Message{});
    RegisterMessage(DiplomacyStatement{});
    RegisterMessage(DiplomacySession{});
    RegisterMessage(DiplomacyAction{});
    empty_deals = std::make_shared<deals::Context>();
    RegisterMessage(deal_messages::DiplomacyDeal{*empty_deals}, *empty_deals);
    RegisterMessage(PlayerConnectionChange{});
    RegisterMessage(PlayerSwap{});
    RegisterMessage(PlayerSnapshotStatus{});
    RegisterMessage(GameUpdate{});
    RegisterMessage(GamePaused{});
}

// Linux XP2 RVA 0x2d23c80
void Manager::Uninitialize() {
    while (!handlers.empty()) handlers.erase(handlers.begin());
    empty_deals.reset();
    executing = false;
    pending.clear();
    recorded.clear();
    recording = playback = header_written = can_play = false;
}

// A deal carries a reference to its rules and players. The game supplies
// this context after setup, before any packets can be delivered.
deal_messages::DiplomacyDeal& Manager::DealMessage(deals::Context& context) {
    using Deal = deal_messages::DiplomacyDeal;
    auto& slot = handlers.at(Deal::type);
    if (&GetMessage<Deal>(Deal::type).proposal.context != &context) {
        slot = {std::shared_ptr<Deal>(Deal::CreateMessage(context)), {}};
        empty_deals.reset();
    }
    return GetMessage<Deal>(Deal::type);
}

// Linux XP2 RVA 0x2d243c0
void Manager::ReceiveMessage(Id, std::istream& in) {
    Hash hash;
    wire::Read(in, hash);
    in.seekg(0);
    const auto it = handlers.find(hash);
    if (it == handlers.end()) return;
    const auto& handler = it->second.receiver;
    if (!handler.read || !handler.execute) throw std::logic_error("unbound message receiver");
    handler.read(in);
    executing = true;
    struct Reset {
        bool& flag;
        ~Reset() { flag = false; }
    } reset{executing};
    handler.execute();
}

// Linux XP2 RVA 0x2d246a0
void Manager::QueueMessage(Id sender, std::string_view bytes) {
    if (bytes.empty()) return;
    auto& entry = pending.emplace_back();
    entry.sender = sender;
    entry.bytes = bytes;
    can_play = false;
    if (!recording) return;
    recorded.push_back(entry);
    std::ostringstream out;
    if (!header_written) {
        WriteRecordQueueHeader(out);
        header_written = true;
    }
    WriteLastRecordQueueEntry(out);
    if (record_chunk) record_chunk(out.view());
}

// Linux XP2 RVA 0x2d248a0
void Manager::ProcessMessages() {
    while (!pending.empty()) {
        const auto& entry = pending.front();
        std::istringstream in(entry.bytes);
        ReceiveMessage(entry.sender, in);
        pending.pop_front();
        if (signal) signal(0x9ea4c222);
    }
}

// Linux XP2 RVA 0x2d24980
bool Manager::HasPendingMessages() const {
    return !pending.empty() || (playback && !recorded.empty());
}

// Linux XP2 RVA 0x2d249c0
bool Manager::IsExecutingMessage() const { return executing; }

// Linux XP2 RVA 0x2d249d0
bool Manager::IsRecording() const { return recording; }

// Linux XP2 RVA 0x2d249e0
void Manager::SetRecording(bool value, Id turn) {
    if (recording == value) return;
    recording = value;
    if (recording && recording_started) recording_started(turn);
}

// Linux XP2 RVA 0x2d24a20
void Manager::ClearRecordingQueue() { recorded.clear(); }

// Linux XP2 RVA 0x2d24a30
bool Manager::IsPlayback() const { return playback; }

// Linux XP2 RVA 0x2d24a40
bool Manager::SetPlayback(bool value) {
    if (playback == value) return false;
    playback = value;
    if (playback) {
        pending.insert(pending.end(), recorded.begin(), recorded.end());
        recorded.clear();
    }
    return true;
}

// Linux XP2 RVA 0x2d24ae0
bool Manager::HasPlayback() const { return can_play && !recorded.empty(); }

// Linux XP2 RVA 0x2d24840
bool Manager::WriteRecordQueueHeader(std::ostream& out) {
    wire::Write(out, Hash{1});
    wire::Write(out, UINT32_MAX);
    return true;
}

// Linux XP2 RVA 0x2d24bf0
void WriteRecordQueueEntry(std::ostream& out, const MessageEntry& entry) {
    wire::Write(out, entry.sender);
    wire::Write(out, entry.extra);
    wire::Write(out, Hash(entry.bytes.size()));
    out.write(entry.bytes.data(), entry.bytes.size());
    if (!out) throw std::runtime_error("record write failed");
}

// Linux XP2 RVA 0x2d24880
bool Manager::WriteLastRecordQueueEntry(std::ostream& out) const {
    if (recorded.empty()) return false;
    WriteRecordQueueEntry(out, recorded.back());
    return true;
}

// Linux XP2 RVA 0x2d24b10
bool Manager::WriteRecordQueue(std::ostream& out) const {
    wire::Write(out, Hash{1});
    wire::Write(out, Hash(recorded.size()));
    for (const auto& entry : recorded) WriteRecordQueueEntry(out, entry);
    return true;
}

// Linux XP2 RVA 0x2d24c60
bool Manager::ReadRecordQueue(std::istream& in) {
    Hash version, count;
    wire::Read(in, version);
    if (version > 1) return false;
    wire::Read(in, count);
    const bool to_end = count == UINT32_MAX;
    while (to_end ? in.peek() != std::char_traits<char>::eof() : count != 0) {
        MessageEntry entry;
        Hash size;
        wire::Read(in, entry.sender);
        wire::Read(in, entry.extra);
        wire::Read(in, size);
        std::array<char, 4096> buffer;
        while (size) {
            const auto n = std::min<Hash>(size, buffer.size());
            if (!in.read(buffer.data(), n)) throw std::runtime_error("short message record");
            entry.bytes.append(buffer.data(), n);
            size -= n;
        }
        recorded.push_back(entry);
        if (!to_end) --count;
    }
    can_play = true;
    return true;
}

// Linux XP2 RVA 0x2d24e40
void Manager::OnSaveComplete(bool success) {
    if (success) {
        header_written = false;
        ClearRecordingQueue();
    }
}

void Manager::Bind(Hash type, Receiver receiver) {
    handlers.at(type).receiver = std::move(receiver);
}

namespace {
struct CityCommandReader {
    const CityCommandRegistry& registry;
    void SetFromBufferBody(std::istream& in, city_command_requests::Message& message) const {
        message.SetFromBufferBody(in, registry);
    }
};
} // namespace

void Manager::BindTurns(Processor& turns, TurnEffects& effects, std::function<bool()> paused) {
    BindMessage<PlayerTurnComplete>(PlayerTurnComplete::type, Codec{}, [&turns, &effects, paused](const auto& command) {
        command.Execute(turns, paused && paused(), effects);
    });
    BindMessage<PlayerTurnUnready>(PlayerTurnUnready::type, Codec{}, [&turns, &effects](const auto& command) {
        command.Execute(turns, effects);
    });
    BindMessage<GameTurnComplete>(GameTurnComplete::type, Codec{}, [&turns, &effects](const auto& command) {
        command.Execute(turns, effects);
    });
    BindMessage<GameUpdate>(GameUpdate::type, Codec{}, [this, &turns, &effects](const auto& command) {
        command.Execute(turns, effects, signal);
    });
}

void Manager::BindUnitOperations(const unit_operations::Cache& cache, std::function<bool(Id)> valid_owner) {
    BindMessage<skip_turn::UnitOperation>(0x8c0f3f36, unit_operations::Codec{cache.registry},
        [&cache, valid_owner](const auto& command) { command.Execute(valid_owner, cache.find); });
}

void Manager::BindUnitCommands(const unit_commands::Codec& codec, const unit_commands::Cache& cache) {
    BindMessage<unit_commands::UnitCommand>(0x493830af, codec,
        [&cache](const auto& command) { command.Execute(cache); });
}

void Manager::BindCityOperations(const city_operations::Codec& codec,
                                 const city_operations::Cache& cache) {
    BindMessage<city_operations::Message>(0x7ce9adc2, codec,
        [&cache](const auto& command) { command.Execute(cache); });
}

void Manager::BindCityCommands(const city_command_requests::World& world) {
    BindMessage<city_command_requests::Message>(city_command_requests::Message::type, CityCommandReader{world.handlers},
        [&world](const auto& command) { command.Execute(world); });
}
void Manager::BindPlayerOperations(std::function<const player_operations::Manager*(Id)> find) {
    BindMessage<player_operations::Message>(player_operations::Message::type, Codec{}, [find = std::move(find)](const auto& command) {
        if (Hash(command.owner) >= 64) return;
        if (auto* player = find(command.owner)) command.Execute(*player);
    });
}

void Manager::BindSession(Session& session) {
    const auto execute = [&session](const auto& command) { command.Execute(session); };
    BindMessage<PlayerConnectionChange>(PlayerConnectionChange::type, Codec{}, execute);
    BindMessage<PlayerSwap>(PlayerSwap::type, Codec{}, execute);
    BindMessage<PlayerSnapshotStatus>(PlayerSnapshotStatus::type, Codec{}, execute);
}

void Manager::BindPause(PauseState& state) {
    BindMessage<GamePaused>(GamePaused::type, Codec{}, [&state](const auto& command) { command.Execute(state); });
}

void Manager::BindRetirement(victory::VictoryManager& victory) {
    BindMessage<PlayerRetire>(PlayerRetire::type, Codec{}, [&victory](const auto& command) { command.Execute(victory); });
}

bool Context::PlayerDecisionReady(Id player) const {
    const bool pending = HasPendingMessages();
    return turns.PlayerDecisionReady(player, pending, turns.IsAiProcessing(effects));
}

bool Context::RequestEndTurnIfReady(Id player) {
    if (!PlayerDecisionReady(player) || IsWorldBuilderActive()) return false;
    RequestAction(action::end_turn, player);
    return true;
}

// Linux XP2 RVA 0x2c7d310
void Context::ReceiveMessage(Id sender, std::istream& in) {
    manager.ReceiveMessage(sender, in);
}

// Linux XP2 RVA 0x2c7d320
void Context::QueueMessage(Id sender, std::string_view bytes) {
    manager.QueueMessage(sender, bytes);
}

// Linux XP2 RVA 0x2c7d330
void Context::ProcessMessages() { manager.ProcessMessages(); }

// Linux XP2 RVA 0x2c7d340
bool Context::HasPendingMessages() const { return manager.HasPendingMessages(); }

// Linux XP2 RVA 0x2c7d350
bool Context::SetMessageRecording(bool enabled) {
    const bool previous = manager.IsRecording();
    manager.SetRecording(enabled, turns.turn);
    return previous;
}

// Linux XP2 RVA 0x2c7d370
bool Context::IsMessageRecording() const { return manager.IsRecording(); }

// Linux XP2 RVA 0x2c7d380
bool Context::SetMessagePlayback(bool enabled) {
    const bool previous = manager.IsPlayback();
    manager.SetPlayback(enabled);
    return previous;
}

// Linux XP2 RVA 0x2c7d3a0
bool Context::IsMessagePlayback() const { return manager.IsPlayback(); }

// Linux XP2 RVA 0x2c7d3b0
bool Context::HasMessagesToPlayback() const { return manager.HasPlayback(); }

// Linux XP2 RVA 0x2c7d3c0
bool Context::LoadMessageRecorderState(std::istream& in) {
    return manager.ReadRecordQueue(in);
}

// Linux XP2 RVA 0x2c7e490
bool Context::Update(bool skip) {
    if (!skip) turns.autoplay.Update(turns, effects.autoplay_effects);
    return false;
}

namespace {
// The host models char arrays as strings or as bytes with an embedded NUL.
std::string action_text(const player_operations::Value& value) {
    if (auto* text = std::get_if<std::string>(&value)) return text->c_str();
    if (auto* bytes = std::get_if<std::vector<std::uint8_t>>(&value))
        return {bytes->begin(), std::ranges::find(*bytes, 0)};
    return {};
}
} // namespace

// Linux XP2 RVA 0x2d57dc0
Hash GetNumberOrHash(const player_operations::Value* value) {
    if (!value) return 0;
    if (auto number = std::get_if<Hash>(value)) return *number;
    const auto text = action_text(*value);
    return text.empty() ? 0 : initialization::MakeHash(text.c_str());
}

// Linux XP2 RVA 0x2d5e250
bool IsWorldBuilderActive(const initialization::Configuration* config) noexcept {
    return config && config->IsWorldBuilderEditor();
}

// Linux XP2 RVA 0x2c7d420
bool Context::IsWorldBuilderActive() const noexcept {
    const auto* config = effects.autoplay_effects.config;
    return config ? messages::IsWorldBuilderActive(config) : world_builder;
}

// Linux XP2 RVA 0x2c7d490
void Context::RequestAction(Hash type, Id player) { RequestAction(type, player, {}); }

// Linux XP2 RVA 0x2c7d4f0
void Context::RequestAction(Hash type, Id player, const player_operations::Parameters& parameters) {
    if (IsWorldBuilderActive()) return;
    const Id supplied = player;
    if (player == -1) player = turns.local_player;
    const auto number = [&](Hash key, Hash fallback = 0) {
        const auto entry = parameters.find(key);
        if (entry == parameters.end()) return fallback;
        if (auto value = std::get_if<Hash>(&entry->second)) return *value;
        return Hash{0}; // Array variants convert to zero, even when a default is nonzero.
    };
    switch (type) {
    case action::end_turn: {
        const auto entry = parameters.find(action::subtype);
        const auto reason = entry == parameters.end() ? 0xb6fa1284u : GetNumberOrHash(&entry->second);
        BroadcastMessage(PlayerTurnComplete{player, reason});
        break;
    }
    case action::unready:
        if (turns.RequestTurnUnready(player, 0xd60b7e54, effects))
            BroadcastMessage(PlayerTurnUnready{player});
        break;
    case action::retire:
        BroadcastMessage(PlayerRetire{player});
        break;
    case action::pause:
        BroadcastMessage(GamePaused{bool(number(action::paused))});
        break;
    case action::update:
        BroadcastMessage(GameUpdate{player, bool(number(action::force)), number(action::count, 1)});
        break;
    case action::swap:
        BroadcastMessage(PlayerSwap{player, Id(number(action::other_player, -1))});
        break;
    case action::connect:
        BroadcastMessage(PlayerConnectionChange{player, true, false});
        break;
    case action::disconnect:
        BroadcastMessage(PlayerConnectionChange{player, false, bool(number(action::disconnect_flag))});
        break;
    case action::begin_snapshot:
        BroadcastMessage(PlayerSnapshotStatus{player, true, Id(number(action::snapshot_type, 2)),
                                              bool(number(action::snapshot_flag))});
        break;
    case action::end_snapshot:
        BroadcastMessage(PlayerSnapshotStatus{player, false, -1, false});
        break;
    case action::host_migration:
        if (notify) notify({0xb6299d35, turns.local_player});
        break;
    case action::host_changed:
        if (supplied != -1 && notify) notify({0x48f3b58c, turns.local_player, supplied});
        break;
    case action::mod_status: {
        const Id downloaded = number(action::downloaded);
        const Id total = number(action::total);
        if (notify) notify({0x22b21ce1, turns.local_player, supplied, downloaded, total});
        break;
    }
    case action::cloud_status:
    case action::cloud_unseen_complete: {
        const auto entry = parameters.find(action::cloud_name);
        const auto name = entry == parameters.end() ? std::string{} : action_text(entry->second);
        const bool status = type == action::cloud_status;
        action::Notice notice{status ? 0xd3e96b9du : 0xf089a5f9u, turns.local_player};
        if (status) {
            switch (number(action::cloud_kind)) {
            case 1: notice.cloud = action::Notice::Cloud::your_turn; break;
            case 2: notice.cloud = action::Notice::Cloud::game_ready; break;
            }
        } else {
            notice.player = supplied;
        }
        notice.parameters.set({0xb7e81d78, number(action::cloud_id, UINT32_MAX), {}, true});
        notice.parameters.set({0xca3a1440, name});
        if (notify) notify(notice);
        break;
    }
    default:
        break;
    }
}

} // namespace c6::messages

#if 0 // XP2 scaffold
// GameCore::Exports::Context
// XP2 pending 0x2c7c760
c6::messages::Context::~Context() {
    /* XP2 assembly
    0x2c7c760: push   rbx
    0x2c7c761: mov    rbx,rdi
    0x2c7c764: mov    rax,QWORD PTR [rip+0xe91555]        # 3b0dcc0 <vtable for GameCore::Exports::Context+0x22300>
    0x2c7c76b: add    rax,0x10
    0x2c7c76f: mov    QWORD PTR [rbx],rax
    0x2c7c772: call   1e432f0 <GameCore::Exports::Context::Uninitialize()@plt>
    0x2c7c777: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7c77b: test   rdi,rdi
    0x2c7c77e: je     2c7c786
    0x2c7c780: mov    rax,QWORD PTR [rdi]
    0x2c7c783: call   QWORD PTR [rax+0x8]
    0x2c7c786: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7c78e: pop    rbx
    0x2c7c78f: ret
    0x2c7c790: mov    rdi,rax
    0x2c7c793: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7c760";
}
// XP2 pending 0x2c7c7c0
void * c6::messages::Context::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7c7c0: push   r15
    0x2c7c7c2: push   r14
    0x2c7c7c4: push   rbx
    0x2c7c7c5: mov    r15,rdx
    0x2c7c7c8: mov    rbx,rsi
    0x2c7c7cb: mov    r14,rdi
    0x2c7c7ce: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7c7d3: mov    rcx,rdx
    0x2c7c7d6: mov    rdi,rbx
    0x2c7c7d9: mov    rsi,r15
    0x2c7c7dc: mov    rdx,rax
    0x2c7c7df: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7c7e4: test   al,al
    0x2c7c7e6: jne    2c7c805
    0x2c7c7e8: call   1ec29a0 <GameCore::Interfaces::IContext1::GetInterfaceId()@plt>
    0x2c7c7ed: mov    rcx,rdx
    0x2c7c7f0: mov    rdi,rbx
    0x2c7c7f3: mov    rsi,r15
    0x2c7c7f6: mov    rdx,rax
    0x2c7c7f9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7c7fe: test   al,al
    0x2c7c800: jne    2c7c805
    0x2c7c802: xor    r14d,r14d
    0x2c7c805: mov    rax,r14
    0x2c7c808: pop    rbx
    0x2c7c809: pop    r14
    0x2c7c80b: pop    r15
    0x2c7c80d: ret
    */
    throw "TODO: reconstruct 0x2c7c7c0";
}
// XP2 pending 0x2c7c880
GameCore::Exports::Context * c6::messages::Context::Create() {
    /* XP2 assembly
    0x2c7c880: push   r14
    0x2c7c882: push   rbx
    0x2c7c883: push   rax
    0x2c7c884: mov    edi,0x10
    0x2c7c889: call   1f36210 <GameCore::Exports::Context::operator new(unsigned long)@plt>
    0x2c7c88e: mov    rbx,rax
    0x2c7c891: mov    rdi,rbx
    0x2c7c894: call   1e5aad0 <GameCore::Exports::Context::Context()@plt>
    0x2c7c899: mov    QWORD PTR [rsp],rbx
    0x2c7c89d: lea    rdi,[rip+0xf8a42c]        # 3c06cd0 <GameCore::Exports::ms_vInstances>
    0x2c7c8a4: mov    rsi,rsp
    0x2c7c8a7: call   1eecfb0 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::push_back(GameCore::Exports::Context* const&)@plt>
    0x2c7c8ac: mov    rax,QWORD PTR [rsp]
    0x2c7c8b0: add    rsp,0x8
    0x2c7c8b4: pop    rbx
    0x2c7c8b5: pop    r14
    0x2c7c8b7: ret
    0x2c7c8b8: mov    r14,rax
    0x2c7c8bb: mov    rdi,rbx
    0x2c7c8be: call   1fa7000 <GameCore::Exports::Context::operator delete(void*)@plt>
    0x2c7c8c3: mov    rdi,r14
    0x2c7c8c6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7c880";
}
// XP2 pending 0x2c7c8d0
void c6::messages::Context::Destroy(GameCore::Exports::Context * pkContext) {
    /* XP2 assembly
    0x2c7c8d0: push   r15
    0x2c7c8d2: push   r14
    0x2c7c8d4: push   rbx
    0x2c7c8d5: mov    r14,rdi
    0x2c7c8d8: test   r14,r14
    0x2c7c8db: je     2c7c928
    0x2c7c8dd: lea    r15,[rip+0xf8a3ec]        # 3c06cd0 <GameCore::Exports::ms_vInstances>
    0x2c7c8e4: mov    rdi,r15
    0x2c7c8e7: call   1e47310 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::begin()@plt>
    0x2c7c8ec: mov    rbx,rax
    0x2c7c8ef: mov    rdi,r15
    0x2c7c8f2: call   1e7ddd0 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::end()@plt>
    0x2c7c8f7: cmp    rbx,rax
    0x2c7c8fa: je     2c7c93d
    0x2c7c8fc: lea    r15,[rip+0xf8a3cd]        # 3c06cd0 <GameCore::Exports::ms_vInstances>
    0x2c7c903: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c7c910: cmp    QWORD PTR [rbx],r14
    0x2c7c913: je     2c7c92e
    0x2c7c915: add    rbx,0x8
    0x2c7c919: mov    rdi,r15
    0x2c7c91c: call   1e7ddd0 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::end()@plt>
    0x2c7c921: cmp    rbx,rax
    0x2c7c924: jne    2c7c910
    0x2c7c926: jmp    2c7c93d
    0x2c7c928: pop    rbx
    0x2c7c929: pop    r14
    0x2c7c92b: pop    r15
    0x2c7c92d: ret
    0x2c7c92e: lea    rdi,[rip+0xf8a39b]        # 3c06cd0 <GameCore::Exports::ms_vInstances>
    0x2c7c935: mov    rsi,rbx
    0x2c7c938: call   1e5bfd0 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::erase(GameCore::Exports::Context**)@plt>
    0x2c7c93d: mov    rdi,r14
    0x2c7c940: call   1e0fb00 <GameCore::Exports::Context::~Context()@plt>
    0x2c7c945: mov    rdi,r14
    0x2c7c948: pop    rbx
    0x2c7c949: pop    r14
    0x2c7c94b: pop    r15
    0x2c7c94d: jmp    1fa7000 <GameCore::Exports::Context::operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c7c8d0";
}
// XP2 pending 0x2c7c960
void c6::messages::Context::DestroyAll() {
    /* XP2 assembly
    0x2c7c960: push   rbx
    0x2c7c961: lea    rdi,[rip+0xf8a368]        # 3c06cd0 <GameCore::Exports::ms_vInstances>
    0x2c7c968: call   1e46810 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::size() const@plt>
    0x2c7c96d: test   eax,eax
    0x2c7c96f: je     2c7c99c
    0x2c7c971: lea    rbx,[rip+0xf8a358]        # 3c06cd0 <GameCore::Exports::ms_vInstances>
    0x2c7c978: nop    DWORD PTR [rax+rax*1+0x0]
    0x2c7c980: mov    rdi,rbx
    0x2c7c983: call   1f84f00 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::front()@plt>
    0x2c7c988: mov    rdi,QWORD PTR [rax]
    0x2c7c98b: call   1e399d0 <GameCore::Exports::Context::Destroy(GameCore::Exports::Context*)@plt>
    0x2c7c990: mov    rdi,rbx
    0x2c7c993: call   1e46810 <eastl::vector<GameCore::Exports::Context*, eastl::allocator>::size() const@plt>
    0x2c7c998: test   eax,eax
    0x2c7c99a: jne    2c7c980
    0x2c7c99c: pop    rbx
    0x2c7c99d: ret
    */
    throw "TODO: reconstruct 0x2c7c960";
}
// XP2 pending 0x2c7c9a0
void c6::messages::Context::Initialize() {
    /* XP2 assembly
    0x2c7c9a0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7c9a4: mov    rax,QWORD PTR [rdi]
    0x2c7c9a7: jmp    QWORD PTR [rax+0x10]
    */
    throw "TODO: reconstruct 0x2c7c9a0";
}
// XP2 pending 0x2c7c7a0
void c6::messages::Context::Uninitialize() {
    /* XP2 assembly
    0x2c7c7a0: push   rbx
    0x2c7c7a1: mov    rbx,rdi
    0x2c7c7a4: call   1e458b0 <GameCore::Exports::Context::IsInitialied()@plt>
    0x2c7c7a9: test   al,al
    0x2c7c7ab: je     2c7c7b8
    0x2c7c7ad: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7c7b1: mov    rax,QWORD PTR [rdi]
    0x2c7c7b4: pop    rbx
    0x2c7c7b5: jmp    QWORD PTR [rax+0x18]
    0x2c7c7b8: pop    rbx
    0x2c7c7b9: ret
    */
    throw "TODO: reconstruct 0x2c7c7a0";
}
// XP2 pending 0x2c7c9b0
bool c6::messages::Context::IsInitialied() {
    /* XP2 assembly
    0x2c7c9b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7c9b4: test   rdi,rdi
    0x2c7c9b7: je     2c7c9be
    0x2c7c9b9: jmp    1f6eeb0 <GameCore::Context::Instance::IsInitialized() const@plt>
    0x2c7c9be: xor    eax,eax
    0x2c7c9c0: ret
    */
    throw "TODO: reconstruct 0x2c7c9b0";
}
// XP2 pending 0x2c7c9d0
bool c6::messages::Context::InitializeDatabase(Database::IDatabaseConnection1 * db) const {
    /* XP2 assembly
    0x2c7c9d0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7c9d4: mov    rax,QWORD PTR [rdi]
    0x2c7c9d7: mov    rax,QWORD PTR [rax+0x20]
    0x2c7c9db: jmp    rax
    */
    throw "TODO: reconstruct 0x2c7c9d0";
}
// XP2 pending 0x2c7c9e0
bool c6::messages::Context::ValidateDatabase(Database::IDatabaseConnection1 * db) const {
    /* XP2 assembly
    0x2c7c9e0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7c9e4: mov    rax,QWORD PTR [rdi]
    0x2c7c9e7: mov    rax,QWORD PTR [rax+0x28]
    0x2c7c9eb: jmp    rax
    */
    throw "TODO: reconstruct 0x2c7c9e0";
}
// XP2 pending 0x2c7e3d0
void c6::messages::Context::InitializeTuner() {
    /* XP2 assembly
    0x2c7e3d0: push   rax
    0x2c7e3d1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7e3d5: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x2c7e3da: mov    rdi,rax
    0x2c7e3dd: pop    rax
    0x2c7e3de: jmp    1f79230 <GameCore::Tuner::Manager::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x2c7e3d0";
}
// XP2 pending 0x2c7e3f0
bool c6::messages::Context::IsTunerStateLoaded(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2c7e3f0: push   rbx
    0x2c7e3f1: mov    rbx,rsi
    0x2c7e3f4: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7e3f8: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x2c7e3fd: mov    rdi,rax
    0x2c7e400: mov    rsi,rbx
    0x2c7e403: pop    rbx
    0x2c7e404: jmp    1f02600 <GameCore::Tuner::Manager::IsStateLoaded(wchar_t const*) const@plt>
    */
    throw "TODO: reconstruct 0x2c7e3f0";
}
// XP2 pending 0x2c7e410
void c6::messages::Context::LoadTunerState(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2c7e410: push   rbx
    0x2c7e411: mov    rbx,rsi
    0x2c7e414: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7e418: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x2c7e41d: mov    rdi,rax
    0x2c7e420: mov    rsi,rbx
    0x2c7e423: pop    rbx
    0x2c7e424: jmp    1f536a0 <GameCore::Tuner::Manager::LoadState(wchar_t const*)@plt>
    */
    throw "TODO: reconstruct 0x2c7e410";
}
// XP2 pending 0x2c7e430
void c6::messages::Context::UnloadTunerState(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2c7e430: push   rbx
    0x2c7e431: mov    rbx,rsi
    0x2c7e434: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7e438: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x2c7e43d: mov    rdi,rax
    0x2c7e440: mov    rsi,rbx
    0x2c7e443: pop    rbx
    0x2c7e444: jmp    1e39000 <GameCore::Tuner::Manager::UnloadState(wchar_t const*)@plt>
    */
    throw "TODO: reconstruct 0x2c7e430";
}
// XP2 pending 0x2c7e450
void c6::messages::Context::UnloadAllTunerStates(const Types::IOPath * pszPath) {
    /* XP2 assembly
    0x2c7e450: push   rbx
    0x2c7e451: mov    rbx,rdi
    0x2c7e454: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7e458: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x2c7e45d: mov    rdi,rax
    0x2c7e460: call   1f42d50 <GameCore::Tuner::Manager::Uninitialize()@plt>
    0x2c7e465: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7e469: call   1f05240 <GameCore::Context::Instance::GetTuner()@plt>
    0x2c7e46e: mov    rdi,rax
    0x2c7e471: pop    rbx
    0x2c7e472: jmp    1f79230 <GameCore::Tuner::Manager::Initialize()@plt>
    */
    throw "TODO: reconstruct 0x2c7e450";
}
// XP2 pending 0x2c7c810
Types::GUID c6::messages::Context::GetDLLGUID() {
    /* XP2 assembly
    0x2c7c810: mov    rcx,QWORD PTR [rip+0xe8e5e9]        # 3b0ae00 <GameCore::XP2::Context::CIV6_DLL_GUID-0xf5858>
    0x2c7c817: mov    rax,QWORD PTR [rcx]
    0x2c7c81a: mov    rdx,QWORD PTR [rcx+0x8]
    0x2c7c81e: ret
    */
    throw "TODO: reconstruct 0x2c7c810";
}
// XP2 pending 0x2c7c820
const char * c6::messages::Context::GetDLLVersion() {
    /* XP2 assembly
    0x2c7c820: mov    rax,QWORD PTR [rip+0xe98f91]        # 3b157b8 <GameCore::XP2::Context::CIV6_DLL_VERSION-0xeaeb0>
    0x2c7c827: mov    rax,QWORD PTR [rax]
    0x2c7c82a: ret
    */
    throw "TODO: reconstruct 0x2c7c820";
}
// XP2 pending 0x2c7c830
void c6::messages::Context::GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const {
    /* XP2 assembly
    0x2c7c830: test   rsi,rsi
    0x2c7c833: je     2c7c840
    0x2c7c835: mov    rax,QWORD PTR [rip+0xe91f3c]        # 3b0e778 <GameCore::XP2::Context::CIV6_SERIALIZATION_MAJOR_VERSION-0xf1ef8>
    0x2c7c83c: mov    eax,DWORD PTR [rax]
    0x2c7c83e: mov    DWORD PTR [rsi],eax
    0x2c7c840: test   rdx,rdx
    0x2c7c843: je     2c7c850
    0x2c7c845: mov    rax,QWORD PTR [rip+0xea4ae4]        # 3b21330 <GameCore::XP2::Context::CIV6_SERIALIZATION_MINOR_VERSION-0xe69e0>
    0x2c7c84c: mov    eax,DWORD PTR [rax]
    0x2c7c84e: mov    DWORD PTR [rdx],eax
    0x2c7c850: test   rcx,rcx
    0x2c7c853: je     2c7c862
    0x2c7c855: mov    rax,QWORD PTR [rip+0xe8d834]        # 3b0a090 <GameCore::XP2::Context::CIV6_SERIALIZATION_EXTENDED_VERSION_INFO-0xf65e8>
    0x2c7c85c: mov    rax,QWORD PTR [rax]
    0x2c7c85f: mov    QWORD PTR [rcx],rax
    0x2c7c862: ret
    */
    throw "TODO: reconstruct 0x2c7c830";
}
// XP2 pending 0x2c7ca70
int c6::messages::Context::GetMaxPlayers() const {
    /* XP2 assembly
    0x2c7ca70: mov    eax,0x40
    0x2c7ca75: ret
    */
    throw "TODO: reconstruct 0x2c7ca70";
}
// XP2 pending 0x2c7ca80
GameCore::PlayerTypes c6::messages::Context::GetLocalPlayer() const {
    /* XP2 assembly
    0x2c7ca80: push   rbx
    0x2c7ca81: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7ca85: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7ca8a: mov    rbx,rax
    0x2c7ca8d: test   rbx,rbx
    0x2c7ca90: je     2c7caa7
    0x2c7ca92: mov    rdi,rbx
    0x2c7ca95: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2c7ca9a: test   al,al
    0x2c7ca9c: je     2c7caa7
    0x2c7ca9e: mov    rdi,rbx
    0x2c7caa1: pop    rbx
    0x2c7caa2: jmp    1fb93a0 <GameCore::Game::Instance::GetLocalPlayer() const@plt>
    0x2c7caa7: mov    eax,0xffffffff
    0x2c7caac: pop    rbx
    0x2c7caad: ret
    */
    throw "TODO: reconstruct 0x2c7ca80";
}
// XP2 pending 0x2c7cab0
GameCore::PlayerTypes c6::messages::Context::GetLocalObserver() const {
    /* XP2 assembly
    0x2c7cab0: push   rbx
    0x2c7cab1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7cab5: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7caba: mov    rbx,rax
    0x2c7cabd: test   rbx,rbx
    0x2c7cac0: je     2c7cad7
    0x2c7cac2: mov    rdi,rbx
    0x2c7cac5: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2c7caca: test   al,al
    0x2c7cacc: je     2c7cad7
    0x2c7cace: mov    rdi,rbx
    0x2c7cad1: pop    rbx
    0x2c7cad2: jmp    1fb8d88 <GameCore::Game::Instance::GetLocalObserver() const@plt>
    0x2c7cad7: mov    eax,0xffffffff
    0x2c7cadc: pop    rbx
    0x2c7cadd: ret
    */
    throw "TODO: reconstruct 0x2c7cab0";
}
// XP2 pending 0x2c7cae0
GameCore::Interfaces::IGame1 * c6::messages::Context::GetGame() {
    /* XP2 assembly
    0x2c7cae0: push   r14
    0x2c7cae2: push   rbx
    0x2c7cae3: push   rax
    0x2c7cae4: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7cae8: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7caed: mov    rbx,rax
    0x2c7caf0: test   rbx,rbx
    0x2c7caf3: je     2c7cb1b
    0x2c7caf5: mov    rdi,rbx
    0x2c7caf8: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2c7cafd: test   al,al
    0x2c7caff: je     2c7cb1b
    0x2c7cb01: mov    edi,0x20
    0x2c7cb06: call   1f40600 <GameCore::Exports::Game::operator new(unsigned long)@plt>
    0x2c7cb0b: mov    r14,rax
    0x2c7cb0e: mov    rdi,r14
    0x2c7cb11: mov    rsi,rbx
    0x2c7cb14: call   1f62be0 <GameCore::Exports::Game::Game(GameCore::Game::Instance*)@plt>
    0x2c7cb19: jmp    2c7cb1e
    0x2c7cb1b: xor    r14d,r14d
    0x2c7cb1e: mov    rax,r14
    0x2c7cb21: add    rsp,0x8
    0x2c7cb25: pop    rbx
    0x2c7cb26: pop    r14
    0x2c7cb28: ret
    0x2c7cb29: mov    rbx,rax
    0x2c7cb2c: mov    rdi,r14
    0x2c7cb2f: call   1f7af70 <GameCore::Exports::Game::operator delete(void*)@plt>
    0x2c7cb34: mov    rdi,rbx
    0x2c7cb37: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cae0";
}
// XP2 pending 0x2c7cb40
GameCore::Interfaces::IGameAsynch1 * c6::messages::Context::GetGameAsynch() {
    /* XP2 assembly
    0x2c7cb40: push   r14
    0x2c7cb42: push   rbx
    0x2c7cb43: push   rax
    0x2c7cb44: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7cb48: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7cb4d: mov    rbx,rax
    0x2c7cb50: test   rbx,rbx
    0x2c7cb53: je     2c7cb6f
    0x2c7cb55: mov    edi,0x20
    0x2c7cb5a: call   1fae140 <GameCore::Exports::GameAsynch::operator new(unsigned long)@plt>
    0x2c7cb5f: mov    r14,rax
    0x2c7cb62: mov    rdi,r14
    0x2c7cb65: mov    rsi,rbx
    0x2c7cb68: call   1eb5080 <GameCore::Exports::GameAsynch::GameAsynch(GameCore::Game::Instance*)@plt>
    0x2c7cb6d: jmp    2c7cb72
    0x2c7cb6f: xor    r14d,r14d
    0x2c7cb72: mov    rax,r14
    0x2c7cb75: add    rsp,0x8
    0x2c7cb79: pop    rbx
    0x2c7cb7a: pop    r14
    0x2c7cb7c: ret
    0x2c7cb7d: mov    rbx,rax
    0x2c7cb80: mov    rdi,r14
    0x2c7cb83: call   1e4ca00 <GameCore::Exports::GameAsynch::operator delete(void*)@plt>
    0x2c7cb88: mov    rdi,rbx
    0x2c7cb8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cb40";
}
// XP2 pending 0x2c7cb90
const GameCore::Interfaces::IGame1 * c6::messages::Context::GetCacheGame() const {
    /* XP2 assembly
    0x2c7cb90: push   r14
    0x2c7cb92: push   rbx
    0x2c7cb93: push   rax
    0x2c7cb94: mov    edi,0x20
    0x2c7cb99: call   1f40600 <GameCore::Exports::Game::operator new(unsigned long)@plt>
    0x2c7cb9e: mov    rbx,rax
    0x2c7cba1: call   1f50830 <GameCore::Cache::Context::GetGame()@plt>
    0x2c7cba6: mov    rdi,rbx
    0x2c7cba9: mov    rsi,rax
    0x2c7cbac: call   1e78450 <GameCore::Exports::Game::Game(GameCore::Cache::Game::Instance const*)@plt>
    0x2c7cbb1: mov    rax,rbx
    0x2c7cbb4: add    rsp,0x8
    0x2c7cbb8: pop    rbx
    0x2c7cbb9: pop    r14
    0x2c7cbbb: ret
    0x2c7cbbc: mov    r14,rax
    0x2c7cbbf: mov    rdi,rbx
    0x2c7cbc2: call   1f7af70 <GameCore::Exports::Game::operator delete(void*)@plt>
    0x2c7cbc7: mov    rdi,r14
    0x2c7cbca: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cb90";
}
// XP2 pending 0x2c7cbd0
GameCore::Interfaces::IMap1 * c6::messages::Context::GetMap() {
    /* XP2 assembly
    0x2c7cbd0: push   r14
    0x2c7cbd2: push   rbx
    0x2c7cbd3: push   rax
    0x2c7cbd4: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7cbd8: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7cbdd: mov    rbx,rax
    0x2c7cbe0: test   rbx,rbx
    0x2c7cbe3: je     2c7cc16
    0x2c7cbe5: mov    rdi,rbx
    0x2c7cbe8: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2c7cbed: test   al,al
    0x2c7cbef: je     2c7cc16
    0x2c7cbf1: mov    rdi,rbx
    0x2c7cbf4: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2c7cbf9: mov    r14,rax
    0x2c7cbfc: mov    edi,0x20
    0x2c7cc01: call   1e0b630 <GameCore::Exports::Map::operator new(unsigned long)@plt>
    0x2c7cc06: mov    rbx,rax
    0x2c7cc09: mov    rdi,rbx
    0x2c7cc0c: mov    rsi,r14
    0x2c7cc0f: call   1e5f110 <GameCore::Exports::Map::Map(GameCore::Map::Instance*)@plt>
    0x2c7cc14: jmp    2c7cc18
    0x2c7cc16: xor    ebx,ebx
    0x2c7cc18: mov    rax,rbx
    0x2c7cc1b: add    rsp,0x8
    0x2c7cc1f: pop    rbx
    0x2c7cc20: pop    r14
    0x2c7cc22: ret
    0x2c7cc23: mov    r14,rax
    0x2c7cc26: mov    rdi,rbx
    0x2c7cc29: call   1fb7f20 <GameCore::Exports::Map::operator delete(void*)@plt>
    0x2c7cc2e: mov    rdi,r14
    0x2c7cc31: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cbd0";
}
// XP2 pending 0x2c7cc40
const GameCore::Interfaces::IMap1 * c6::messages::Context::GetCacheMap() const {
    /* XP2 assembly
    0x2c7cc40: push   r14
    0x2c7cc42: push   rbx
    0x2c7cc43: push   rax
    0x2c7cc44: mov    edi,0x20
    0x2c7cc49: call   1e0b630 <GameCore::Exports::Map::operator new(unsigned long)@plt>
    0x2c7cc4e: mov    rbx,rax
    0x2c7cc51: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x2c7cc56: mov    rdi,rbx
    0x2c7cc59: mov    rsi,rax
    0x2c7cc5c: call   1ea99b0 <GameCore::Exports::Map::Map(GameCore::Cache::Map::Instance const*)@plt>
    0x2c7cc61: mov    rax,rbx
    0x2c7cc64: add    rsp,0x8
    0x2c7cc68: pop    rbx
    0x2c7cc69: pop    r14
    0x2c7cc6b: ret
    0x2c7cc6c: mov    r14,rax
    0x2c7cc6f: mov    rdi,rbx
    0x2c7cc72: call   1fb7f20 <GameCore::Exports::Map::operator delete(void*)@plt>
    0x2c7cc77: mov    rdi,r14
    0x2c7cc7a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cc40";
}
// XP2 pending 0x2c7cc80
GameCore::Interfaces::IPlayer1 * c6::messages::Context::GetPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2c7cc80: push   rbp
    0x2c7cc81: push   r14
    0x2c7cc83: push   rbx
    0x2c7cc84: mov    ebp,esi
    0x2c7cc86: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7cc8a: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7cc8f: mov    rbx,rax
    0x2c7cc92: test   rbx,rbx
    0x2c7cc95: je     2c7ccd7
    0x2c7cc97: mov    rdi,rbx
    0x2c7cc9a: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2c7cc9f: test   al,al
    0x2c7cca1: je     2c7ccd7
    0x2c7cca3: mov    rdi,rbx
    0x2c7cca6: call   1f0a5d0 <GameCore::Game::Instance::GetPlayerManager()@plt>
    0x2c7ccab: mov    rdi,rax
    0x2c7ccae: mov    esi,ebp
    0x2c7ccb0: call   1f767c0 <GameCore::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x2c7ccb5: mov    r14,rax
    0x2c7ccb8: test   r14,r14
    0x2c7ccbb: je     2c7ccd7
    0x2c7ccbd: mov    edi,0x20
    0x2c7ccc2: call   1faacf0 <GameCore::Exports::Player::operator new(unsigned long)@plt>
    0x2c7ccc7: mov    rbx,rax
    0x2c7ccca: mov    rdi,rbx
    0x2c7cccd: mov    rsi,r14
    0x2c7ccd0: call   1e097e0 <GameCore::Exports::Player::Player(GameCore::Player::Instance*)@plt>
    0x2c7ccd5: jmp    2c7ccd9
    0x2c7ccd7: xor    ebx,ebx
    0x2c7ccd9: mov    rax,rbx
    0x2c7ccdc: pop    rbx
    0x2c7ccdd: pop    r14
    0x2c7ccdf: pop    rbp
    0x2c7cce0: ret
    0x2c7cce1: mov    rbp,rax
    0x2c7cce4: mov    rdi,rbx
    0x2c7cce7: call   1f0efa0 <GameCore::Exports::Player::operator delete(void*)@plt>
    0x2c7ccec: mov    rdi,rbp
    0x2c7ccef: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cc80";
}
// XP2 pending 0x2c7cd00
const GameCore::Interfaces::IPlayer1 * c6::messages::Context::GetCachePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c7cd00: push   r14
    0x2c7cd02: push   rbx
    0x2c7cd03: push   rax
    0x2c7cd04: mov    edi,esi
    0x2c7cd06: call   1f749c0 <GameCore::Cache::Context::GetValidPlayer(GameCore::PlayerTypes)@plt>
    0x2c7cd0b: mov    rbx,rax
    0x2c7cd0e: test   rbx,rbx
    0x2c7cd11: je     2c7cd2d
    0x2c7cd13: mov    edi,0x20
    0x2c7cd18: call   1faacf0 <GameCore::Exports::Player::operator new(unsigned long)@plt>
    0x2c7cd1d: mov    r14,rax
    0x2c7cd20: mov    rdi,r14
    0x2c7cd23: mov    rsi,rbx
    0x2c7cd26: call   1e26df0 <GameCore::Exports::Player::Player(GameCore::Cache::Player::Instance const*)@plt>
    0x2c7cd2b: jmp    2c7cd30
    0x2c7cd2d: xor    r14d,r14d
    0x2c7cd30: mov    rax,r14
    0x2c7cd33: add    rsp,0x8
    0x2c7cd37: pop    rbx
    0x2c7cd38: pop    r14
    0x2c7cd3a: ret
    0x2c7cd3b: mov    rbx,rax
    0x2c7cd3e: mov    rdi,r14
    0x2c7cd41: call   1f0efa0 <GameCore::Exports::Player::operator delete(void*)@plt>
    0x2c7cd46: mov    rdi,rbx
    0x2c7cd49: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cd00";
}
// XP2 pending 0x2c7cd50
GameCore::Interfaces::IPlayerVisibilityManager1 * c6::messages::Context::GetPlayerVisibilityManager() {
    /* XP2 assembly
    0x2c7cd50: push   r14
    0x2c7cd52: push   rbx
    0x2c7cd53: push   rax
    0x2c7cd54: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7cd58: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7cd5d: mov    rbx,rax
    0x2c7cd60: test   rbx,rbx
    0x2c7cd63: je     2c7cd9e
    0x2c7cd65: mov    rdi,rbx
    0x2c7cd68: call   1e80250 <GameCore::Game::Instance::IsInitialized() const@plt>
    0x2c7cd6d: test   al,al
    0x2c7cd6f: je     2c7cd9e
    0x2c7cd71: mov    rdi,rbx
    0x2c7cd74: call   1e4f730 <GameCore::Game::Instance::GetMap()@plt>
    0x2c7cd79: mov    rdi,rax
    0x2c7cd7c: call   1f71d70 <GameCore::Map::Instance::GetPlayerVisibility()@plt>
    0x2c7cd81: mov    r14,rax
    0x2c7cd84: mov    edi,0x20
    0x2c7cd89: call   1e8ba90 <GameCore::Exports::PlayerVisibilityManager::operator new(unsigned long)@plt>
    0x2c7cd8e: mov    rbx,rax
    0x2c7cd91: mov    rdi,rbx
    0x2c7cd94: mov    rsi,r14
    0x2c7cd97: call   1ec77d0 <GameCore::Exports::PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Map::Player::Visibility::Manager*)@plt>
    0x2c7cd9c: jmp    2c7cda0
    0x2c7cd9e: xor    ebx,ebx
    0x2c7cda0: mov    rax,rbx
    0x2c7cda3: add    rsp,0x8
    0x2c7cda7: pop    rbx
    0x2c7cda8: pop    r14
    0x2c7cdaa: ret
    0x2c7cdab: mov    r14,rax
    0x2c7cdae: mov    rdi,rbx
    0x2c7cdb1: call   1ee7a90 <GameCore::Exports::PlayerVisibilityManager::operator delete(void*)@plt>
    0x2c7cdb6: mov    rdi,r14
    0x2c7cdb9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cd50";
}
// XP2 pending 0x2c7cdc0
const GameCore::Interfaces::IPlayerVisibilityManager1 * c6::messages::Context::GetCachePlayerVisibilityManager() const {
    /* XP2 assembly
    0x2c7cdc0: push   r14
    0x2c7cdc2: push   rbx
    0x2c7cdc3: push   rax
    0x2c7cdc4: call   1e80de0 <GameCore::Cache::Context::GetPlayerVisibility()@plt>
    0x2c7cdc9: mov    r14,rax
    0x2c7cdcc: mov    edi,0x20
    0x2c7cdd1: call   1e8ba90 <GameCore::Exports::PlayerVisibilityManager::operator new(unsigned long)@plt>
    0x2c7cdd6: mov    rbx,rax
    0x2c7cdd9: mov    rdi,rbx
    0x2c7cddc: mov    rsi,r14
    0x2c7cddf: call   1fb76d0 <GameCore::Exports::PlayerVisibilityManager::PlayerVisibilityManager(GameCore::Cache::Map::Player::Visibility::Manager const*)@plt>
    0x2c7cde4: mov    rax,rbx
    0x2c7cde7: add    rsp,0x8
    0x2c7cdeb: pop    rbx
    0x2c7cdec: pop    r14
    0x2c7cdee: ret
    0x2c7cdef: mov    r14,rax
    0x2c7cdf2: mov    rdi,rbx
    0x2c7cdf5: call   1ee7a90 <GameCore::Exports::PlayerVisibilityManager::operator delete(void*)@plt>
    0x2c7cdfa: mov    rdi,r14
    0x2c7cdfd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cdc0";
}
// XP2 pending 0x2c7ce10
GameCore::Interfaces::IUnitOperations1 * c6::messages::Context::GetUnitOperations() {
    /* XP2 assembly
    0x2c7ce10: push   r14
    0x2c7ce12: push   rbx
    0x2c7ce13: push   rax
    0x2c7ce14: mov    edi,0x10
    0x2c7ce19: call   1f94d40 <GameCore::Exports::UnitOperations::operator new(unsigned long)@plt>
    0x2c7ce1e: mov    rbx,rax
    0x2c7ce21: mov    rdi,rbx
    0x2c7ce24: call   1f49f60 <GameCore::Exports::UnitOperations::UnitOperations()@plt>
    0x2c7ce29: mov    rax,rbx
    0x2c7ce2c: add    rsp,0x8
    0x2c7ce30: pop    rbx
    0x2c7ce31: pop    r14
    0x2c7ce33: ret
    0x2c7ce34: mov    r14,rax
    0x2c7ce37: mov    rdi,rbx
    0x2c7ce3a: call   1e79120 <GameCore::Exports::UnitOperations::operator delete(void*)@plt>
    0x2c7ce3f: mov    rdi,r14
    0x2c7ce42: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7ce10";
}
// XP2 pending 0x2c7ce50
GameCore::Interfaces::IUnitCommands1 * c6::messages::Context::GetUnitCommands() {
    /* XP2 assembly
    0x2c7ce50: push   r14
    0x2c7ce52: push   rbx
    0x2c7ce53: push   rax
    0x2c7ce54: mov    edi,0x10
    0x2c7ce59: call   1f99b40 <GameCore::Exports::UnitCommands::operator new(unsigned long)@plt>
    0x2c7ce5e: mov    rbx,rax
    0x2c7ce61: mov    rdi,rbx
    0x2c7ce64: call   1f95de0 <GameCore::Exports::UnitCommands::UnitCommands()@plt>
    0x2c7ce69: mov    rax,rbx
    0x2c7ce6c: add    rsp,0x8
    0x2c7ce70: pop    rbx
    0x2c7ce71: pop    r14
    0x2c7ce73: ret
    0x2c7ce74: mov    r14,rax
    0x2c7ce77: mov    rdi,rbx
    0x2c7ce7a: call   1eebc00 <GameCore::Exports::UnitCommands::operator delete(void*)@plt>
    0x2c7ce7f: mov    rdi,r14
    0x2c7ce82: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7ce50";
}
// XP2 pending 0x2c7ced0
GameCore::Interfaces::ICityOperations1 * c6::messages::Context::GetCityOperations() {
    /* XP2 assembly
    0x2c7ced0: push   r14
    0x2c7ced2: push   rbx
    0x2c7ced3: push   rax
    0x2c7ced4: mov    edi,0x10
    0x2c7ced9: call   1e685b0 <GameCore::Exports::CityOperations::operator new(unsigned long)@plt>
    0x2c7cede: mov    rbx,rax
    0x2c7cee1: mov    rdi,rbx
    0x2c7cee4: call   1fa96b0 <GameCore::Exports::CityOperations::CityOperations()@plt>
    0x2c7cee9: mov    rax,rbx
    0x2c7ceec: add    rsp,0x8
    0x2c7cef0: pop    rbx
    0x2c7cef1: pop    r14
    0x2c7cef3: ret
    0x2c7cef4: mov    r14,rax
    0x2c7cef7: mov    rdi,rbx
    0x2c7cefa: call   1f27950 <GameCore::Exports::CityOperations::operator delete(void*)@plt>
    0x2c7ceff: mov    rdi,r14
    0x2c7cf02: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7ced0";
}
// XP2 pending 0x2c7ce90
GameCore::Interfaces::ICityCommands1 * c6::messages::Context::GetCityCommands() {
    /* XP2 assembly
    0x2c7ce90: push   r14
    0x2c7ce92: push   rbx
    0x2c7ce93: push   rax
    0x2c7ce94: mov    edi,0x10
    0x2c7ce99: call   1e93250 <GameCore::Exports::CityCommands::operator new(unsigned long)@plt>
    0x2c7ce9e: mov    rbx,rax
    0x2c7cea1: mov    rdi,rbx
    0x2c7cea4: call   1f29bf0 <GameCore::Exports::CityCommands::CityCommands()@plt>
    0x2c7cea9: mov    rax,rbx
    0x2c7ceac: add    rsp,0x8
    0x2c7ceb0: pop    rbx
    0x2c7ceb1: pop    r14
    0x2c7ceb3: ret
    0x2c7ceb4: mov    r14,rax
    0x2c7ceb7: mov    rdi,rbx
    0x2c7ceba: call   1f86bc0 <GameCore::Exports::CityCommands::operator delete(void*)@plt>
    0x2c7cebf: mov    rdi,r14
    0x2c7cec2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7ce90";
}
// XP2 pending 0x2c7cf10
GameCore::Interfaces::ICalendar1 * c6::messages::Context::GetCalendar() {
    /* XP2 assembly
    0x2c7cf10: push   r14
    0x2c7cf12: push   rbx
    0x2c7cf13: push   rax
    0x2c7cf14: mov    edi,0x10
    0x2c7cf19: call   1eac590 <GameCore::Exports::Calendar::operator new(unsigned long)@plt>
    0x2c7cf1e: mov    rbx,rax
    0x2c7cf21: mov    rdi,rbx
    0x2c7cf24: call   1e1b880 <GameCore::Exports::Calendar::Calendar()@plt>
    0x2c7cf29: mov    rax,rbx
    0x2c7cf2c: add    rsp,0x8
    0x2c7cf30: pop    rbx
    0x2c7cf31: pop    r14
    0x2c7cf33: ret
    0x2c7cf34: mov    r14,rax
    0x2c7cf37: mov    rdi,rbx
    0x2c7cf3a: call   1e20bb0 <GameCore::Exports::Calendar::operator delete(void*)@plt>
    0x2c7cf3f: mov    rdi,r14
    0x2c7cf42: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cf10";
}
// XP2 pending 0x2c7cf50
GameCore::Interfaces::IDefinitions1 * c6::messages::Context::GetDefinitions() {
    /* XP2 assembly
    0x2c7cf50: push   r14
    0x2c7cf52: push   rbx
    0x2c7cf53: push   rax
    0x2c7cf54: mov    edi,0x10
    0x2c7cf59: call   1f47ff0 <GameCore::Exports::Definitions::operator new(unsigned long)@plt>
    0x2c7cf5e: mov    rbx,rax
    0x2c7cf61: mov    rdi,rbx
    0x2c7cf64: call   1e12ea0 <GameCore::Exports::Definitions::Definitions()@plt>
    0x2c7cf69: mov    rax,rbx
    0x2c7cf6c: add    rsp,0x8
    0x2c7cf70: pop    rbx
    0x2c7cf71: pop    r14
    0x2c7cf73: ret
    0x2c7cf74: mov    r14,rax
    0x2c7cf77: mov    rdi,rbx
    0x2c7cf7a: call   1ed28b0 <GameCore::Exports::Definitions::operator delete(void*)@plt>
    0x2c7cf7f: mov    rdi,r14
    0x2c7cf82: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cf50";
}
// XP2 pending 0x2c7cf90
GameCore::Interfaces::IDiplomacyManager1 * c6::messages::Context::GetDiplomacyManager() {
    /* XP2 assembly
    0x2c7cf90: push   r14
    0x2c7cf92: push   rbx
    0x2c7cf93: push   rax
    0x2c7cf94: mov    edi,0x10
    0x2c7cf99: call   1e65200 <GameCore::Exports::DiplomacyManager::operator new(unsigned long)@plt>
    0x2c7cf9e: mov    rbx,rax
    0x2c7cfa1: mov    rdi,rbx
    0x2c7cfa4: call   1e06490 <GameCore::Exports::DiplomacyManager::DiplomacyManager()@plt>
    0x2c7cfa9: mov    rax,rbx
    0x2c7cfac: add    rsp,0x8
    0x2c7cfb0: pop    rbx
    0x2c7cfb1: pop    r14
    0x2c7cfb3: ret
    0x2c7cfb4: mov    r14,rax
    0x2c7cfb7: mov    rdi,rbx
    0x2c7cfba: call   1f1f5c0 <GameCore::Exports::DiplomacyManager::operator delete(void*)@plt>
    0x2c7cfbf: mov    rdi,r14
    0x2c7cfc2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cf90";
}
// XP2 pending 0x2c7cfd0
GameCore::Interfaces::IYieldManager1 * c6::messages::Context::GetYieldManager() {
    /* XP2 assembly
    0x2c7cfd0: push   r14
    0x2c7cfd2: push   rbx
    0x2c7cfd3: push   rax
    0x2c7cfd4: mov    rbx,rdi
    0x2c7cfd7: mov    edi,0x18
    0x2c7cfdc: call   1f09680 <GameCore::Exports::YieldManager::operator new(unsigned long)@plt>
    0x2c7cfe1: mov    r14,rax
    0x2c7cfe4: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7cfe8: call   1edbb00 <GameCore::Context::Instance::GetGame()@plt>
    0x2c7cfed: mov    rdi,rax
    0x2c7cff0: call   1fb0c90 <GameCore::Game::Instance::EditMap()@plt>
    0x2c7cff5: mov    rdi,rax
    0x2c7cff8: call   1f2b960 <GameCore::Map::Instance::GetImprovementYields()@plt>
    0x2c7cffd: mov    rdi,r14
    0x2c7d000: mov    rsi,rax
    0x2c7d003: call   1ebce00 <GameCore::Exports::YieldManager::YieldManager(GameCore::Map::Improvement::Yields*)@plt>
    0x2c7d008: mov    rax,r14
    0x2c7d00b: add    rsp,0x8
    0x2c7d00f: pop    rbx
    0x2c7d010: pop    r14
    0x2c7d012: ret
    0x2c7d013: mov    rbx,rax
    0x2c7d016: mov    rdi,r14
    0x2c7d019: call   1ee2ab0 <GameCore::Exports::YieldManager::operator delete(void*)@plt>
    0x2c7d01e: mov    rdi,rbx
    0x2c7d021: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7cfd0";
}
// XP2 pending 0x2c7d030
GameCore::Interfaces::IGameCapabilities1 * c6::messages::Context::GetGameCapabilities() {
    /* XP2 assembly
    0x2c7d030: push   r14
    0x2c7d032: push   rbx
    0x2c7d033: push   rax
    0x2c7d034: mov    rbx,rdi
    0x2c7d037: mov    edi,0x18
    0x2c7d03c: call   1e41200 <GameCore::Exports::GameCapabilities::operator new(unsigned long)@plt>
    0x2c7d041: mov    r14,rax
    0x2c7d044: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7d048: call   1e87350 <GameCore::Context::Instance::GetCapabilities() const@plt>
    0x2c7d04d: mov    rdi,r14
    0x2c7d050: mov    rsi,rax
    0x2c7d053: call   1f526e0 <GameCore::Exports::GameCapabilities::GameCapabilities(GameCore::Game::Capabilities::Manager const*)@plt>
    0x2c7d058: mov    rax,r14
    0x2c7d05b: add    rsp,0x8
    0x2c7d05f: pop    rbx
    0x2c7d060: pop    r14
    0x2c7d062: ret
    0x2c7d063: mov    rbx,rax
    0x2c7d066: mov    rdi,r14
    0x2c7d069: call   1f157d0 <GameCore::Exports::GameCapabilities::operator delete(void*)@plt>
    0x2c7d06e: mov    rdi,rbx
    0x2c7d071: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7d030";
}
// XP2 pending 0x2c7d080
void c6::messages::Context::SetConfiguration(const Data::TypedVariantMap & kSourceConfig) {
    /* XP2 assembly
    0x2c7d080: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d084: jmp    1f3b1a0 <GameCore::Context::Instance::SetConfiguration(Data::TypedVariantMap const&)@plt>
    */
    throw "TODO: reconstruct 0x2c7d080";
}
// XP2 pending 0x2c7d090
const Data::TypedVariantMap & c6::messages::Context::GetConfiguration() const {
    /* XP2 assembly
    0x2c7d090: push   rax
    0x2c7d091: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d095: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2c7d09a: mov    rdi,rax
    0x2c7d09d: call   1e28500 <GameCore::Configuration::Game::Instance::GetRootValues() const@plt>
    0x2c7d0a2: pop    rcx
    0x2c7d0a3: ret
    */
    throw "TODO: reconstruct 0x2c7d090";
}
// XP2 pending 0x2c7d0b0
bool c6::messages::Context::InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors) {
    /* XP2 assembly
    0x2c7d0b0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d0b4: mov    rax,QWORD PTR [rdi]
    0x2c7d0b7: mov    rax,QWORD PTR [rax+0x30]
    0x2c7d0bb: jmp    rax
    */
    throw "TODO: reconstruct 0x2c7d0b0";
}
// XP2 pending 0x2c7d1c0
bool c6::messages::Context::SetCivilizationDefaults(Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2c7d1c0: push   r14
    0x2c7d1c2: push   rbx
    0x2c7d1c3: sub    rsp,0xc98
    0x2c7d1ca: mov    ebx,edx
    0x2c7d1cc: mov    r14,rsp
    0x2c7d1cf: xor    edx,edx
    0x2c7d1d1: mov    rdi,r14
    0x2c7d1d4: call   1e55830 <GameCore::Configuration::Game::Instance::Instance(Data::TypedVariantMap*, bool)@plt>
    0x2c7d1d9: mov    rdi,r14
    0x2c7d1dc: mov    esi,ebx
    0x2c7d1de: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2c7d1e3: mov    rdi,rax
    0x2c7d1e6: call   1ea2270 <GameCore::Configuration::Player::Instance::SetCivilizationDefaults()@plt>
    0x2c7d1eb: mov    ebx,eax
    0x2c7d1ed: mov    rdi,rsp
    0x2c7d1f0: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d1f5: mov    eax,ebx
    0x2c7d1f7: add    rsp,0xc98
    0x2c7d1fe: pop    rbx
    0x2c7d1ff: pop    r14
    0x2c7d201: ret
    0x2c7d202: mov    rbx,rax
    0x2c7d205: mov    rdi,rsp
    0x2c7d208: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d20d: mov    rdi,rbx
    0x2c7d210: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7d1c0";
}
// XP2 pending 0x2c7d0d0
bool c6::messages::Context::ResolveScriptedValues(Data::TypedVariantMap * pkConfig) {
    /* XP2 assembly
    0x2c7d0d0: push   rbx
    0x2c7d0d1: sub    rsp,0xca0
    0x2c7d0d8: lea    rbx,[rsp+0x8]
    0x2c7d0dd: xor    edx,edx
    0x2c7d0df: mov    rdi,rbx
    0x2c7d0e2: call   1e55830 <GameCore::Configuration::Game::Instance::Instance(Data::TypedVariantMap*, bool)@plt>
    0x2c7d0e7: mov    rdi,rbx
    0x2c7d0ea: call   1f58c20 <GameCore::Game::Initializer::ResolveScriptedValues(GameCore::Configuration::Game::Instance&)@plt>
    0x2c7d0ef: mov    ebx,eax
    0x2c7d0f1: lea    rdi,[rsp+0x8]
    0x2c7d0f6: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d0fb: mov    eax,ebx
    0x2c7d0fd: add    rsp,0xca0
    0x2c7d104: pop    rbx
    0x2c7d105: ret
    0x2c7d106: mov    rbx,rax
    0x2c7d109: lea    rdi,[rsp+0x8]
    0x2c7d10e: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d113: mov    rdi,rbx
    0x2c7d116: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7d0d0";
}
// XP2 pending 0x2c7d120
bool c6::messages::Context::ResolveRandomValues(Data::TypedVariantMap * pkConfig) {
    /* XP2 assembly
    0x2c7d120: push   rbx
    0x2c7d121: sub    rsp,0xca0
    0x2c7d128: lea    rbx,[rsp+0x8]
    0x2c7d12d: xor    edx,edx
    0x2c7d12f: mov    rdi,rbx
    0x2c7d132: call   1e55830 <GameCore::Configuration::Game::Instance::Instance(Data::TypedVariantMap*, bool)@plt>
    0x2c7d137: mov    rdi,rbx
    0x2c7d13a: call   1f298d0 <GameCore::Game::Initializer::ResolveRandomValues(GameCore::Configuration::Game::Instance&)@plt>
    0x2c7d13f: mov    ebx,eax
    0x2c7d141: lea    rdi,[rsp+0x8]
    0x2c7d146: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d14b: mov    eax,ebx
    0x2c7d14d: add    rsp,0xca0
    0x2c7d154: pop    rbx
    0x2c7d155: ret
    0x2c7d156: mov    rbx,rax
    0x2c7d159: lea    rdi,[rsp+0x8]
    0x2c7d15e: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d163: mov    rdi,rbx
    0x2c7d166: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7d120";
}
// XP2 pending 0x2c7d170
bool c6::messages::Context::ResolveDependentValues(Data::TypedVariantMap * pkConfig) {
    /* XP2 assembly
    0x2c7d170: push   rbx
    0x2c7d171: sub    rsp,0xca0
    0x2c7d178: lea    rbx,[rsp+0x8]
    0x2c7d17d: xor    edx,edx
    0x2c7d17f: mov    rdi,rbx
    0x2c7d182: call   1e55830 <GameCore::Configuration::Game::Instance::Instance(Data::TypedVariantMap*, bool)@plt>
    0x2c7d187: mov    rdi,rbx
    0x2c7d18a: call   1edc2f0 <GameCore::Game::Initializer::ResolveDependentValues(GameCore::Configuration::Game::Instance&)@plt>
    0x2c7d18f: mov    ebx,eax
    0x2c7d191: lea    rdi,[rsp+0x8]
    0x2c7d196: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d19b: mov    eax,ebx
    0x2c7d19d: add    rsp,0xca0
    0x2c7d1a4: pop    rbx
    0x2c7d1a5: ret
    0x2c7d1a6: mov    rbx,rax
    0x2c7d1a9: lea    rdi,[rsp+0x8]
    0x2c7d1ae: call   1e59420 <GameCore::Configuration::Game::Instance::~Instance()@plt>
    0x2c7d1b3: mov    rdi,rbx
    0x2c7d1b6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7d170";
}
// XP2 pending 0x2c7d220
void c6::messages::Context::InitializeSyncRandomSeed(int iSeed) {
    /* XP2 assembly
    0x2c7d220: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d224: mov    rax,QWORD PTR [rdi]
    0x2c7d227: mov    rax,QWORD PTR [rax+0x40]
    0x2c7d22b: jmp    rax
    */
    throw "TODO: reconstruct 0x2c7d220";
}
// XP2 pending 0x2c7d230
GameCore::Serializer::Result c6::messages::Context::Save(Serialization::OStream & saveStream) {
    /* XP2 assembly
    0x2c7d230: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d234: mov    rax,QWORD PTR [rdi]
    0x2c7d237: mov    rax,QWORD PTR [rax+0x80]
    0x2c7d23e: jmp    rax
    */
    throw "TODO: reconstruct 0x2c7d230";
}
// XP2 pending 0x2c7d240
GameCore::Serializer::Result c6::messages::Context::Load(Serialization::IStream & loadStream) {
    /* XP2 assembly
    0x2c7d240: push   rbp
    0x2c7d241: push   r14
    0x2c7d243: push   rbx
    0x2c7d244: mov    r14,rsi
    0x2c7d247: mov    rbx,rdi
    0x2c7d24a: xor    esi,esi
    0x2c7d24c: call   1fa69a0 <GameCore::Exports::Context::EnableCacheUpdates(bool)@plt>
    0x2c7d251: mov    ebp,eax
    0x2c7d253: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7d257: mov    rax,QWORD PTR [rdi]
    0x2c7d25a: mov    rsi,r14
    0x2c7d25d: call   QWORD PTR [rax+0x78]
    0x2c7d260: mov    ebx,eax
    0x2c7d262: movzx  esi,bpl
    0x2c7d266: call   1fa69a0 <GameCore::Exports::Context::EnableCacheUpdates(bool)@plt>
    0x2c7d26b: mov    eax,ebx
    0x2c7d26d: pop    rbx
    0x2c7d26e: pop    r14
    0x2c7d270: pop    rbp
    0x2c7d271: ret
    */
    throw "TODO: reconstruct 0x2c7d240";
}
// XP2 pending 0x2c7d2b0
GameCore::Serializer::Result c6::messages::Context::RestoreVisualState() {
    /* XP2 assembly
    0x2c7d2b0: push   rbp
    0x2c7d2b1: push   rbx
    0x2c7d2b2: push   rax
    0x2c7d2b3: mov    rbx,rdi
    0x2c7d2b6: xor    esi,esi
    0x2c7d2b8: call   1fa69a0 <GameCore::Exports::Context::EnableCacheUpdates(bool)@plt>
    0x2c7d2bd: mov    ebp,eax
    0x2c7d2bf: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7d2c3: mov    rax,QWORD PTR [rdi]
    0x2c7d2c6: call   QWORD PTR [rax+0x48]
    0x2c7d2c9: movzx  esi,bpl
    0x2c7d2cd: call   1fa69a0 <GameCore::Exports::Context::EnableCacheUpdates(bool)@plt>
    0x2c7d2d2: xor    eax,eax
    0x2c7d2d4: add    rsp,0x8
    0x2c7d2d8: pop    rbx
    0x2c7d2d9: pop    rbp
    0x2c7d2da: ret
    */
    throw "TODO: reconstruct 0x2c7d2b0";
}
// XP2 pending 0x2c7d2e0
GameCore::Serializer::Result c6::messages::Context::InitializeVisualState() {
    /* XP2 assembly
    0x2c7d2e0: push   rax
    0x2c7d2e1: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d2e5: mov    rax,QWORD PTR [rdi]
    0x2c7d2e8: call   QWORD PTR [rax+0x50]
    0x2c7d2eb: xor    eax,eax
    0x2c7d2ed: pop    rcx
    0x2c7d2ee: ret
    */
    throw "TODO: reconstruct 0x2c7d2e0";
}
// XP2 pending 0x2c7d290
void c6::messages::Context::OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, Data::TypedVariantKeyedContainer * pkValues) {
    /* XP2 assembly
    0x2c7d290: mov    edi,esi
    0x2c7d292: mov    esi,edx
    0x2c7d294: mov    edx,ecx
    0x2c7d296: mov    ecx,r8d
    0x2c7d299: mov    r8,r9
    0x2c7d29c: jmp    1f01b60 <GameCore::Messages::Manager::OnSaveComplete(int, int, int, bool, Data::TypedVariantKeyedContainer*)@plt>
    */
    throw "TODO: reconstruct 0x2c7d290";
}
// XP2 pending 0x2c7d2f0
void c6::messages::Context::StartupGame() {
    /* XP2 assembly
    0x2c7d2f0: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d2f4: mov    rax,QWORD PTR [rdi]
    0x2c7d2f7: jmp    QWORD PTR [rax+0x58]
    */
    throw "TODO: reconstruct 0x2c7d2f0";
}
// XP2 pending 0x2c7d300
void c6::messages::Context::ShutdownGame() {
    /* XP2 assembly
    0x2c7d300: mov    rdi,QWORD PTR [rdi+0x8]
    0x2c7d304: mov    rax,QWORD PTR [rdi]
    0x2c7d307: jmp    QWORD PTR [rax+0x60]
    */
    throw "TODO: reconstruct 0x2c7d300";
}
// XP2 pending 0x2c7d3d0
void c6::messages::Context::UpdateCache(const GameCore::Events::CacheEventData & kEvent) {
    /* XP2 assembly
    0x2c7d3d0: mov    rdi,rsi
    0x2c7d3d3: jmp    1f6b970 <GameCore::Cache::Dispatcher::Receive(GameCore::Events::CacheEventData const&)@plt>
    */
    throw "TODO: reconstruct 0x2c7d3d0";
}
// XP2 pending 0x2c7d3e0
void c6::messages::Context::UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren) {
    /* XP2 assembly
    0x2c7d3e0: push   rbp
    0x2c7d3e1: push   rbx
    0x2c7d3e2: push   rax
    0x2c7d3e3: mov    ebp,edx
    0x2c7d3e5: mov    rbx,rsi
    0x2c7d3e8: call   1f4ebb0 <GameCore::Cache::Context::EditInstance()@plt>
    0x2c7d3ed: mov    rcx,QWORD PTR [rax]
    0x2c7d3f0: mov    rcx,QWORD PTR [rcx+0xb0]
    0x2c7d3f7: mov    rdi,rax
    0x2c7d3fa: mov    rsi,rbx
    0x2c7d3fd: mov    edx,ebp
    0x2c7d3ff: add    rsp,0x8
    0x2c7d403: pop    rbx
    0x2c7d404: pop    rbp
    0x2c7d405: jmp    rcx
    */
    throw "TODO: reconstruct 0x2c7d3e0";
}
// XP2 pending 0x2c7d280
bool c6::messages::Context::EnableCacheUpdates(bool bState) {
    /* XP2 assembly
    0x2c7d280: mov    edi,esi
    0x2c7d282: jmp    1f0a670 <GameCore::Cache::Dispatcher::EnableUpdates(bool)@plt>
    */
    throw "TODO: reconstruct 0x2c7d280";
}
// XP2 pending 0x2c7d410
void c6::messages::Context::CachingEventPlaybackComplete() {
    /* XP2 assembly
    0x2c7d410: jmp    1f18f40 <GameCore::Cache::Dispatcher::CachingEventPlaybackComplete()@plt>
    */
    throw "TODO: reconstruct 0x2c7d410";
}
// XP2 pending 0x2c7d440
GameCore::Interfaces::IWorldBuilder1 * c6::messages::Context::GetWorldBuilder() {
    /* XP2 assembly
    0x2c7d440: push   r14
    0x2c7d442: push   rbx
    0x2c7d443: push   rax
    0x2c7d444: mov    rbx,rdi
    0x2c7d447: mov    edi,0x18
    0x2c7d44c: call   1fa2620 <GameCore::Exports::WorldBuilder::operator new(unsigned long)@plt>
    0x2c7d451: mov    r14,rax
    0x2c7d454: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c7d458: call   1f7a5c0 <GameCore::Context::Instance::GetWorldBuilder()@plt>
    0x2c7d45d: mov    rdi,r14
    0x2c7d460: mov    rsi,rax
    0x2c7d463: call   1f67d40 <GameCore::Exports::WorldBuilder::WorldBuilder(GameCore::WorldBuilder::Manager*)@plt>
    0x2c7d468: mov    rax,r14
    0x2c7d46b: add    rsp,0x8
    0x2c7d46f: pop    rbx
    0x2c7d470: pop    r14
    0x2c7d472: ret
    0x2c7d473: mov    rbx,rax
    0x2c7d476: mov    rdi,r14
    0x2c7d479: call   1e2c1f0 <GameCore::Exports::WorldBuilder::operator delete(void*)@plt>
    0x2c7d47e: mov    rdi,rbx
    0x2c7d481: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7d440";
}
// XP2 pending 0x2c7c9f0
void c6::messages::Context::SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    /* XP2 assembly
    0x2c7c9f0: mov    rdi,rsi
    0x2c7c9f3: jmp    1eddc90 <GameCore::Context::Globals::SetEngineUtility(GameCore::Interfaces::IEngineUtility1*)@plt>
    */
    throw "TODO: reconstruct 0x2c7c9f0";
}
// XP2 pending 0x2c7ca00
GameCore::Interfaces::IScriptSystemUtility1 * c6::messages::Context::GetScriptSystemUtility() {
    /* XP2 assembly
    0x2c7ca00: push   rbx
    0x2c7ca01: mov    al,BYTE PTR [rip+0xf8a2f1]        # 3c06cf8 <guard variable for GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca07: test   al,al
    0x2c7ca09: je     2c7ca14
    0x2c7ca0b: lea    rax,[rip+0xf8a2de]        # 3c06cf0 <GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca12: pop    rbx
    0x2c7ca13: ret
    0x2c7ca14: lea    rdi,[rip+0xf8a2dd]        # 3c06cf8 <guard variable for GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca1b: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x2c7ca20: test   eax,eax
    0x2c7ca22: je     2c7ca0b
    0x2c7ca24: lea    rdi,[rip+0xf8a2c5]        # 3c06cf0 <GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca2b: call   1f82500 <GameCore::Exports::ScriptSystemUtility::ScriptSystemUtility()@plt>
    0x2c7ca30: mov    rdi,QWORD PTR [rip+0xe97141]        # 3b13b78 <GameCore::Exports::ScriptSystemUtility::~ScriptSystemUtility()+0xe80fd8>
    0x2c7ca37: lea    rsi,[rip+0xf8a2b2]        # 3c06cf0 <GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca3e: lea    rdx,[rip+0xf8287b]        # 3bff2c0 <__dso_handle>
    0x2c7ca45: call   1f47140 <__cxa_atexit@plt>
    0x2c7ca4a: lea    rdi,[rip+0xf8a2a7]        # 3c06cf8 <guard variable for GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca51: call   1fb1160 <__cxa_guard_release@plt>
    0x2c7ca56: jmp    2c7ca0b
    0x2c7ca58: mov    rbx,rax
    0x2c7ca5b: lea    rdi,[rip+0xf8a296]        # 3c06cf8 <guard variable for GameCore::Exports::Context::GetScriptSystemUtility()::ms_kUtility>
    0x2c7ca62: call   1ee9f90 <__cxa_guard_abort@plt>
    0x2c7ca67: mov    rdi,rbx
    0x2c7ca6a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7ca00";
}
// XP2 pending 0x2c7e480
void c6::messages::Context::WriteHistoryLog() {
    /* XP2 assembly
    0x2c7e480: ret
    */
    throw "TODO: reconstruct 0x2c7e480";
}
// XP2 pending 0x2c7e4a0
void c6::messages::Context::SetProfileParameter(uint uiParameter, const Data::TypedVariant & kValue) {
    /* XP2 assembly
    0x2c7e4a0: push   rax
    0x2c7e4a1: cmp    esi,0x8654a066
    0x2c7e4a7: je     2c7e4c2
    0x2c7e4a9: cmp    esi,0xe30f371e
    0x2c7e4af: jne    2c7e4d2
    0x2c7e4b1: mov    rdi,rdx
    0x2c7e4b4: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x2c7e4b9: movzx  edi,al
    0x2c7e4bc: pop    rax
    0x2c7e4bd: jmp    1f00a70 <GameCore::Stopwatch::SetGlobalEnabled(bool)@plt>
    0x2c7e4c2: mov    rdi,rdx
    0x2c7e4c5: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2c7e4ca: mov    edi,eax
    0x2c7e4cc: pop    rax
    0x2c7e4cd: jmp    1e1a820 <GameCore::Stopwatch::SetLoggingDepth(int)@plt>
    0x2c7e4d2: pop    rax
    0x2c7e4d3: ret
    */
    throw "TODO: reconstruct 0x2c7e4a0";
}
// XP2 pending 0x2c7e4e0
void c6::messages::Context::SetProfileParameters(uint uiParameter, const GameCore::Interfaces::VariantParameters & kParameters) {
    /* XP2 assembly
    0x2c7e4e0: ret
    */
    throw "TODO: reconstruct 0x2c7e4e0";
}
// XP2 pending 0x2c7c6b0
void * c6::messages::Context::Allocate(size_t bytes) {
    /* XP2 assembly
    0x2c7c6b0: lea    rsi,[rip+0x2f9bc1]        # 2f76278 <typeinfo name for GameCore::Interfaces::ICityReligion1+0x28>
    0x2c7c6b7: mov    edx,0xfb
    0x2c7c6bc: mov    ecx,0x33
    0x2c7c6c1: xor    r8d,r8d
    0x2c7c6c4: jmp    1e125d0 <Platform::Malloc(unsigned long, char const*, int, int, int)@plt>
    */
    throw "TODO: reconstruct 0x2c7c6b0";
}
// XP2 pending 0x2c7c690
void c6::messages::Context::Free(void * p) {
    /* XP2 assembly
    0x2c7c690: jmp    1ecaec0 <Platform::Free(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c7c690";
}
// XP2 pending 0x2c7c6d0
c6::messages::Context::Context() {
    /* XP2 assembly
    0x2c7c6d0: push   rbp
    0x2c7c6d1: push   r14
    0x2c7c6d3: push   rbx
    0x2c7c6d4: mov    rbx,rdi
    0x2c7c6d7: call   1f1b100 <GameCore::Interfaces::IContext1::IContext1()@plt>
    0x2c7c6dc: mov    rax,QWORD PTR [rip+0xe915dd]        # 3b0dcc0 <vtable for GameCore::Exports::Context+0x22300>
    0x2c7c6e3: add    rax,0x10
    0x2c7c6e7: mov    QWORD PTR [rbx],rax
    0x2c7c6ea: mov    QWORD PTR [rbx+0x8],0x0
    0x2c7c6f2: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c7c6f7: mov    r14d,eax
    0x2c7c6fa: lea    rdx,[rip+0x2f9b77]        # 2f76278 <typeinfo name for GameCore::Interfaces::ICityReligion1+0x28>
    0x2c7c701: mov    edi,0x1a40
    0x2c7c706: mov    ecx,0x72
    0x2c7c70b: mov    r8d,0x33
    0x2c7c711: xor    r9d,r9d
    0x2c7c714: mov    esi,r14d
    0x2c7c717: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c7c71c: mov    rbp,rax
    0x2c7c71f: mov    rdi,rbp
    0x2c7c722: call   1e72f40 <GameCore::XP2::Context::Instance::Instance()@plt>
    0x2c7c727: mov    QWORD PTR [rbx+0x8],rbp
    0x2c7c72b: pop    rbx
    0x2c7c72c: pop    r14
    0x2c7c72e: pop    rbp
    0x2c7c72f: ret
    0x2c7c730: mov    rbx,rax
    0x2c7c733: lea    rdx,[rip+0x2f9b3e]        # 2f76278 <typeinfo name for GameCore::Interfaces::ICityReligion1+0x28>
    0x2c7c73a: mov    ecx,0x72
    0x2c7c73f: mov    r8d,0x33
    0x2c7c745: xor    r9d,r9d
    0x2c7c748: mov    rdi,rbp
    0x2c7c74b: mov    esi,r14d
    0x2c7c74e: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c7c753: mov    rdi,rbx
    0x2c7c756: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c7c6d0";
}
// XP2 pending 0x2c7c870
void c6::messages::Context::Destroy() {
    /* XP2 assembly
    0x2c7c870: ret
    */
    throw "TODO: reconstruct 0x2c7c870";
}
// XP2 pending 0x2c7c680
void c6::messages::Context::operator delete(void * p) {
    /* XP2 assembly
    0x2c7c680: push   rax
    0x2c7c681: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7c686: pop    rax
    0x2c7c687: ret
    0x2c7c688: mov    rdi,rax
    0x2c7c68b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7c680";
}
// XP2 pending 0x2c7c6a0
void * c6::messages::Context::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7c6a0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7c6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GamePaused
// XP2 pending 0x2d231c0
c6::messages::GamePaused::~GamePaused() {
    /* XP2 assembly
    0x2d231c0: push   rbx
    0x2d231c1: mov    rbx,rdi
    0x2d231c4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d231c9: mov    rdi,rbx
    0x2d231cc: pop    rbx
    0x2d231cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d231c0";
}
// XP2 pending 0x2d23190
void c6::messages::GamePaused::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23190: movzx  ecx,BYTE PTR [rdi+0x18]
    0x2d23194: lea    r8,[rip+0x261a09]        # 2f84ba4 <typeinfo name for GameCore::Messages::DiplomacyStatement+0x34>
    0x2d2319b: xor    eax,eax
    0x2d2319d: mov    rdi,rsi
    0x2d231a0: mov    rsi,rdx
    0x2d231a3: mov    rdx,r8
    0x2d231a6: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d23190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GameUpdate
// XP2 pending 0x2d23770
c6::messages::GameUpdate::~GameUpdate() {
    /* XP2 assembly
    0x2d23770: push   rbx
    0x2d23771: mov    rbx,rdi
    0x2d23774: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d23779: mov    rdi,rbx
    0x2d2377c: pop    rbx
    0x2d2377d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d23770";
}
// XP2 pending 0x2d23730
void c6::messages::GameUpdate::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d23730: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d23733: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d23737: movzx  r9d,BYTE PTR [rdi+0x20]
    0x2d2373c: lea    r10,[rip+0x26165c]        # 2f84d9f <typeinfo name for GameCore::Messages::GameTurnComplete+0xef>
    0x2d23743: xor    eax,eax
    0x2d23745: mov    rdi,rsi
    0x2d23748: mov    rsi,rdx
    0x2d2374b: mov    rdx,r10
    0x2d2374e: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d23730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::MessageEntry
// XP2 pending 0x2d25470
c6::messages::MessageEntry::~MessageEntry() {
    /* XP2 assembly
    0x2d25470: add    rdi,0x8
    0x2d25474: jmp    1e3e630 <eastl::vector<unsigned char, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2d25470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerConnectionChange
// XP2 pending 0x2d26ba0
c6::messages::PlayerConnectionChange::~PlayerConnectionChange() {
    /* XP2 assembly
    0x2d26ba0: push   rbx
    0x2d26ba1: mov    rbx,rdi
    0x2d26ba4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d26ba9: mov    rdi,rbx
    0x2d26bac: pop    rbx
    0x2d26bad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d26ba0";
}
// XP2 pending 0x2d26b60
void c6::messages::PlayerConnectionChange::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d26b60: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d26b63: movzx  r8d,BYTE PTR [rdi+0x1c]
    0x2d26b68: movzx  r9d,BYTE PTR [rdi+0x1d]
    0x2d26b6d: lea    r10,[rip+0x25e4b6]        # 2f8502a <GameCore::Messages::RECORD_STREAM_VERSION+0xee>
    0x2d26b74: xor    eax,eax
    0x2d26b76: mov    rdi,rsi
    0x2d26b79: mov    rsi,rdx
    0x2d26b7c: mov    rdx,r10
    0x2d26b7f: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d26b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerRetire
// XP2 pending 0x2d270b0
c6::messages::PlayerRetire::~PlayerRetire() {
    /* XP2 assembly
    0x2d270b0: push   rbx
    0x2d270b1: mov    rbx,rdi
    0x2d270b4: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d270b9: mov    rdi,rbx
    0x2d270bc: pop    rbx
    0x2d270bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d270b0";
}
// XP2 pending 0x2d27080
void c6::messages::PlayerRetire::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d27080: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d27083: lea    r8,[rip+0x25dbb8]        # 2f84c42 <typeinfo name for GameCore::Messages::GamePaused+0x32>
    0x2d2708a: xor    eax,eax
    0x2d2708c: mov    rdi,rsi
    0x2d2708f: mov    rsi,rdx
    0x2d27092: mov    rdx,r8
    0x2d27095: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d27080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSnapshotStatus
// XP2 pending 0x2d27700
c6::messages::PlayerSnapshotStatus::~PlayerSnapshotStatus() {
    /* XP2 assembly
    0x2d27700: push   rbx
    0x2d27701: mov    rbx,rdi
    0x2d27704: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d27709: mov    rdi,rbx
    0x2d2770c: pop    rbx
    0x2d2770d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d27700";
}
// XP2 pending 0x2d27680
void c6::messages::PlayerSnapshotStatus::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d27680: movzx  r8d,BYTE PTR [rdi+0x1c]
    0x2d27685: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d27688: mov    r9d,DWORD PTR [rdi+0x20]
    0x2d2768c: lea    r10,[rip+0x25dc74]        # 2f85307 <typeinfo name for GameCore::Messages::PlayerRetire+0x117>
    0x2d27693: xor    eax,eax
    0x2d27695: mov    rdi,rsi
    0x2d27698: mov    rsi,rdx
    0x2d2769b: mov    rdx,r10
    0x2d2769e: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d27680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSwap
// XP2 pending 0x2d27a10
c6::messages::PlayerSwap::~PlayerSwap() {
    /* XP2 assembly
    0x2d27a10: push   rbx
    0x2d27a11: mov    rbx,rdi
    0x2d27a14: call   1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    0x2d27a19: mov    rdi,rbx
    0x2d27a1c: pop    rbx
    0x2d27a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d27a10";
}
// XP2 pending 0x2d279e0
void c6::messages::PlayerSwap::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d279e0: mov    ecx,DWORD PTR [rdi+0x18]
    0x2d279e3: mov    r8d,DWORD PTR [rdi+0x1c]
    0x2d279e7: lea    r9,[rip+0x25d9e8]        # 2f853d6 <typeinfo name for GameCore::Messages::PlayerSnapshotStatus+0x36>
    0x2d279ee: xor    eax,eax
    0x2d279f0: mov    rdi,rsi
    0x2d279f3: mov    rsi,rdx
    0x2d279f6: mov    rdx,r9
    0x2d279f9: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d279e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::BaseMessage
// XP2 pending 0x203bd50
c6::messages::BaseMessage::~BaseMessage() {
    /* XP2 assembly
    0x203bd50: ret
    */
    throw "TODO: reconstruct 0x203bd50";
}
// XP2 pending 0x2d21450
c6::messages::BaseMessage::~BaseMessage() {
    /* XP2 assembly
    0x2d21450: ud2
    */
    throw "TODO: reconstruct 0x2d21450";
}
// XP2 pending 0x2d20f20
void c6::messages::BaseMessage::DebugPrint(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d20f20: push   r15
    0x2d20f22: push   r14
    0x2d20f24: push   rbx
    0x2d20f25: mov    rbx,rdx
    0x2d20f28: mov    r14,rsi
    0x2d20f2b: mov    r15,rdi
    0x2d20f2e: mov    rcx,QWORD PTR [r15+0x10]
    0x2d20f32: lea    rdx,[rip+0x2636bf]        # 2f845f8 <RecycledIDContainerVersion_Current+0x4>
    0x2d20f39: xor    eax,eax
    0x2d20f3b: mov    rdi,r14
    0x2d20f3e: mov    rsi,rbx
    0x2d20f41: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d20f46: test   eax,eax
    0x2d20f48: jle    2d20f6d
    0x2d20f4a: cmp    eax,ebx
    0x2d20f4c: jge    2d20f6d
    0x2d20f4e: mov    rcx,QWORD PTR [r15]
    0x2d20f51: mov    rcx,QWORD PTR [rcx+0x38]
    0x2d20f55: cdqe
    0x2d20f57: add    r14,rax
    0x2d20f5a: sub    rbx,rax
    0x2d20f5d: mov    rdi,r15
    0x2d20f60: mov    rsi,r14
    0x2d20f63: mov    rdx,rbx
    0x2d20f66: pop    rbx
    0x2d20f67: pop    r14
    0x2d20f69: pop    r15
    0x2d20f6b: jmp    rcx
    0x2d20f6d: pop    rbx
    0x2d20f6e: pop    r14
    0x2d20f70: pop    r15
    0x2d20f72: ret
    */
    throw "TODO: reconstruct 0x2d20f20";
}
#endif // XP2 scaffold

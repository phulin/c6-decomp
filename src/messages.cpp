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
    throw "TODO: reconstruct 0x2c7c760";
}
// XP2 pending 0x2c7c7c0
void * c6::messages::Context::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c7c7c0";
}
// XP2 pending 0x2c7c880
GameCore::Exports::Context * c6::messages::Context::Create() {
    throw "TODO: reconstruct 0x2c7c880";
}
// XP2 pending 0x2c7c8d0
void c6::messages::Context::Destroy(GameCore::Exports::Context * pkContext) {
    throw "TODO: reconstruct 0x2c7c8d0";
}
// XP2 pending 0x2c7c960
void c6::messages::Context::DestroyAll() {
    throw "TODO: reconstruct 0x2c7c960";
}
// XP2 pending 0x2c7c9a0
void c6::messages::Context::Initialize() {
    throw "TODO: reconstruct 0x2c7c9a0";
}
// XP2 pending 0x2c7c7a0
void c6::messages::Context::Uninitialize() {
    throw "TODO: reconstruct 0x2c7c7a0";
}
// XP2 pending 0x2c7c9b0
bool c6::messages::Context::IsInitialied() {
    throw "TODO: reconstruct 0x2c7c9b0";
}
// XP2 pending 0x2c7c9d0
bool c6::messages::Context::InitializeDatabase(Database::IDatabaseConnection1 * db) const {
    throw "TODO: reconstruct 0x2c7c9d0";
}
// XP2 pending 0x2c7c9e0
bool c6::messages::Context::ValidateDatabase(Database::IDatabaseConnection1 * db) const {
    throw "TODO: reconstruct 0x2c7c9e0";
}
// XP2 pending 0x2c7e3d0
void c6::messages::Context::InitializeTuner() {
    throw "TODO: reconstruct 0x2c7e3d0";
}
// XP2 pending 0x2c7e3f0
bool c6::messages::Context::IsTunerStateLoaded(const Types::IOPath * pszPath) {
    throw "TODO: reconstruct 0x2c7e3f0";
}
// XP2 pending 0x2c7e410
void c6::messages::Context::LoadTunerState(const Types::IOPath * pszPath) {
    throw "TODO: reconstruct 0x2c7e410";
}
// XP2 pending 0x2c7e430
void c6::messages::Context::UnloadTunerState(const Types::IOPath * pszPath) {
    throw "TODO: reconstruct 0x2c7e430";
}
// XP2 pending 0x2c7e450
void c6::messages::Context::UnloadAllTunerStates(const Types::IOPath * pszPath) {
    throw "TODO: reconstruct 0x2c7e450";
}
// XP2 pending 0x2c7c810
Types::GUID c6::messages::Context::GetDLLGUID() {
    throw "TODO: reconstruct 0x2c7c810";
}
// XP2 pending 0x2c7c820
const char * c6::messages::Context::GetDLLVersion() {
    throw "TODO: reconstruct 0x2c7c820";
}
// XP2 pending 0x2c7c830
void c6::messages::Context::GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const {
    throw "TODO: reconstruct 0x2c7c830";
}
// XP2 pending 0x2c7ca70
int c6::messages::Context::GetMaxPlayers() const {
    throw "TODO: reconstruct 0x2c7ca70";
}
// XP2 pending 0x2c7ca80
GameCore::PlayerTypes c6::messages::Context::GetLocalPlayer() const {
    throw "TODO: reconstruct 0x2c7ca80";
}
// XP2 pending 0x2c7cab0
GameCore::PlayerTypes c6::messages::Context::GetLocalObserver() const {
    throw "TODO: reconstruct 0x2c7cab0";
}
// XP2 pending 0x2c7cae0
GameCore::Interfaces::IGame1 * c6::messages::Context::GetGame() {
    throw "TODO: reconstruct 0x2c7cae0";
}
// XP2 pending 0x2c7cb40
GameCore::Interfaces::IGameAsynch1 * c6::messages::Context::GetGameAsynch() {
    throw "TODO: reconstruct 0x2c7cb40";
}
// XP2 pending 0x2c7cb90
const GameCore::Interfaces::IGame1 * c6::messages::Context::GetCacheGame() const {
    throw "TODO: reconstruct 0x2c7cb90";
}
// XP2 pending 0x2c7cbd0
GameCore::Interfaces::IMap1 * c6::messages::Context::GetMap() {
    throw "TODO: reconstruct 0x2c7cbd0";
}
// XP2 pending 0x2c7cc40
const GameCore::Interfaces::IMap1 * c6::messages::Context::GetCacheMap() const {
    throw "TODO: reconstruct 0x2c7cc40";
}
// XP2 pending 0x2c7cc80
GameCore::Interfaces::IPlayer1 * c6::messages::Context::GetPlayer(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2c7cc80";
}
// XP2 pending 0x2c7cd00
const GameCore::Interfaces::IPlayer1 * c6::messages::Context::GetCachePlayer(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2c7cd00";
}
// XP2 pending 0x2c7cd50
GameCore::Interfaces::IPlayerVisibilityManager1 * c6::messages::Context::GetPlayerVisibilityManager() {
    throw "TODO: reconstruct 0x2c7cd50";
}
// XP2 pending 0x2c7cdc0
const GameCore::Interfaces::IPlayerVisibilityManager1 * c6::messages::Context::GetCachePlayerVisibilityManager() const {
    throw "TODO: reconstruct 0x2c7cdc0";
}
// XP2 pending 0x2c7ce10
GameCore::Interfaces::IUnitOperations1 * c6::messages::Context::GetUnitOperations() {
    throw "TODO: reconstruct 0x2c7ce10";
}
// XP2 pending 0x2c7ce50
GameCore::Interfaces::IUnitCommands1 * c6::messages::Context::GetUnitCommands() {
    throw "TODO: reconstruct 0x2c7ce50";
}
// XP2 pending 0x2c7ced0
GameCore::Interfaces::ICityOperations1 * c6::messages::Context::GetCityOperations() {
    throw "TODO: reconstruct 0x2c7ced0";
}
// XP2 pending 0x2c7ce90
GameCore::Interfaces::ICityCommands1 * c6::messages::Context::GetCityCommands() {
    throw "TODO: reconstruct 0x2c7ce90";
}
// XP2 pending 0x2c7cf10
GameCore::Interfaces::ICalendar1 * c6::messages::Context::GetCalendar() {
    throw "TODO: reconstruct 0x2c7cf10";
}
// XP2 pending 0x2c7cf50
GameCore::Interfaces::IDefinitions1 * c6::messages::Context::GetDefinitions() {
    throw "TODO: reconstruct 0x2c7cf50";
}
// XP2 pending 0x2c7cf90
GameCore::Interfaces::IDiplomacyManager1 * c6::messages::Context::GetDiplomacyManager() {
    throw "TODO: reconstruct 0x2c7cf90";
}
// XP2 pending 0x2c7cfd0
GameCore::Interfaces::IYieldManager1 * c6::messages::Context::GetYieldManager() {
    throw "TODO: reconstruct 0x2c7cfd0";
}
// XP2 pending 0x2c7d030
GameCore::Interfaces::IGameCapabilities1 * c6::messages::Context::GetGameCapabilities() {
    throw "TODO: reconstruct 0x2c7d030";
}
// XP2 pending 0x2c7d080
void c6::messages::Context::SetConfiguration(const Data::TypedVariantMap & kSourceConfig) {
    throw "TODO: reconstruct 0x2c7d080";
}
// XP2 pending 0x2c7d090
const Data::TypedVariantMap & c6::messages::Context::GetConfiguration() const {
    throw "TODO: reconstruct 0x2c7d090";
}
// XP2 pending 0x2c7d0b0
bool c6::messages::Context::InitializeNewGame(const Data::TypedVariantMap * pkSourceConfig, GameCore::Interfaces::IErrorResults1 * pkErrors) {
    throw "TODO: reconstruct 0x2c7d0b0";
}
// XP2 pending 0x2c7d1c0
bool c6::messages::Context::SetCivilizationDefaults(Data::TypedVariantMap * pkConfig, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2c7d1c0";
}
// XP2 pending 0x2c7d0d0
bool c6::messages::Context::ResolveScriptedValues(Data::TypedVariantMap * pkConfig) {
    throw "TODO: reconstruct 0x2c7d0d0";
}
// XP2 pending 0x2c7d120
bool c6::messages::Context::ResolveRandomValues(Data::TypedVariantMap * pkConfig) {
    throw "TODO: reconstruct 0x2c7d120";
}
// XP2 pending 0x2c7d170
bool c6::messages::Context::ResolveDependentValues(Data::TypedVariantMap * pkConfig) {
    throw "TODO: reconstruct 0x2c7d170";
}
// XP2 pending 0x2c7d220
void c6::messages::Context::InitializeSyncRandomSeed(int iSeed) {
    throw "TODO: reconstruct 0x2c7d220";
}
// XP2 pending 0x2c7d230
GameCore::Serializer::Result c6::messages::Context::Save(Serialization::OStream & saveStream) {
    throw "TODO: reconstruct 0x2c7d230";
}
// XP2 pending 0x2c7d240
GameCore::Serializer::Result c6::messages::Context::Load(Serialization::IStream & loadStream) {
    throw "TODO: reconstruct 0x2c7d240";
}
// XP2 pending 0x2c7d2b0
GameCore::Serializer::Result c6::messages::Context::RestoreVisualState() {
    throw "TODO: reconstruct 0x2c7d2b0";
}
// XP2 pending 0x2c7d2e0
GameCore::Serializer::Result c6::messages::Context::InitializeVisualState() {
    throw "TODO: reconstruct 0x2c7d2e0";
}
// XP2 pending 0x2c7d290
void c6::messages::Context::OnSaveComplete(int eResult, int eType, int eStateType, bool bIsAutosave, Data::TypedVariantKeyedContainer * pkValues) {
    throw "TODO: reconstruct 0x2c7d290";
}
// XP2 pending 0x2c7d2f0
void c6::messages::Context::StartupGame() {
    throw "TODO: reconstruct 0x2c7d2f0";
}
// XP2 pending 0x2c7d300
void c6::messages::Context::ShutdownGame() {
    throw "TODO: reconstruct 0x2c7d300";
}
// XP2 pending 0x2c7d3d0
void c6::messages::Context::UpdateCache(const GameCore::Events::CacheEventData & kEvent) {
    throw "TODO: reconstruct 0x2c7d3d0";
}
// XP2 pending 0x2c7d3e0
void c6::messages::Context::UpdateCache(const GameCore::Player::ComponentID & kID, bool bUpdateChildren) {
    throw "TODO: reconstruct 0x2c7d3e0";
}
// XP2 pending 0x2c7d280
bool c6::messages::Context::EnableCacheUpdates(bool bState) {
    throw "TODO: reconstruct 0x2c7d280";
}
// XP2 pending 0x2c7d410
void c6::messages::Context::CachingEventPlaybackComplete() {
    throw "TODO: reconstruct 0x2c7d410";
}
// XP2 pending 0x2c7d440
GameCore::Interfaces::IWorldBuilder1 * c6::messages::Context::GetWorldBuilder() {
    throw "TODO: reconstruct 0x2c7d440";
}
// XP2 pending 0x2c7c9f0
void c6::messages::Context::SetEngineInterface(GameCore::Interfaces::IEngineUtility1 * pkInterface) {
    throw "TODO: reconstruct 0x2c7c9f0";
}
// XP2 pending 0x2c7ca00
GameCore::Interfaces::IScriptSystemUtility1 * c6::messages::Context::GetScriptSystemUtility() {
    throw "TODO: reconstruct 0x2c7ca00";
}
// XP2 pending 0x2c7e480
void c6::messages::Context::WriteHistoryLog() {
    throw "TODO: reconstruct 0x2c7e480";
}
// XP2 pending 0x2c7e4a0
void c6::messages::Context::SetProfileParameter(uint uiParameter, const Data::TypedVariant & kValue) {
    throw "TODO: reconstruct 0x2c7e4a0";
}
// XP2 pending 0x2c7e4e0
void c6::messages::Context::SetProfileParameters(uint uiParameter, const GameCore::Interfaces::VariantParameters & kParameters) {
    throw "TODO: reconstruct 0x2c7e4e0";
}
// XP2 pending 0x2c7c6b0
void * c6::messages::Context::Allocate(size_t bytes) {
    throw "TODO: reconstruct 0x2c7c6b0";
}
// XP2 pending 0x2c7c690
void c6::messages::Context::Free(void * p) {
    throw "TODO: reconstruct 0x2c7c690";
}
// XP2 pending 0x2c7c6d0
c6::messages::Context::Context() {
    throw "TODO: reconstruct 0x2c7c6d0";
}
// XP2 pending 0x2c7c870
void c6::messages::Context::Destroy() {
    throw "TODO: reconstruct 0x2c7c870";
}
// XP2 pending 0x2c7c680
void c6::messages::Context::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c7c680";
}
// XP2 pending 0x2c7c6a0
void * c6::messages::Context::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c7c6a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GamePaused
// XP2 pending 0x2d231c0
c6::messages::GamePaused::~GamePaused() {
    throw "TODO: reconstruct 0x2d231c0";
}
// XP2 pending 0x2d23190
void c6::messages::GamePaused::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d23190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::GameUpdate
// XP2 pending 0x2d23770
c6::messages::GameUpdate::~GameUpdate() {
    throw "TODO: reconstruct 0x2d23770";
}
// XP2 pending 0x2d23730
void c6::messages::GameUpdate::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d23730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::MessageEntry
// XP2 pending 0x2d25470
c6::messages::MessageEntry::~MessageEntry() {
    throw "TODO: reconstruct 0x2d25470";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerConnectionChange
// XP2 pending 0x2d26ba0
c6::messages::PlayerConnectionChange::~PlayerConnectionChange() {
    throw "TODO: reconstruct 0x2d26ba0";
}
// XP2 pending 0x2d26b60
void c6::messages::PlayerConnectionChange::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d26b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerRetire
// XP2 pending 0x2d270b0
c6::messages::PlayerRetire::~PlayerRetire() {
    throw "TODO: reconstruct 0x2d270b0";
}
// XP2 pending 0x2d27080
void c6::messages::PlayerRetire::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d27080";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSnapshotStatus
// XP2 pending 0x2d27700
c6::messages::PlayerSnapshotStatus::~PlayerSnapshotStatus() {
    throw "TODO: reconstruct 0x2d27700";
}
// XP2 pending 0x2d27680
void c6::messages::PlayerSnapshotStatus::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d27680";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerSwap
// XP2 pending 0x2d27a10
c6::messages::PlayerSwap::~PlayerSwap() {
    throw "TODO: reconstruct 0x2d27a10";
}
// XP2 pending 0x2d279e0
void c6::messages::PlayerSwap::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d279e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::WorldBuilder::Manager
// XP2 pending 0x2d5dfc0
GameCore::WorldBuilder::Manager::Manager() {
    throw "TODO: reconstruct 0x2d5dfc0";
}
// XP2 pending 0x290d890
GameCore::WorldBuilder::Manager::~Manager() {
    throw "TODO: reconstruct 0x290d890";
}
// XP2 pending 0x2d5e0e0
void GameCore::WorldBuilder::Manager::Initialize() {
    throw "TODO: reconstruct 0x2d5e0e0";
}
// XP2 pending 0x2d5e170
void GameCore::WorldBuilder::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2d5e170";
}
// XP2 pending 0x2d5e1f0
void GameCore::WorldBuilder::Manager::StartupGame() {
    throw "TODO: reconstruct 0x2d5e1f0";
}
// XP2 pending 0x2d5e180
void GameCore::WorldBuilder::Manager::ShutdownGame() {
    throw "TODO: reconstruct 0x2d5e180";
}
// XP2 pending 0x2d5ea40
bool GameCore::WorldBuilder::Manager::IsUnserializing() const {
    throw "TODO: reconstruct 0x2d5ea40";
}
// XP2 pending 0x2d5ea50
bool GameCore::WorldBuilder::Manager::IsGenerating() const {
    throw "TODO: reconstruct 0x2d5ea50";
}
// XP2 pending 0x2d5e200
bool GameCore::WorldBuilder::Manager::IsMod() const {
    throw "TODO: reconstruct 0x2d5e200";
}
// XP2 pending 0x2d5e210
void GameCore::WorldBuilder::Manager::SetMod(bool bState) {
    throw "TODO: reconstruct 0x2d5e210";
}
// XP2 pending 0x2d5e220
bool GameCore::WorldBuilder::Manager::IsAdvancedMode() const {
    throw "TODO: reconstruct 0x2d5e220";
}
// XP2 pending 0x2d5e230
void GameCore::WorldBuilder::Manager::SetAdvancedMode(bool bNewValue) {
    throw "TODO: reconstruct 0x2d5e230";
}
// XP2 pending 0x2d5e240
const Types::GUID & GameCore::WorldBuilder::Manager::GetID() const {
    throw "TODO: reconstruct 0x2d5e240";
}
// XP2 pending 0x2d5e160
void GameCore::WorldBuilder::Manager::SetID(Types::GUID & kID) {
    throw "TODO: reconstruct 0x2d5e160";
}
// XP2 pending 0x2d414b0
GameCore::WorldBuilder::Player::Manager & GameCore::WorldBuilder::Manager::GetPlayerManager() {
    throw "TODO: reconstruct 0x2d414b0";
}
// XP2 pending 0x2d41710
GameCore::WorldBuilder::Unit::Manager & GameCore::WorldBuilder::Manager::GetUnitManager() {
    throw "TODO: reconstruct 0x2d41710";
}
// XP2 pending 0x2d41970
GameCore::WorldBuilder::City::Manager & GameCore::WorldBuilder::Manager::GetCityManager() {
    throw "TODO: reconstruct 0x2d41970";
}
// XP2 pending 0x2d41bd0
GameCore::WorldBuilder::Map::Manager & GameCore::WorldBuilder::Manager::GetMapManager() {
    throw "TODO: reconstruct 0x2d41bd0";
}
// XP2 pending 0x2d420a0
GameCore::WorldBuilder::Command::Manager & GameCore::WorldBuilder::Manager::GetCommandManager() {
    throw "TODO: reconstruct 0x2d420a0";
}
// XP2 pending 0x2d41e30
GameCore::WorldBuilder::Mod::Manager & GameCore::WorldBuilder::Manager::GetModManager() {
    throw "TODO: reconstruct 0x2d41e30";
}
// XP2 pending 0x2d42090
GameCore::WorldBuilder::Configuration::Manager & GameCore::WorldBuilder::Manager::GetConfigurationManager() {
    throw "TODO: reconstruct 0x2d42090";
}
// XP2 pending 0x2d5e270
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::CreateSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    throw "TODO: reconstruct 0x2d5e270";
}
// XP2 pending 0x2d5e2f0
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::OpenSerializationDatabase(const Types::IOPath * pszPath, GameCore::WorldBuilder::SerializationDatabase::ErrorCode * pkErrorCode) {
    throw "TODO: reconstruct 0x2d5e2f0";
}
// XP2 pending 0x2d5e9f0
Database::IDatabaseConnection1 * GameCore::WorldBuilder::Manager::GetSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e9f0";
}
// XP2 pending 0x2d5e350
bool GameCore::WorldBuilder::Manager::ReadFromSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e350";
}
// XP2 pending 0x2d5e4f0
bool GameCore::WorldBuilder::Manager::ReadGameStateFromSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e4f0";
}
// XP2 pending 0x2d5e5a0
bool GameCore::WorldBuilder::Manager::ReadConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig) {
    throw "TODO: reconstruct 0x2d5e5a0";
}
// XP2 pending 0x2d5e5e0
bool GameCore::WorldBuilder::Manager::ReadRequiredConfigurationFromSerializationDatabase(GameCore::Configuration::Game::Instance & kConfig) {
    throw "TODO: reconstruct 0x2d5e5e0";
}
// XP2 pending 0x2d5e620
bool GameCore::WorldBuilder::Manager::ResolvePlayerRemapping(GameCore::Configuration::Game::Instance & kConfig) {
    throw "TODO: reconstruct 0x2d5e620";
}
// XP2 pending 0x2d5e960
bool GameCore::WorldBuilder::Manager::WriteToSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e960";
}
// XP2 pending 0x2d5e2d0
void GameCore::WorldBuilder::Manager::CloseSerializationDatabase() {
    throw "TODO: reconstruct 0x2d5e2d0";
}
// XP2 pending 0x2d5ea20
void GameCore::WorldBuilder::Manager::PreSave() {
    throw "TODO: reconstruct 0x2d5ea20";
}
// XP2 pending 0x2d5ea60
void GameCore::WorldBuilder::Manager::SetVisibilityPreviewPlayer(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2d5ea60";
}
// XP2 pending 0x2d420b0
void GameCore::WorldBuilder::Manager::ClearVisibilityPreviewPlayer() {
    throw "TODO: reconstruct 0x2d420b0";
}
// XP2 pending 0x2d5ea90
void GameCore::WorldBuilder::Manager::OnVisibilityChanged(GameCore::PlayerTypes ePlayer, int iPlot, bool bRevealed) {
    throw "TODO: reconstruct 0x2d5ea90";
}
// XP2 pending 0x2d5e6f0
bool GameCore::WorldBuilder::Manager::GetBoolean(const char * pszValue) {
    throw "TODO: reconstruct 0x2d5e6f0";
}
// XP2 pending 0x2d5e4e0
GameCore::WorldBuilder::Manager & GameCore::WorldBuilder::Manager::GetInstance() {
    throw "TODO: reconstruct 0x2d5e4e0";
}
// XP2 pending 0x2d5e440
bool GameCore::WorldBuilder::Manager::ReadMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    throw "TODO: reconstruct 0x2d5e440";
}
// XP2 pending 0x2d5e730
bool GameCore::WorldBuilder::Manager::WriteMetaData(GameCore::WorldBuilder::IDatabasePtr pkDatabase) {
    throw "TODO: reconstruct 0x2d5e730";
}
// XP2 pending 0x2d5e670
bool GameCore::WorldBuilder::Manager::ApplyMetaDataAttribute(const char * pszName, const char * pszValue) {
    throw "TODO: reconstruct 0x2d5e670";
}
#endif // XP2 scaffold

#include "c6/player_operation_requests.hpp"

#include "c6/city_operation_requests.hpp"
#include "c6/message_stream.hpp"

#include <stdexcept>

namespace c6::player_operations {
namespace {
using message_stream::Write;

template<class T>
T read(std::istream& in) {
    T value;
    message_stream::Read(in, value);
    return value;
}

// Local adapter for the host's typed vector map. XP2 passes option 1, so
// a nonempty default-managed request has a name length even for unknown keys.
constexpr Hash names_header = 0x80000001;
constexpr Hash array_flag = 0x20000000, owned_array = 0x21000000, count_mask = 0x00ffffff;
constexpr Hash max_parameters = 4096;
constexpr std::uint16_t int32_tag = 2, uint32_tag = 3, char8_tag = 5;
using Bytes = std::vector<std::uint8_t>;

void writeValue(std::ostream& out, const Parameters::Entry& entry) {
    const auto& value = entry.second;
    const auto* text = std::get_if<std::string>(&value);
    const auto* bytes = std::get_if<Bytes>(&value);
    const auto* array = std::get_if<Array>(&value);
    Write(out, text || bytes ? char8_tag : (entry.signed_integer ? int32_tag : uint32_tag));
    Write(out, std::uint16_t{0});
    if (const auto* scalar = std::get_if<Hash>(&value)) {
        Write(out, 0u);
        Write(out, 0u);
        Write(out, *scalar);
        return;
    }

    const auto length = text ? std::char_traits<char>::length(text->c_str()) : 0;
    const auto count = array ? array->size() : bytes ? bytes->size() : length ? length + 1 : 0;
    if (count > count_mask) throw std::length_error("player parameter array too large");
    Write(out, count ? owned_array | Hash(count) : array_flag);
    Write(out, array ? 4u : 1u);
    if (!count) Write(out, 0u);
    else if (array) {
        for (Hash word : *array) Write(out, word);
    } else if (bytes) {
        out.write(reinterpret_cast<const char*>(bytes->data()), count);
    } else {
        out.write(text->c_str(), count);
    }
    if (!out) throw std::runtime_error("player parameter write failed");
}

Value readValue(std::istream& in, bool& signed_integer) {
    const auto type = read<std::uint16_t>(in);
    const auto modifiers = read<std::uint16_t>(in);
    const auto flags = read<Hash>(in);
    const auto width = read<Hash>(in);
    signed_integer = type == int32_tag;
    const bool integer = signed_integer || type == uint32_tag;
    if (modifiers || (!integer && type != char8_tag))
        throw std::runtime_error("unsupported player parameter type");
    if (!flags && !width && integer) return read<Hash>(in);
    if (width != (integer ? 4u : 1u)) throw std::runtime_error("invalid player parameter width");
    if (flags == array_flag) {
        // The host's inline32 reader clears the array flag and bits here.
        read<Hash>(in);
        if (integer) return Hash{0};
        return std::string{};
    }
    if ((flags & ~count_mask) != owned_array)
        throw std::runtime_error("unsupported player parameter storage");

    const auto count = flags & count_mask;
    if (integer) {
        Array words;
        for (Hash i = 0; i < count; ++i) words.push_back(read<Hash>(in));
        return words;
    }
    std::string text;
    for (Hash i = 0; i < count; ++i) text.push_back(read<char>(in));
    if (!text.empty() && text.find('\0') == text.size() - 1) {
        text.pop_back();
        return text;
    }
    return Bytes(text.begin(), text.end());
}

void writeParameters(std::ostream& out, const Parameters& parameters) {
    if (parameters.size() > max_parameters) throw std::length_error("too many player parameters");
    if (!parameters.empty()) Write(out, names_header);
    Write(out, Hash(parameters.size()));
    for (const auto& entry : parameters) {
        Write(out, entry.first);
        const auto size = std::uint16_t(std::char_traits<char>::length(entry.name.c_str()));
        Write(out, size);
        out.write(entry.name.data(), size);
        writeValue(out, entry);
    }
}

void readParameters(std::istream& in, Parameters& parameters) {
    parameters.clear();
    const auto header = read<Hash>(in);
    const bool prefixed = header >> 31;
    const auto count = prefixed ? read<Hash>(in) : header;
    if (count > max_parameters) throw std::length_error("too many player parameters");
    for (Hash i = 0; i < count; ++i) {
        Parameters::Entry entry{read<Hash>(in)};
        if (prefixed && (header & 1)) {
            entry.name.resize(read<std::uint16_t>(in));
            if (!in.read(entry.name.data(), entry.name.size()))
                throw std::runtime_error("short player parameter name");
        }
        entry.second = readValue(in, entry.signed_integer);
        parameters.set(std::move(entry));
    }
}

} // namespace

// Linux XP2 RVA 0x2d26e60
void WriteOperation(std::ostream& out, Operation operation) {
    Write(out, operation);
}

// Linux XP2 RVA 0x2d26ea0
Operation ReadOperation(std::istream& in) {
    return read<Operation>(in);
}

// Linux XP2 RVA 0x2d26e80
void WriteMode(std::ostream& out, Id mode) {
    Write(out, mode);
}

// Linux XP2 RVA 0x2d26ec0
Id ReadMode(std::istream& in) {
    return read<Id>(in);
}

// Linux XP2 RVA 0x2d26c10
void WriteRequest(std::ostream& out, const Request& request) {
    WriteOperation(out, request.type);
    WriteMode(out, request.mode);
    writeParameters(out, request.GetParameters());
}

// Linux XP2 RVA 0x2d26c50
void ReadRequest(std::istream& in, Request& request) {
    request.type = ReadOperation(in);
    request.mode = ReadMode(in);
    readParameters(in, request.EditParameters());
}

// Linux XP2 RVA 0x2d26ee0
std::string_view Message::GetInstanceName() { return "PlayerOperation"; }

// Linux XP2 RVA 0x2d26c90
Message::Message() : name(GetInstanceName()) {}

// Linux XP2 RVA 0x2d26ce0
Message::Message(Id player, const Request& order) : Message() {
    Init(player, order);
}

// Linux XP2 RVA 0x2d26d60
void Message::Init(Id player, const Request& order) {
    owner = player;
    request = order;
}

// Linux XP2 RVA 0x2d26f30
std::unique_ptr<Message> Message::CreateMessage() {
    return std::make_unique<Message>();
}

// Linux XP2 RVA 0x2d26fa0
bool Message::GetUnreadiesTurn() const { return true; }

// Linux XP2 RVA 0x2d26d80
void Message::PutInBufferBody(std::ostream& out) const {
    Write(out, owner);
    WriteRequest(out, request);
}

// Linux XP2 RVA 0x2d26db0
void Message::SetFromBufferBody(std::istream& in) {
    owner = read<Id>(in);
    ReadRequest(in, request);
}

// Linux XP2 RVA 0x2d26d70
void Message::Execute(const Manager& manager) const {
    if (owner == manager.player) manager.Process(request);
}

// Linux XP2 RVA 0x271c950
const CachedTurn* Cache::GetPlayer(Id player) const {
    return Hash(player) < players.size() ? players[player] : nullptr;
}

// Linux XP2 RVA 0x2c7e3b0
bool CanStartPlayerOperation(const Manager& manager, Operation type, const Parameters& parameters,
                             bool visible_only, Parameters* results) {
    return manager.CanStart(type, parameters, visible_only, results);
}

// Linux XP2 RVA 0x2c7e2f0
void RequestPlayerOperation(const Cache& cache, const Manager& manager, Operation type,
                            const Parameters& parameters) {
    if (Hash(manager.player) >= 64) return;
    const auto* player = cache.GetPlayer(manager.player);
    if (!player || (!player->IsTurnActive() && type != Operation::start_observer_mode)) return;
    Request request;
    // XP2 constructs and sends the message even after a failed conversion.
    (void)manager.MakeRequest(type, parameters, request);
    cache.broadcast(Message{manager.player, request});
}

} // namespace c6::player_operations

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Manager
// XP2 pending 0x2763c20
c6::player_operations::Cache::~Cache() {
    throw "TODO: reconstruct 0x2763c20";
}
// XP2 pending 0x27e36e0
c6::player_operations::Cache::Cache() {
    throw "TODO: reconstruct 0x27e36e0";
}
// XP2 pending 0x27e39b0
void c6::player_operations::Cache::Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects) {
    throw "TODO: reconstruct 0x27e39b0";
}
// XP2 pending 0x27e3ce0
void c6::player_operations::Cache::Uninitialize() {
    throw "TODO: reconstruct 0x27e3ce0";
}
// XP2 pending 0x27d3390
bool c6::player_operations::Cache::IsInitialized() const {
    throw "TODO: reconstruct 0x27d3390";
}
// XP2 pending 0x27e3e30
void c6::player_operations::Cache::Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck) {
    throw "TODO: reconstruct 0x27e3e30";
}
// XP2 pending 0x27e4100
void c6::player_operations::Cache::Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27e4100";
}
// XP2 pending 0x27e4120
void c6::player_operations::Cache::Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27e4120";
}
// XP2 pending 0x27e3cd0
void c6::player_operations::Cache::InitializeLists() {
    throw "TODO: reconstruct 0x27e3cd0";
}
// XP2 pending 0x2715d10
bool c6::player_operations::Cache::IsValid(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2715d10";
}
// XP2 pending 0x27e41e0
bool c6::player_operations::Cache::IsAlive(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27e41e0";
}
// XP2 pending 0x27e4220
bool c6::player_operations::Cache::IsBarbarian(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27e4220";
}
// XP2 pending 0x27e4260
bool c6::player_operations::Cache::IsMajor(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27e4260";
}
// XP2 pending 0x27e42a0
bool c6::player_operations::Cache::IsMinor(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27e42a0";
}
// XP2 pending 0x2722890
GameCore::PlayerTypes c6::player_operations::Cache::GetLocalPlayer() const {
    throw "TODO: reconstruct 0x2722890";
}
// XP2 pending 0x27228a0
GameCore::PlayerTypes c6::player_operations::Cache::GetLocalObserver() const {
    throw "TODO: reconstruct 0x27228a0";
}
// XP2 pending 0x27228b0
bool c6::player_operations::Cache::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x27228b0";
}
// XP2 pending 0x27228e0
GameCore::Cache::Player::Instance & c6::player_operations::Cache::EditPlayer(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x27228e0";
}
// XP2 pending 0x2715c90
const GameCore::Cache::Player::Instance * c6::player_operations::Cache::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2715c90";
}
// XP2 pending 0x27e44f0
GameCore::Cache::Player::Instance * c6::player_operations::Cache::EditValidPlayer(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x27e44f0";
}
// XP2 pending 0x278a430
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAlive() const {
    throw "TODO: reconstruct 0x278a430";
}
// XP2 pending 0x2717a60
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveIDs() const {
    throw "TODO: reconstruct 0x2717a60";
}
// XP2 pending 0x278a3d0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetWasEverAlive() const {
    throw "TODO: reconstruct 0x278a3d0";
}
// XP2 pending 0x27a3090
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetWasEverAliveIDs() const {
    throw "TODO: reconstruct 0x27a3090";
}
// XP2 pending 0x27a6480
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAliveMajors() const {
    throw "TODO: reconstruct 0x27a6480";
}
// XP2 pending 0x27a6490
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveMajorIDs() const {
    throw "TODO: reconstruct 0x27a6490";
}
// XP2 pending 0x27a64a0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetWasEverAliveMajors() const {
    throw "TODO: reconstruct 0x27a64a0";
}
// XP2 pending 0x27a64b0
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetWasEverAliveMajorIDs() const {
    throw "TODO: reconstruct 0x27a64b0";
}
// XP2 pending 0x27a64c0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAliveMinors() const {
    throw "TODO: reconstruct 0x27a64c0";
}
// XP2 pending 0x27a64d0
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveMinorIDs() const {
    throw "TODO: reconstruct 0x27a64d0";
}
// XP2 pending 0x27a64e0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAliveBarbarians() const {
    throw "TODO: reconstruct 0x27a64e0";
}
// XP2 pending 0x27a64f0
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveBarbarianIDs() const {
    throw "TODO: reconstruct 0x27a64f0";
}
// XP2 pending 0x27a6570
int c6::player_operations::Cache::GetAliveMajorsCount() const {
    throw "TODO: reconstruct 0x27a6570";
}
// XP2 pending 0x27a6590
int c6::player_operations::Cache::GetAliveMinorsCount() const {
    throw "TODO: reconstruct 0x27a6590";
}
// XP2 pending 0x27a65a0
int c6::player_operations::Cache::GetAliveBarbariansCount() const {
    throw "TODO: reconstruct 0x27a65a0";
}
// XP2 pending 0x27a6580
int c6::player_operations::Cache::GetWasEverAliveMajorsCount() const {
    throw "TODO: reconstruct 0x27a6580";
}
// XP2 pending 0x27a6560
int c6::player_operations::Cache::GetWasEverAliveCount() const {
    throw "TODO: reconstruct 0x27a6560";
}
// XP2 pending 0x27f5e50
const int * c6::player_operations::Cache::GetPlayerToIndex() const {
    throw "TODO: reconstruct 0x27f5e50";
}
// XP2 pending 0x279b5c0
const GameCore::PlayerTypes * c6::player_operations::Cache::GetPlayerToID() const {
    throw "TODO: reconstruct 0x279b5c0";
}
// XP2 pending 0x27e42e0
GameCore::Cache::Player::Manager & c6::player_operations::Cache::GetInstance() {
    throw "TODO: reconstruct 0x27e42e0";
}
// XP2 pending 0x27e3910
void c6::player_operations::Cache::ClearLists() {
    throw "TODO: reconstruct 0x27e3910";
}
// XP2 pending 0x27e3f00
void c6::player_operations::Cache::UpdateLists() {
    throw "TODO: reconstruct 0x27e3f00";
}
// XP2 pending 0x27e3b10
GameCore::Cache::Player::Instance * c6::player_operations::Cache::AllocateInstance(GameCore::PlayerTypes eID) {
    throw "TODO: reconstruct 0x27e3b10";
}
// XP2 pending 0x27e3d80
void c6::player_operations::Cache::DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Cache::Player::Instance * pkInstance) {
    throw "TODO: reconstruct 0x27e3d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerOperation
// XP2 pending 0x203b5f0
c6::player_operations::Message::~Message() {
    throw "TODO: reconstruct 0x203b5f0";
}
// XP2 pending 0x2d26f10
c6::player_operations::Message::~Message() {
    throw "TODO: reconstruct 0x2d26f10";
}
// XP2 pending 0x2d26de0
void c6::player_operations::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d26de0";
}
#endif // XP2 scaffold

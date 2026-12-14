#include "c6/player_operations/player_operation_requests.hpp"

#include "c6/city_operation_requests.hpp"
#include "c6/message_stream/message_stream.hpp"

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

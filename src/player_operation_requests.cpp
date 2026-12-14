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
    /* XP2 assembly
    0x2763c20: push   rbx
    0x2763c21: mov    rbx,rdi
    0x2763c24: lea    rdi,[rbx+0x1590]
    0x2763c2b: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c30: lea    rdi,[rbx+0x1460]
    0x2763c37: call   1f934f0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c3c: lea    rdi,[rbx+0x1330]
    0x2763c43: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c48: lea    rdi,[rbx+0x1108]
    0x2763c4f: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c54: lea    rdi,[rbx+0xfd8]
    0x2763c5b: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c60: lea    rdi,[rbx+0xdb0]
    0x2763c67: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c6c: lea    rdi,[rbx+0xc80]
    0x2763c73: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c78: lea    rdi,[rbx+0xa58]
    0x2763c7f: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c84: lea    rdi,[rbx+0x928]
    0x2763c8b: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c90: lea    rdi,[rbx+0x700]
    0x2763c97: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763c9c: lea    rdi,[rbx+0x5d0]
    0x2763ca3: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763ca8: lea    rdi,[rbx+0x3a8]
    0x2763caf: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763cb4: lea    rdi,[rbx+0x278]
    0x2763cbb: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763cc0: lea    rdi,[rbx+0x50]
    0x2763cc4: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x2763cc9: lea    rdi,[rbx+0x38]
    0x2763ccd: call   1eb0ec0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> > > >::~__vector_base()@plt>
    0x2763cd2: lea    rdi,[rbx+0x20]
    0x2763cd6: call   1eac090 <std::__1::__vector_base<GameCore::Cache::Player::Instance*, std::__1::allocator<GameCore::Cache::Player::Instance*> >::~__vector_base()@plt>
    0x2763cdb: add    rbx,0x8
    0x2763cdf: mov    rdi,rbx
    0x2763ce2: pop    rbx
    0x2763ce3: jmp    1eac090 <std::__1::__vector_base<GameCore::Cache::Player::Instance*, std::__1::allocator<GameCore::Cache::Player::Instance*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2763c20";
}
// XP2 pending 0x27e36e0
c6::player_operations::Cache::Cache() {
    /* XP2 assembly
    0x27e36e0: push   rbp
    0x27e36e1: push   r15
    0x27e36e3: push   r14
    0x27e36e5: push   r13
    0x27e36e7: push   r12
    0x27e36e9: push   rbx
    0x27e36ea: sub    rsp,0x48
    0x27e36ee: mov    rbx,rdi
    0x27e36f1: xorps  xmm0,xmm0
    0x27e36f4: movups XMMWORD PTR [rbx+0x38],xmm0
    0x27e36f8: movups XMMWORD PTR [rbx+0x28],xmm0
    0x27e36fc: movups XMMWORD PTR [rbx+0x18],xmm0
    0x27e3700: lea    r14,[rbx+0x50]
    0x27e3704: movups XMMWORD PTR [rbx+0x8],xmm0
    0x27e3708: mov    QWORD PTR [rbx+0x48],0x0
    0x27e3710: mov    rdi,r14
    0x27e3713: call   1ee87a0 <eastl::fixed_vector<GameCore::Cache::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e3718: lea    r13,[rbx+0x278]
    0x27e371f: mov    rdi,r13
    0x27e3722: mov    QWORD PTR [rsp+0x40],r14
    0x27e3727: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e372c: lea    r15,[rbx+0x3a8]
    0x27e3733: mov    rdi,r15
    0x27e3736: mov    QWORD PTR [rsp+0x38],r13
    0x27e373b: call   1ee87a0 <eastl::fixed_vector<GameCore::Cache::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e3740: lea    r12,[rbx+0x5d0]
    0x27e3747: mov    rdi,r12
    0x27e374a: mov    QWORD PTR [rsp+0x30],r15
    0x27e374f: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e3754: lea    rbp,[rbx+0x700]
    0x27e375b: mov    rdi,rbp
    0x27e375e: mov    QWORD PTR [rsp+0x28],r12
    0x27e3763: call   1ee87a0 <eastl::fixed_vector<GameCore::Cache::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e3768: lea    rdi,[rbx+0x928]
    0x27e376f: mov    QWORD PTR [rsp+0x18],rdi
    0x27e3774: mov    QWORD PTR [rsp+0x20],rbp
    0x27e3779: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e377e: lea    rdi,[rbx+0xa58]
    0x27e3785: mov    QWORD PTR [rsp+0x10],rdi
    0x27e378a: call   1ee87a0 <eastl::fixed_vector<GameCore::Cache::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e378f: lea    rbp,[rbx+0xc80]
    0x27e3796: mov    rdi,rbp
    0x27e3799: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e379e: mov    QWORD PTR [rsp+0x8],rbp
    0x27e37a3: lea    rdi,[rbx+0xdb0]
    0x27e37aa: mov    QWORD PTR [rsp],rdi
    0x27e37ae: call   1ee87a0 <eastl::fixed_vector<GameCore::Cache::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e37b3: lea    rbp,[rbx+0xfd8]
    0x27e37ba: mov    rdi,rbp
    0x27e37bd: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e37c2: lea    r14,[rbx+0x1108]
    0x27e37c9: mov    rdi,r14
    0x27e37cc: call   1ee87a0 <eastl::fixed_vector<GameCore::Cache::Player::Instance*, 64ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e37d1: lea    r15,[rbx+0x1330]
    0x27e37d8: mov    rdi,r15
    0x27e37db: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e37e0: lea    r12,[rbx+0x1460]
    0x27e37e7: mov    rdi,r12
    0x27e37ea: call   1f50690 <eastl::fixed_vector<int, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e37ef: lea    rdi,[rbx+0x1590]
    0x27e37f6: call   1ef85e0 <eastl::fixed_vector<GameCore::PlayerTypes, 65ul, true, eastl::allocator>::fixed_vector()@plt>
    0x27e37fb: mov    QWORD PTR [rip+0x141fc5e],rbx        # 3c03460 <GameCore::Cache::Player::ms_pkInstance>
    0x27e3802: mov    QWORD PTR [rbx+0x16c0],0xffffffffffffffff
    0x27e380d: mov    BYTE PTR [rbx],0x0
    0x27e3810: mov    rdi,rbx
    0x27e3813: add    rsp,0x48
    0x27e3817: pop    rbx
    0x27e3818: pop    r12
    0x27e381a: pop    r13
    0x27e381c: pop    r14
    0x27e381e: pop    r15
    0x27e3820: pop    rbp
    0x27e3821: jmp    1e57330 <GameCore::Cache::Player::Manager::ClearLists()@plt>
    0x27e3826: mov    r13,rax
    0x27e3829: mov    rdi,r12
    0x27e382c: call   1f934f0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e3831: jmp    27e3836
    0x27e3833: mov    r13,rax
    0x27e3836: mov    rdi,r15
    0x27e3839: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e383e: jmp    27e3843
    0x27e3840: mov    r13,rax
    0x27e3843: mov    rdi,r14
    0x27e3846: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e384b: jmp    27e3850
    0x27e384d: mov    r13,rax
    0x27e3850: mov    rdi,rbp
    0x27e3853: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e3858: jmp    27e385d
    0x27e385a: mov    r13,rax
    0x27e385d: mov    rdi,QWORD PTR [rsp]
    0x27e3861: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e3866: mov    rdi,QWORD PTR [rsp+0x8]
    0x27e386b: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e3870: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e3875: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e387a: mov    rdi,QWORD PTR [rsp+0x18]
    0x27e387f: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e3884: mov    rdi,QWORD PTR [rsp+0x20]
    0x27e3889: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e388e: mov    rdi,QWORD PTR [rsp+0x28]
    0x27e3893: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e3898: mov    rdi,QWORD PTR [rsp+0x30]
    0x27e389d: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e38a2: mov    rdi,QWORD PTR [rsp+0x38]
    0x27e38a7: call   1ec0180 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e38ac: mov    rdi,QWORD PTR [rsp+0x40]
    0x27e38b1: call   1f51470 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::~vector()@plt>
    0x27e38b6: lea    rdi,[rbx+0x38]
    0x27e38ba: call   1eb0ec0 <std::__1::__vector_base<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> > > >::~__vector_base()@plt>
    0x27e38bf: lea    rbp,[rbx+0x8]
    0x27e38c3: add    rbx,0x20
    0x27e38c7: mov    rdi,rbx
    0x27e38ca: call   1eac090 <std::__1::__vector_base<GameCore::Cache::Player::Instance*, std::__1::allocator<GameCore::Cache::Player::Instance*> >::~__vector_base()@plt>
    0x27e38cf: mov    rdi,rbp
    0x27e38d2: call   1eac090 <std::__1::__vector_base<GameCore::Cache::Player::Instance*, std::__1::allocator<GameCore::Cache::Player::Instance*> >::~__vector_base()@plt>
    0x27e38d7: mov    rdi,r13
    0x27e38da: call   1f76d40 <_Unwind_Resume@plt>
    0x27e38df: mov    r13,rax
    0x27e38e2: jmp    27e3866
    0x27e38e4: mov    r13,rax
    0x27e38e7: jmp    27e3870
    0x27e38e9: mov    r13,rax
    0x27e38ec: jmp    27e387a
    0x27e38ee: mov    r13,rax
    0x27e38f1: jmp    27e3884
    0x27e38f3: mov    r13,rax
    0x27e38f6: jmp    27e388e
    0x27e38f8: mov    r13,rax
    0x27e38fb: jmp    27e3898
    0x27e38fd: mov    r13,rax
    0x27e3900: jmp    27e38a2
    0x27e3902: mov    r13,rax
    0x27e3905: jmp    27e38ac
    0x27e3907: mov    r13,rax
    0x27e390a: jmp    27e38b6
    */
    throw "TODO: reconstruct 0x27e36e0";
}
// XP2 pending 0x27e39b0
void c6::player_operations::Cache::Initialize(const GameCore::Player::Manager * pkManager, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27e39b0: push   rbp
    0x27e39b1: push   r15
    0x27e39b3: push   r14
    0x27e39b5: push   r13
    0x27e39b7: push   r12
    0x27e39b9: push   rbx
    0x27e39ba: sub    rsp,0x18
    0x27e39be: mov    r15d,edx
    0x27e39c1: mov    r14,rsi
    0x27e39c4: mov    rbp,rdi
    0x27e39c7: mov    BYTE PTR [rbp+0x0],0x1
    0x27e39cb: mov    rdi,r14
    0x27e39ce: call   1f38290 <GameCore::Player::Manager::GetLocalPlayer() const@plt>
    0x27e39d3: mov    DWORD PTR [rbp+0x16c0],eax
    0x27e39d9: mov    rdi,r14
    0x27e39dc: call   1e11dd0 <GameCore::Player::Manager::GetLocalObserver() const@plt>
    0x27e39e1: mov    DWORD PTR [rbp+0x16c4],eax
    0x27e39e7: lea    rbx,[rbp+0x1460]
    0x27e39ee: mov    rdi,rbx
    0x27e39f1: call   1f834e0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e39f6: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x27e39fe: lea    rdx,[rsp+0x8]
    0x27e3a03: mov    esi,0x41
    0x27e3a08: mov    rdi,rbx
    0x27e3a0b: call   1e66a40 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::resize(unsigned int, int const&)@plt>
    0x27e3a10: lea    rbx,[rbp+0x1590]
    0x27e3a17: mov    rdi,rbx
    0x27e3a1a: call   1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3a1f: mov    DWORD PTR [rsp+0x8],0xffffffff
    0x27e3a27: lea    rdx,[rsp+0x8]
    0x27e3a2c: mov    esi,0x41
    0x27e3a31: mov    rdi,rbx
    0x27e3a34: call   1e9ec20 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::resize(unsigned int, GameCore::PlayerTypes const&)@plt>
    0x27e3a39: lea    rdi,[rbp+0x20]
    0x27e3a3d: mov    rax,QWORD PTR [rbp+0x20]
    0x27e3a41: mov    QWORD PTR [rbp+0x28],rax
    0x27e3a45: mov    QWORD PTR [rsp+0x8],0x0
    0x27e3a4e: lea    rdx,[rsp+0x8]
    0x27e3a53: mov    esi,0x41
    0x27e3a58: call   1e94860 <std::__1::vector<GameCore::Cache::Player::Instance*, std::__1::allocator<GameCore::Cache::Player::Instance*> >::resize(unsigned long, GameCore::Cache::Player::Instance* const&)@plt>
    0x27e3a5d: lea    rdi,[rbp+0x8]
    0x27e3a61: mov    rax,QWORD PTR [rbp+0x8]
    0x27e3a65: mov    QWORD PTR [rsp+0x10],rbp
    0x27e3a6a: mov    QWORD PTR [rbp+0x10],rax
    0x27e3a6e: mov    QWORD PTR [rsp+0x8],0x0
    0x27e3a77: lea    rdx,[rsp+0x8]
    0x27e3a7c: mov    esi,0x41
    0x27e3a81: call   1e94860 <std::__1::vector<GameCore::Cache::Player::Instance*, std::__1::allocator<GameCore::Cache::Player::Instance*> >::resize(unsigned long, GameCore::Cache::Player::Instance* const&)@plt>
    0x27e3a86: mov    r12,r14
    0x27e3a89: mov    rdi,r14
    0x27e3a8c: call   1e8f900 <GameCore::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27e3a91: mov    rbx,rax
    0x27e3a94: mov    rdi,rbx
    0x27e3a97: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27e3a9c: mov    rbp,rax
    0x27e3a9f: mov    rdi,rbx
    0x27e3aa2: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27e3aa7: mov    r13,rax
    0x27e3aaa: cmp    rbp,r13
    0x27e3aad: je     27e3af3
    0x27e3aaf: movzx  r15d,r15b
    0x27e3ab3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27e3ac0: mov    ebx,DWORD PTR [rbp+0x0]
    0x27e3ac3: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e3ac8: mov    esi,ebx
    0x27e3aca: call   1e3f3c0 <GameCore::Cache::Player::Manager::AllocateInstance(GameCore::PlayerTypes)@plt>
    0x27e3acf: mov    r14,rax
    0x27e3ad2: mov    rdi,r12
    0x27e3ad5: mov    esi,ebx
    0x27e3ad7: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e3adc: mov    rdi,r14
    0x27e3adf: mov    rsi,rax
    0x27e3ae2: mov    edx,r15d
    0x27e3ae5: call   1e99eb0 <GameCore::Cache::Player::Instance::Initialize(GameCore::Player::Instance const*, bool)@plt>
    0x27e3aea: add    rbp,0x4
    0x27e3aee: cmp    r13,rbp
    0x27e3af1: jne    27e3ac0
    0x27e3af3: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e3af8: call   1e72d20 <GameCore::Cache::Player::Manager::InitializeLists()@plt>
    0x27e3afd: add    rsp,0x18
    0x27e3b01: pop    rbx
    0x27e3b02: pop    r12
    0x27e3b04: pop    r13
    0x27e3b06: pop    r14
    0x27e3b08: pop    r15
    0x27e3b0a: pop    rbp
    0x27e3b0b: ret
    */
    throw "TODO: reconstruct 0x27e39b0";
}
// XP2 pending 0x27e3ce0
void c6::player_operations::Cache::Uninitialize() {
    /* XP2 assembly
    0x27e3ce0: push   rbp
    0x27e3ce1: push   r15
    0x27e3ce3: push   r14
    0x27e3ce5: push   rbx
    0x27e3ce6: push   rax
    0x27e3ce7: mov    r14,rdi
    0x27e3cea: mov    rbx,QWORD PTR [r14+0x38]
    0x27e3cee: mov    r15,QWORD PTR [r14+0x40]
    0x27e3cf2: cmp    rbx,r15
    0x27e3cf5: je     27e3d2d
    0x27e3cf7: nop    WORD PTR [rax+rax*1+0x0]
    0x27e3d00: mov    rdi,QWORD PTR [rbx]
    0x27e3d03: test   rdi,rdi
    0x27e3d06: je     27e3d24
    0x27e3d08: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e3d0d: mov    ebp,eax
    0x27e3d0f: mov    rdi,QWORD PTR [rbx]
    0x27e3d12: call   1f7a900 <GameCore::Cache::Player::Instance::Uninitialize()@plt>
    0x27e3d17: mov    rdx,QWORD PTR [rbx]
    0x27e3d1a: mov    rdi,r14
    0x27e3d1d: mov    esi,ebp
    0x27e3d1f: call   1f0db50 <GameCore::Cache::Player::Manager::DeallocateInstance(GameCore::PlayerTypes, GameCore::Cache::Player::Instance*)@plt>
    0x27e3d24: add    rbx,0x8
    0x27e3d28: cmp    r15,rbx
    0x27e3d2b: jne    27e3d00
    0x27e3d2d: mov    r15,QWORD PTR [r14+0x38]
    0x27e3d31: mov    rbp,QWORD PTR [r14+0x40]
    0x27e3d35: cmp    rbp,r15
    0x27e3d38: je     27e3d6a
    0x27e3d3a: nop    WORD PTR [rax+rax*1+0x0]
    0x27e3d40: mov    rbx,QWORD PTR [rbp-0x8]
    0x27e3d44: mov    QWORD PTR [rbp-0x8],0x0
    0x27e3d4c: lea    rbp,[rbp-0x8]
    0x27e3d50: test   rbx,rbx
    0x27e3d53: je     27e3d65
    0x27e3d55: mov    rdi,rbx
    0x27e3d58: call   1efd5d0 <GameCore::Cache::Player::Instance::~Instance()@plt>
    0x27e3d5d: mov    rdi,rbx
    0x27e3d60: call   1e79f60 <operator delete(void*)@plt>
    0x27e3d65: cmp    r15,rbp
    0x27e3d68: jne    27e3d40
    0x27e3d6a: mov    QWORD PTR [r14+0x40],r15
    0x27e3d6e: mov    BYTE PTR [r14],0x0
    0x27e3d72: add    rsp,0x8
    0x27e3d76: pop    rbx
    0x27e3d77: pop    r14
    0x27e3d79: pop    r15
    0x27e3d7b: pop    rbp
    0x27e3d7c: ret
    */
    throw "TODO: reconstruct 0x27e3ce0";
}
// XP2 pending 0x27d3390
bool c6::player_operations::Cache::IsInitialized() const {
    /* XP2 assembly
    0x27d3390: mov    al,BYTE PTR [rdi]
    0x27d3392: ret
    */
    throw "TODO: reconstruct 0x27d3390";
}
// XP2 pending 0x27e3e30
void c6::player_operations::Cache::Update(const GameCore::Player::Manager * pkManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27e3e30: push   rbp
    0x27e3e31: push   r15
    0x27e3e33: push   r14
    0x27e3e35: push   r13
    0x27e3e37: push   r12
    0x27e3e39: push   rbx
    0x27e3e3a: sub    rsp,0x18
    0x27e3e3e: mov    r15d,ecx
    0x27e3e41: mov    r13d,edx
    0x27e3e44: mov    rbx,rsi
    0x27e3e47: mov    rbp,rdi
    0x27e3e4a: mov    rdi,rbx
    0x27e3e4d: call   1f38290 <GameCore::Player::Manager::GetLocalPlayer() const@plt>
    0x27e3e52: mov    DWORD PTR [rbp+0x16c0],eax
    0x27e3e58: mov    rdi,rbx
    0x27e3e5b: call   1e11dd0 <GameCore::Player::Manager::GetLocalObserver() const@plt>
    0x27e3e60: mov    DWORD PTR [rbp+0x16c4],eax
    0x27e3e66: mov    QWORD PTR [rsp+0x10],rbx
    0x27e3e6b: mov    rdi,rbx
    0x27e3e6e: call   1e8f900 <GameCore::Player::Manager::GetWasEverAliveIDs() const@plt>
    0x27e3e73: mov    r14,rax
    0x27e3e76: mov    rdi,r14
    0x27e3e79: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x27e3e7e: mov    rbx,rax
    0x27e3e81: mov    rdi,r14
    0x27e3e84: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x27e3e89: cmp    rbx,rax
    0x27e3e8c: je     27e3edf
    0x27e3e8e: movzx  ecx,r13b
    0x27e3e92: mov    DWORD PTR [rsp+0xc],ecx
    0x27e3e96: movzx  r12d,r15b
    0x27e3e9a: nop    WORD PTR [rax+rax*1+0x0]
    0x27e3ea0: mov    r14d,DWORD PTR [rbx]
    0x27e3ea3: mov    rdi,rbp
    0x27e3ea6: mov    esi,r14d
    0x27e3ea9: mov    r13,rax
    0x27e3eac: call   1e8fe40 <GameCore::Cache::Player::Manager::EditPlayer(GameCore::PlayerTypes)@plt>
    0x27e3eb1: mov    r15,rax
    0x27e3eb4: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e3eb9: mov    esi,r14d
    0x27e3ebc: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e3ec1: mov    rdi,r15
    0x27e3ec4: mov    rsi,rax
    0x27e3ec7: mov    edx,DWORD PTR [rsp+0xc]
    0x27e3ecb: mov    ecx,r12d
    0x27e3ece: call   1e20c30 <GameCore::Cache::Player::Instance::Update(GameCore::Player::Instance const*, bool, bool)@plt>
    0x27e3ed3: mov    rax,r13
    0x27e3ed6: add    rbx,0x4
    0x27e3eda: cmp    rax,rbx
    0x27e3edd: jne    27e3ea0
    0x27e3edf: mov    rdi,rbp
    0x27e3ee2: add    rsp,0x18
    0x27e3ee6: pop    rbx
    0x27e3ee7: pop    r12
    0x27e3ee9: pop    r13
    0x27e3eeb: pop    r14
    0x27e3eed: pop    r15
    0x27e3eef: pop    rbp
    0x27e3ef0: jmp    1fb5b40 <GameCore::Cache::Player::Manager::UpdateLists()@plt>
    */
    throw "TODO: reconstruct 0x27e3e30";
}
// XP2 pending 0x27e4100
void c6::player_operations::Cache::Update(const GameCore::Cache::Player::EventStream::PlayerManagerEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27e4100: mov    eax,DWORD PTR [rsi]
    0x27e4102: mov    DWORD PTR [rdi+0x16c0],eax
    0x27e4108: mov    eax,DWORD PTR [rsi+0x4]
    0x27e410b: mov    DWORD PTR [rdi+0x16c4],eax
    0x27e4111: jmp    1fb5b40 <GameCore::Cache::Player::Manager::UpdateLists()@plt>
    */
    throw "TODO: reconstruct 0x27e4100";
}
// XP2 pending 0x27e4120
void c6::player_operations::Cache::Update(const GameCore::Cache::Player::EventStream::PlayerInitializationEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27e4120: push   rbp
    0x27e4121: push   r15
    0x27e4123: push   r14
    0x27e4125: push   rbx
    0x27e4126: push   rax
    0x27e4127: mov    r15d,edx
    0x27e412a: mov    rbx,rsi
    0x27e412d: mov    r14,rdi
    0x27e4130: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e4135: cmp    BYTE PTR [rbx+0x4],0x0
    0x27e4139: mov    esi,DWORD PTR [rbx]
    0x27e413b: je     27e4186
    0x27e413d: mov    rdi,rax
    0x27e4140: call   1f4dc30 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e4145: mov    rbp,rax
    0x27e4148: mov    esi,DWORD PTR [rbx]
    0x27e414a: mov    rdi,r14
    0x27e414d: call   1f7c870 <GameCore::Cache::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x27e4152: test   rax,rax
    0x27e4155: jne    27e4161
    0x27e4157: mov    esi,DWORD PTR [rbx]
    0x27e4159: mov    rdi,r14
    0x27e415c: call   1e3f3c0 <GameCore::Cache::Player::Manager::AllocateInstance(GameCore::PlayerTypes)@plt>
    0x27e4161: movzx  edx,r15b
    0x27e4165: mov    rdi,rax
    0x27e4168: mov    rsi,rbp
    0x27e416b: call   1e99eb0 <GameCore::Cache::Player::Instance::Initialize(GameCore::Player::Instance const*, bool)@plt>
    0x27e4170: call   1eaab40 <GameCore::Cache::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27e4175: mov    esi,DWORD PTR [rbx]
    0x27e4177: mov    edx,0x1
    0x27e417c: mov    rdi,rax
    0x27e417f: call   1f41290 <GameCore::Cache::Map::Player::Visibility::Manager::InitializePlayer(GameCore::PlayerTypes, bool)@plt>
    0x27e4184: jmp    27e41c8
    0x27e4186: mov    rdi,r14
    0x27e4189: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e418e: test   al,al
    0x27e4190: je     27e41c8
    0x27e4192: call   1eaab40 <GameCore::Cache::Map::Player::Visibility::Manager::GetInstance()@plt>
    0x27e4197: mov    esi,DWORD PTR [rbx]
    0x27e4199: mov    rdi,rax
    0x27e419c: call   1e22c50 <GameCore::Cache::Map::Player::Visibility::Manager::UninitializePlayer(GameCore::PlayerTypes)@plt>
    0x27e41a1: mov    esi,DWORD PTR [rbx]
    0x27e41a3: mov    rdi,r14
    0x27e41a6: call   1f7c870 <GameCore::Cache::Player::Manager::EditValidPlayer(GameCore::PlayerTypes)@plt>
    0x27e41ab: mov    rbp,rax
    0x27e41ae: test   rbp,rbp
    0x27e41b1: je     27e41c8
    0x27e41b3: mov    rdi,rbp
    0x27e41b6: call   1f7a900 <GameCore::Cache::Player::Instance::Uninitialize()@plt>
    0x27e41bb: mov    esi,DWORD PTR [rbx]
    0x27e41bd: mov    rdi,r14
    0x27e41c0: mov    rdx,rbp
    0x27e41c3: call   1f0db50 <GameCore::Cache::Player::Manager::DeallocateInstance(GameCore::PlayerTypes, GameCore::Cache::Player::Instance*)@plt>
    0x27e41c8: mov    rdi,r14
    0x27e41cb: add    rsp,0x8
    0x27e41cf: pop    rbx
    0x27e41d0: pop    r14
    0x27e41d2: pop    r15
    0x27e41d4: pop    rbp
    0x27e41d5: jmp    1fb5b40 <GameCore::Cache::Player::Manager::UpdateLists()@plt>
    */
    throw "TODO: reconstruct 0x27e4120";
}
// XP2 pending 0x27e3cd0
void c6::player_operations::Cache::InitializeLists() {
    /* XP2 assembly
    0x27e3cd0: jmp    1fb5b40 <GameCore::Cache::Player::Manager::UpdateLists()@plt>
    */
    throw "TODO: reconstruct 0x27e3cd0";
}
// XP2 pending 0x2715d10
bool c6::player_operations::Cache::IsValid(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2715d10: push   rax
    0x2715d11: cmp    esi,0x3f
    0x2715d14: ja     2715d2a
    0x2715d16: add    rdi,0x1460
    0x2715d1d: call   1e69250 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int) const@plt>
    0x2715d22: cmp    DWORD PTR [rax],0xffffffff
    0x2715d25: setne  al
    0x2715d28: jmp    2715d2c
    0x2715d2a: xor    eax,eax
    0x2715d2c: pop    rcx
    0x2715d2d: ret
    */
    throw "TODO: reconstruct 0x2715d10";
}
// XP2 pending 0x27e41e0
bool c6::player_operations::Cache::IsAlive(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27e41e0: push   rbp
    0x27e41e1: push   rbx
    0x27e41e2: push   rax
    0x27e41e3: mov    ebp,esi
    0x27e41e5: mov    rbx,rdi
    0x27e41e8: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e41ed: test   al,al
    0x27e41ef: je     27e4209
    0x27e41f1: mov    rdi,rbx
    0x27e41f4: mov    esi,ebp
    0x27e41f6: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e41fb: mov    rdi,rax
    0x27e41fe: add    rsp,0x8
    0x27e4202: pop    rbx
    0x27e4203: pop    rbp
    0x27e4204: jmp    1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x27e4209: xor    eax,eax
    0x27e420b: add    rsp,0x8
    0x27e420f: pop    rbx
    0x27e4210: pop    rbp
    0x27e4211: ret
    */
    throw "TODO: reconstruct 0x27e41e0";
}
// XP2 pending 0x27e4220
bool c6::player_operations::Cache::IsBarbarian(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27e4220: push   rbp
    0x27e4221: push   rbx
    0x27e4222: push   rax
    0x27e4223: mov    ebp,esi
    0x27e4225: mov    rbx,rdi
    0x27e4228: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e422d: test   al,al
    0x27e422f: je     27e4249
    0x27e4231: mov    rdi,rbx
    0x27e4234: mov    esi,ebp
    0x27e4236: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e423b: mov    rdi,rax
    0x27e423e: add    rsp,0x8
    0x27e4242: pop    rbx
    0x27e4243: pop    rbp
    0x27e4244: jmp    1ef3490 <GameCore::Cache::Player::Instance::IsBarbarian() const@plt>
    0x27e4249: xor    eax,eax
    0x27e424b: add    rsp,0x8
    0x27e424f: pop    rbx
    0x27e4250: pop    rbp
    0x27e4251: ret
    */
    throw "TODO: reconstruct 0x27e4220";
}
// XP2 pending 0x27e4260
bool c6::player_operations::Cache::IsMajor(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27e4260: push   rbp
    0x27e4261: push   rbx
    0x27e4262: push   rax
    0x27e4263: mov    ebp,esi
    0x27e4265: mov    rbx,rdi
    0x27e4268: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e426d: test   al,al
    0x27e426f: je     27e4289
    0x27e4271: mov    rdi,rbx
    0x27e4274: mov    esi,ebp
    0x27e4276: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e427b: mov    rdi,rax
    0x27e427e: add    rsp,0x8
    0x27e4282: pop    rbx
    0x27e4283: pop    rbp
    0x27e4284: jmp    1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    0x27e4289: xor    eax,eax
    0x27e428b: add    rsp,0x8
    0x27e428f: pop    rbx
    0x27e4290: pop    rbp
    0x27e4291: ret
    */
    throw "TODO: reconstruct 0x27e4260";
}
// XP2 pending 0x27e42a0
bool c6::player_operations::Cache::IsMinor(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27e42a0: push   rbp
    0x27e42a1: push   rbx
    0x27e42a2: push   rax
    0x27e42a3: mov    ebp,esi
    0x27e42a5: mov    rbx,rdi
    0x27e42a8: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e42ad: test   al,al
    0x27e42af: je     27e42c9
    0x27e42b1: mov    rdi,rbx
    0x27e42b4: mov    esi,ebp
    0x27e42b6: call   1e09790 <GameCore::Cache::Player::Manager::GetPlayer(GameCore::PlayerTypes) const@plt>
    0x27e42bb: mov    rdi,rax
    0x27e42be: add    rsp,0x8
    0x27e42c2: pop    rbx
    0x27e42c3: pop    rbp
    0x27e42c4: jmp    1f6a960 <GameCore::Cache::Player::Instance::IsMinor() const@plt>
    0x27e42c9: xor    eax,eax
    0x27e42cb: add    rsp,0x8
    0x27e42cf: pop    rbx
    0x27e42d0: pop    rbp
    0x27e42d1: ret
    */
    throw "TODO: reconstruct 0x27e42a0";
}
// XP2 pending 0x2722890
GameCore::PlayerTypes c6::player_operations::Cache::GetLocalPlayer() const {
    /* XP2 assembly
    0x2722890: mov    eax,DWORD PTR [rdi+0x16c0]
    0x2722896: ret
    */
    throw "TODO: reconstruct 0x2722890";
}
// XP2 pending 0x27228a0
GameCore::PlayerTypes c6::player_operations::Cache::GetLocalObserver() const {
    /* XP2 assembly
    0x27228a0: mov    eax,DWORD PTR [rdi+0x16c4]
    0x27228a6: ret
    */
    throw "TODO: reconstruct 0x27228a0";
}
// XP2 pending 0x27228b0
bool c6::player_operations::Cache::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x27228b0: push   rbp
    0x27228b1: push   rbx
    0x27228b2: push   rax
    0x27228b3: mov    ebp,esi
    0x27228b5: mov    rbx,rdi
    0x27228b8: call   1f26970 <GameCore::Cache::Player::Manager::GetLocalObserver() const@plt>
    0x27228bd: mov    ecx,eax
    0x27228bf: mov    al,0x1
    0x27228c1: cmp    ecx,ebp
    0x27228c3: je     27228d5
    0x27228c5: mov    rdi,rbx
    0x27228c8: call   1f26970 <GameCore::Cache::Player::Manager::GetLocalObserver() const@plt>
    0x27228cd: cmp    eax,0x3e8
    0x27228d2: sete   al
    0x27228d5: add    rsp,0x8
    0x27228d9: pop    rbx
    0x27228da: pop    rbp
    0x27228db: ret
    */
    throw "TODO: reconstruct 0x27228b0";
}
// XP2 pending 0x27228e0
GameCore::Cache::Player::Instance & c6::player_operations::Cache::EditPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27228e0: movsxd rax,esi
    0x27228e3: mov    rcx,QWORD PTR [rdi+0x20]
    0x27228e7: mov    rax,QWORD PTR [rcx+rax*8]
    0x27228eb: ret
    */
    throw "TODO: reconstruct 0x27228e0";
}
// XP2 pending 0x2715c90
const GameCore::Cache::Player::Instance * c6::player_operations::Cache::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2715c90: push   rbp
    0x2715c91: push   rbx
    0x2715c92: push   rax
    0x2715c93: mov    ebp,esi
    0x2715c95: mov    rbx,rdi
    0x2715c98: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2715c9d: test   al,al
    0x2715c9f: je     2715cae
    0x2715ca1: movsxd rax,ebp
    0x2715ca4: mov    rcx,QWORD PTR [rbx+0x20]
    0x2715ca8: mov    rax,QWORD PTR [rcx+rax*8]
    0x2715cac: jmp    2715cb0
    0x2715cae: xor    eax,eax
    0x2715cb0: add    rsp,0x8
    0x2715cb4: pop    rbx
    0x2715cb5: pop    rbp
    0x2715cb6: ret
    */
    throw "TODO: reconstruct 0x2715c90";
}
// XP2 pending 0x27e44f0
GameCore::Cache::Player::Instance * c6::player_operations::Cache::EditValidPlayer(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x27e44f0: push   rbp
    0x27e44f1: push   rbx
    0x27e44f2: push   rax
    0x27e44f3: mov    ebp,esi
    0x27e44f5: mov    rbx,rdi
    0x27e44f8: call   1fb8f80 <GameCore::Cache::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e44fd: test   al,al
    0x27e44ff: je     27e450e
    0x27e4501: movsxd rax,ebp
    0x27e4504: mov    rcx,QWORD PTR [rbx+0x20]
    0x27e4508: mov    rax,QWORD PTR [rcx+rax*8]
    0x27e450c: jmp    27e4510
    0x27e450e: xor    eax,eax
    0x27e4510: add    rsp,0x8
    0x27e4514: pop    rbx
    0x27e4515: pop    rbp
    0x27e4516: ret
    */
    throw "TODO: reconstruct 0x27e44f0";
}
// XP2 pending 0x278a430
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAlive() const {
    /* XP2 assembly
    0x278a430: lea    rax,[rdi+0x50]
    0x278a434: ret
    */
    throw "TODO: reconstruct 0x278a430";
}
// XP2 pending 0x2717a60
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveIDs() const {
    /* XP2 assembly
    0x2717a60: lea    rax,[rdi+0x278]
    0x2717a67: ret
    */
    throw "TODO: reconstruct 0x2717a60";
}
// XP2 pending 0x278a3d0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetWasEverAlive() const {
    /* XP2 assembly
    0x278a3d0: lea    rax,[rdi+0x3a8]
    0x278a3d7: ret
    */
    throw "TODO: reconstruct 0x278a3d0";
}
// XP2 pending 0x27a3090
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetWasEverAliveIDs() const {
    /* XP2 assembly
    0x27a3090: lea    rax,[rdi+0x5d0]
    0x27a3097: ret
    */
    throw "TODO: reconstruct 0x27a3090";
}
// XP2 pending 0x27a6480
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAliveMajors() const {
    /* XP2 assembly
    0x27a6480: lea    rax,[rdi+0x700]
    0x27a6487: ret
    */
    throw "TODO: reconstruct 0x27a6480";
}
// XP2 pending 0x27a6490
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveMajorIDs() const {
    /* XP2 assembly
    0x27a6490: lea    rax,[rdi+0x928]
    0x27a6497: ret
    */
    throw "TODO: reconstruct 0x27a6490";
}
// XP2 pending 0x27a64a0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetWasEverAliveMajors() const {
    /* XP2 assembly
    0x27a64a0: lea    rax,[rdi+0xa58]
    0x27a64a7: ret
    */
    throw "TODO: reconstruct 0x27a64a0";
}
// XP2 pending 0x27a64b0
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetWasEverAliveMajorIDs() const {
    /* XP2 assembly
    0x27a64b0: lea    rax,[rdi+0xc80]
    0x27a64b7: ret
    */
    throw "TODO: reconstruct 0x27a64b0";
}
// XP2 pending 0x27a64c0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAliveMinors() const {
    /* XP2 assembly
    0x27a64c0: lea    rax,[rdi+0xdb0]
    0x27a64c7: ret
    */
    throw "TODO: reconstruct 0x27a64c0";
}
// XP2 pending 0x27a64d0
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveMinorIDs() const {
    /* XP2 assembly
    0x27a64d0: lea    rax,[rdi+0xfd8]
    0x27a64d7: ret
    */
    throw "TODO: reconstruct 0x27a64d0";
}
// XP2 pending 0x27a64e0
const GameCore::Cache::Player::List & c6::player_operations::Cache::GetAliveBarbarians() const {
    /* XP2 assembly
    0x27a64e0: lea    rax,[rdi+0x1108]
    0x27a64e7: ret
    */
    throw "TODO: reconstruct 0x27a64e0";
}
// XP2 pending 0x27a64f0
const GameCore::Cache::Player::IDList & c6::player_operations::Cache::GetAliveBarbarianIDs() const {
    /* XP2 assembly
    0x27a64f0: lea    rax,[rdi+0x1330]
    0x27a64f7: ret
    */
    throw "TODO: reconstruct 0x27a64f0";
}
// XP2 pending 0x27a6570
int c6::player_operations::Cache::GetAliveMajorsCount() const {
    /* XP2 assembly
    0x27a6570: add    rdi,0x700
    0x27a6577: jmp    1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27a6570";
}
// XP2 pending 0x27a6590
int c6::player_operations::Cache::GetAliveMinorsCount() const {
    /* XP2 assembly
    0x27a6590: add    rdi,0xdb0
    0x27a6597: jmp    1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27a6590";
}
// XP2 pending 0x27a65a0
int c6::player_operations::Cache::GetAliveBarbariansCount() const {
    /* XP2 assembly
    0x27a65a0: add    rdi,0x1108
    0x27a65a7: jmp    1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27a65a0";
}
// XP2 pending 0x27a6580
int c6::player_operations::Cache::GetWasEverAliveMajorsCount() const {
    /* XP2 assembly
    0x27a6580: add    rdi,0xa58
    0x27a6587: jmp    1e5f200 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27a6580";
}
// XP2 pending 0x27a6560
int c6::player_operations::Cache::GetWasEverAliveCount() const {
    /* XP2 assembly
    0x27a6560: add    rdi,0x5d0
    0x27a6567: jmp    1e2e8d0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x27a6560";
}
// XP2 pending 0x27f5e50
const int * c6::player_operations::Cache::GetPlayerToIndex() const {
    /* XP2 assembly
    0x27f5e50: add    rdi,0x1460
    0x27f5e57: jmp    1ed6670 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::data() const@plt>
    */
    throw "TODO: reconstruct 0x27f5e50";
}
// XP2 pending 0x279b5c0
const GameCore::PlayerTypes * c6::player_operations::Cache::GetPlayerToID() const {
    /* XP2 assembly
    0x279b5c0: add    rdi,0x1590
    0x279b5c7: jmp    1e2a010 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::data() const@plt>
    */
    throw "TODO: reconstruct 0x279b5c0";
}
// XP2 pending 0x27e42e0
GameCore::Cache::Player::Manager & c6::player_operations::Cache::GetInstance() {
    /* XP2 assembly
    0x27e42e0: mov    rax,QWORD PTR [rip+0x141f179]        # 3c03460 <GameCore::Cache::Player::ms_pkInstance>
    0x27e42e7: ret
    */
    throw "TODO: reconstruct 0x27e42e0";
}
// XP2 pending 0x27e3910
void c6::player_operations::Cache::ClearLists() {
    /* XP2 assembly
    0x27e3910: push   rbx
    0x27e3911: mov    rbx,rdi
    0x27e3914: lea    rdi,[rbx+0x50]
    0x27e3918: call   1f0da00 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e391d: lea    rdi,[rbx+0x278]
    0x27e3924: call   1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3929: lea    rdi,[rbx+0x3a8]
    0x27e3930: call   1f0da00 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3935: lea    rdi,[rbx+0x5d0]
    0x27e393c: call   1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3941: lea    rdi,[rbx+0x700]
    0x27e3948: call   1f0da00 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e394d: lea    rdi,[rbx+0x928]
    0x27e3954: call   1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3959: lea    rdi,[rbx+0xa58]
    0x27e3960: call   1f0da00 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3965: lea    rdi,[rbx+0xc80]
    0x27e396c: call   1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3971: lea    rdi,[rbx+0xdb0]
    0x27e3978: call   1f0da00 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e397d: lea    rdi,[rbx+0xfd8]
    0x27e3984: call   1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3989: lea    rdi,[rbx+0x1108]
    0x27e3990: call   1f0da00 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::clear()@plt>
    0x27e3995: add    rbx,0x1330
    0x27e399c: mov    rdi,rbx
    0x27e399f: pop    rbx
    0x27e39a0: jmp    1eedaa0 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x27e3910";
}
// XP2 pending 0x27e3f00
void c6::player_operations::Cache::UpdateLists() {
    /* XP2 assembly
    0x27e3f00: push   rbp
    0x27e3f01: push   r15
    0x27e3f03: push   r14
    0x27e3f05: push   r13
    0x27e3f07: push   r12
    0x27e3f09: push   rbx
    0x27e3f0a: sub    rsp,0x68
    0x27e3f0e: mov    rbx,rdi
    0x27e3f11: call   1e57330 <GameCore::Cache::Player::Manager::ClearLists()@plt>
    0x27e3f16: lea    r14,[rbx+0x1460]
    0x27e3f1d: mov    rdi,r14
    0x27e3f20: call   1ea7af0 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::size() const@plt>
    0x27e3f25: cmp    eax,0x40
    0x27e3f28: jb     27e40ee
    0x27e3f2e: lea    rax,[rbx+0x50]
    0x27e3f32: mov    QWORD PTR [rsp+0x58],rax
    0x27e3f37: lea    rax,[rbx+0x278]
    0x27e3f3e: mov    QWORD PTR [rsp+0x50],rax
    0x27e3f43: lea    rax,[rbx+0x3a8]
    0x27e3f4a: mov    QWORD PTR [rsp+0x60],rax
    0x27e3f4f: lea    rbp,[rbx+0x5d0]
    0x27e3f56: lea    rax,[rbx+0x700]
    0x27e3f5d: mov    QWORD PTR [rsp+0x38],rax
    0x27e3f62: lea    rax,[rbx+0x928]
    0x27e3f69: mov    QWORD PTR [rsp+0x30],rax
    0x27e3f6e: lea    rax,[rbx+0xa58]
    0x27e3f75: mov    QWORD PTR [rsp+0x48],rax
    0x27e3f7a: lea    rax,[rbx+0xc80]
    0x27e3f81: mov    QWORD PTR [rsp+0x40],rax
    0x27e3f86: lea    rax,[rbx+0x1108]
    0x27e3f8d: mov    QWORD PTR [rsp+0x28],rax
    0x27e3f92: lea    rax,[rbx+0x1330]
    0x27e3f99: mov    QWORD PTR [rsp+0x20],rax
    0x27e3f9e: lea    rax,[rbx+0xdb0]
    0x27e3fa5: mov    QWORD PTR [rsp+0x18],rax
    0x27e3faa: lea    rax,[rbx+0xfd8]
    0x27e3fb1: mov    QWORD PTR [rsp+0x10],rax
    0x27e3fb6: xor    r15d,r15d
    0x27e3fb9: mov    r12,rsp
    0x27e3fbc: lea    r13,[rsp+0xc]
    0x27e3fc1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27e3fd0: mov    rdi,r14
    0x27e3fd3: mov    esi,r15d
    0x27e3fd6: call   1eeb090 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int)@plt>
    0x27e3fdb: movsxd rax,DWORD PTR [rax]
    0x27e3fde: test   rax,rax
    0x27e3fe1: js     27e40e0
    0x27e3fe7: mov    rcx,QWORD PTR [rbx+0x38]
    0x27e3feb: mov    rdi,QWORD PTR [rcx+rax*8]
    0x27e3fef: mov    QWORD PTR [rsp],rdi
    0x27e3ff3: test   rdi,rdi
    0x27e3ff6: je     27e40e0
    0x27e3ffc: call   1f375e0 <GameCore::Cache::Player::Instance::IsInitialized() const@plt>
    0x27e4001: test   al,al
    0x27e4003: je     27e40e0
    0x27e4009: mov    rdi,QWORD PTR [rsp]
    0x27e400d: call   1e4f0b0 <GameCore::Cache::Player::Instance::GetID() const@plt>
    0x27e4012: mov    DWORD PTR [rsp+0xc],eax
    0x27e4016: mov    rdi,QWORD PTR [rsp]
    0x27e401a: call   1f16a70 <GameCore::Cache::Player::Instance::IsAlive() const@plt>
    0x27e401f: test   al,al
    0x27e4021: je     27e4099
    0x27e4023: mov    rdi,QWORD PTR [rsp+0x58]
    0x27e4028: mov    rsi,r12
    0x27e402b: call   1ef99d0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Cache::Player::Instance* const&)@plt>
    0x27e4030: mov    rdi,QWORD PTR [rsp+0x50]
    0x27e4035: mov    rsi,r13
    0x27e4038: call   1e75760 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x27e403d: mov    rdi,QWORD PTR [rsp]
    0x27e4041: call   1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    0x27e4046: test   al,al
    0x27e4048: je     27e405e
    0x27e404a: mov    rdi,QWORD PTR [rsp+0x38]
    0x27e404f: mov    rsi,r12
    0x27e4052: call   1ef99d0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Cache::Player::Instance* const&)@plt>
    0x27e4057: mov    rdi,QWORD PTR [rsp+0x30]
    0x27e405c: jmp    27e4091
    0x27e405e: mov    rdi,QWORD PTR [rsp]
    0x27e4062: call   1ef3490 <GameCore::Cache::Player::Instance::IsBarbarian() const@plt>
    0x27e4067: test   al,al
    0x27e4069: je     27e407f
    0x27e406b: mov    rdi,QWORD PTR [rsp+0x28]
    0x27e4070: mov    rsi,r12
    0x27e4073: call   1ef99d0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Cache::Player::Instance* const&)@plt>
    0x27e4078: mov    rdi,QWORD PTR [rsp+0x20]
    0x27e407d: jmp    27e4091
    0x27e407f: mov    rdi,QWORD PTR [rsp+0x18]
    0x27e4084: mov    rsi,r12
    0x27e4087: call   1ef99d0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Cache::Player::Instance* const&)@plt>
    0x27e408c: mov    rdi,QWORD PTR [rsp+0x10]
    0x27e4091: mov    rsi,r13
    0x27e4094: call   1e75760 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x27e4099: mov    rdi,QWORD PTR [rsp+0x60]
    0x27e409e: mov    rsi,r12
    0x27e40a1: call   1ef99d0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Cache::Player::Instance* const&)@plt>
    0x27e40a6: mov    rdi,rbp
    0x27e40a9: mov    rsi,r13
    0x27e40ac: call   1e75760 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x27e40b1: mov    rdi,QWORD PTR [rsp]
    0x27e40b5: call   1eea110 <GameCore::Cache::Player::Instance::IsMajor() const@plt>
    0x27e40ba: test   al,al
    0x27e40bc: je     27e40e0
    0x27e40be: mov    rdi,QWORD PTR [rsp+0x48]
    0x27e40c3: mov    rsi,r12
    0x27e40c6: call   1ef99d0 <eastl::vector<GameCore::Cache::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::push_back(GameCore::Cache::Player::Instance* const&)@plt>
    0x27e40cb: mov    rdi,QWORD PTR [rsp+0x40]
    0x27e40d0: mov    rsi,r13
    0x27e40d3: call   1e75760 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x27e40d8: nop    DWORD PTR [rax+rax*1+0x0]
    0x27e40e0: add    r15d,0x1
    0x27e40e4: cmp    r15d,0x40
    0x27e40e8: jne    27e3fd0
    0x27e40ee: add    rsp,0x68
    0x27e40f2: pop    rbx
    0x27e40f3: pop    r12
    0x27e40f5: pop    r13
    0x27e40f7: pop    r14
    0x27e40f9: pop    r15
    0x27e40fb: pop    rbp
    0x27e40fc: ret
    */
    throw "TODO: reconstruct 0x27e3f00";
}
// XP2 pending 0x27e3b10
GameCore::Cache::Player::Instance * c6::player_operations::Cache::AllocateInstance(GameCore::PlayerTypes eID) {
    /* XP2 assembly
    0x27e3b10: push   rbp
    0x27e3b11: push   r15
    0x27e3b13: push   r14
    0x27e3b15: push   r13
    0x27e3b17: push   r12
    0x27e3b19: push   rbx
    0x27e3b1a: sub    rsp,0x18
    0x27e3b1e: mov    r14d,esi
    0x27e3b21: mov    rbp,rdi
    0x27e3b24: movsxd r12,r14d
    0x27e3b27: mov    rax,QWORD PTR [rbp+0x20]
    0x27e3b2b: mov    r13,QWORD PTR [rax+r12*8]
    0x27e3b2f: test   r13,r13
    0x27e3b32: jne    27e3c56
    0x27e3b38: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27e3b3d: mov    r15d,eax
    0x27e3b40: lea    rdx,[rip+0x731861]        # 2f153a8 <typeinfo name for GameCore::Cache::PlayerInfluence::EventStream::Manager+0x88>
    0x27e3b47: xor    ebx,ebx
    0x27e3b49: mov    edi,0xb8
    0x27e3b4e: mov    ecx,0x55
    0x27e3b53: mov    r8d,0x33
    0x27e3b59: xor    r9d,r9d
    0x27e3b5c: mov    esi,r15d
    0x27e3b5f: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27e3b64: mov    r13,rax
    0x27e3b67: mov    rdi,r13
    0x27e3b6a: mov    esi,r14d
    0x27e3b6d: call   1e96770 <GameCore::Cache::Player::Instance::Instance(GameCore::PlayerTypes)@plt>
    0x27e3b72: mov    QWORD PTR [rsp+0x10],r12
    0x27e3b77: lea    rdi,[rbp+0x38]
    0x27e3b7b: mov    rax,QWORD PTR [rbp+0x40]
    0x27e3b7f: sub    rax,QWORD PTR [rbp+0x38]
    0x27e3b83: shr    rax,0x3
    0x27e3b87: test   eax,eax
    0x27e3b89: jle    27e3bb5
    0x27e3b8b: mov    rax,QWORD PTR [rdi]
    0x27e3b8e: xor    ebx,ebx
    0x27e3b90: cmp    QWORD PTR [rax+rbx*8],0x0
    0x27e3b95: je     27e3bb1
    0x27e3b97: mov    rcx,QWORD PTR [rbp+0x40]
    0x27e3b9b: sub    rcx,QWORD PTR [rbp+0x38]
    0x27e3b9f: add    rbx,0x1
    0x27e3ba3: shr    rcx,0x3
    0x27e3ba7: movsxd rcx,ecx
    0x27e3baa: cmp    rbx,rcx
    0x27e3bad: jl     27e3b90
    0x27e3baf: jmp    27e3bb5
    0x27e3bb1: mov    QWORD PTR [rax+rbx*8],r13
    0x27e3bb5: mov    r12,QWORD PTR [rbp+0x40]
    0x27e3bb9: sub    r12,QWORD PTR [rbp+0x38]
    0x27e3bbd: shr    r12,0x3
    0x27e3bc1: cmp    ebx,r12d
    0x27e3bc4: jl     27e3c18
    0x27e3bc6: mov    QWORD PTR [rsp+0x8],r13
    0x27e3bcb: mov    rax,QWORD PTR [rbp+0x40]
    0x27e3bcf: cmp    rax,QWORD PTR [rbp+0x48]
    0x27e3bd3: jae    27e3be8
    0x27e3bd5: mov    QWORD PTR [rsp+0x8],0x0
    0x27e3bde: mov    QWORD PTR [rax],r13
    0x27e3be1: add    QWORD PTR [rbp+0x40],0x8
    0x27e3be6: jmp    27e3bf2
    0x27e3be8: lea    rsi,[rsp+0x8]
    0x27e3bed: call   1e1c5e0 <void std::__1::vector<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> >, std::__1::allocator<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> > > >::__push_back_slow_path<std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> > >(std::__1::unique_ptr<GameCore::Cache::Player::Instance, std::__1::default_delete<GameCore::Cache::Player::Instance> >&&)@plt>
    0x27e3bf2: mov    r15,QWORD PTR [rsp+0x8]
    0x27e3bf7: mov    QWORD PTR [rsp+0x8],0x0
    0x27e3c00: test   r15,r15
    0x27e3c03: je     27e3c15
    0x27e3c05: mov    rdi,r15
    0x27e3c08: call   1efd5d0 <GameCore::Cache::Player::Instance::~Instance()@plt>
    0x27e3c0d: mov    rdi,r15
    0x27e3c10: call   1e79f60 <operator delete(void*)@plt>
    0x27e3c15: mov    ebx,r12d
    0x27e3c18: movsxd rbx,ebx
    0x27e3c1b: mov    rax,QWORD PTR [rbp+0x8]
    0x27e3c1f: mov    QWORD PTR [rax+rbx*8],r13
    0x27e3c23: mov    rax,QWORD PTR [rbp+0x20]
    0x27e3c27: mov    rcx,QWORD PTR [rsp+0x10]
    0x27e3c2c: mov    QWORD PTR [rax+rcx*8],r13
    0x27e3c30: lea    rdi,[rbp+0x1460]
    0x27e3c37: mov    esi,r14d
    0x27e3c3a: call   1eeb090 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int)@plt>
    0x27e3c3f: mov    DWORD PTR [rax],ebx
    0x27e3c41: add    rbp,0x1590
    0x27e3c48: mov    rdi,rbp
    0x27e3c4b: mov    esi,r14d
    0x27e3c4e: call   1f7e120 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int)@plt>
    0x27e3c53: mov    DWORD PTR [rax],r14d
    0x27e3c56: mov    rax,r13
    0x27e3c59: add    rsp,0x18
    0x27e3c5d: pop    rbx
    0x27e3c5e: pop    r12
    0x27e3c60: pop    r13
    0x27e3c62: pop    r14
    0x27e3c64: pop    r15
    0x27e3c66: pop    rbp
    0x27e3c67: ret
    0x27e3c68: mov    rbp,rax
    0x27e3c6b: mov    rbx,QWORD PTR [rsp+0x8]
    0x27e3c70: mov    QWORD PTR [rsp+0x8],0x0
    0x27e3c79: test   rbx,rbx
    0x27e3c7c: je     27e3cb9
    0x27e3c7e: mov    rdi,rbx
    0x27e3c81: call   1efd5d0 <GameCore::Cache::Player::Instance::~Instance()@plt>
    0x27e3c86: mov    rdi,rbx
    0x27e3c89: call   1e79f60 <operator delete(void*)@plt>
    0x27e3c8e: mov    rdi,rbp
    0x27e3c91: call   1f76d40 <_Unwind_Resume@plt>
    0x27e3c96: mov    rbp,rax
    0x27e3c99: lea    rdx,[rip+0x731708]        # 2f153a8 <typeinfo name for GameCore::Cache::PlayerInfluence::EventStream::Manager+0x88>
    0x27e3ca0: mov    ecx,0x55
    0x27e3ca5: mov    r8d,0x33
    0x27e3cab: xor    r9d,r9d
    0x27e3cae: mov    rdi,r13
    0x27e3cb1: mov    esi,r15d
    0x27e3cb4: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x27e3cb9: mov    rdi,rbp
    0x27e3cbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e3b10";
}
// XP2 pending 0x27e3d80
void c6::player_operations::Cache::DeallocateInstance(GameCore::PlayerTypes eID, GameCore::Cache::Player::Instance * pkInstance) {
    /* XP2 assembly
    0x27e3d80: push   rbp
    0x27e3d81: push   r15
    0x27e3d83: push   r14
    0x27e3d85: push   rbx
    0x27e3d86: push   rax
    0x27e3d87: mov    r15,rdx
    0x27e3d8a: mov    ebp,esi
    0x27e3d8c: mov    rbx,rdi
    0x27e3d8f: cmp    ebp,0xffffffff
    0x27e3d92: je     27e3e21
    0x27e3d98: test   r15,r15
    0x27e3d9b: je     27e3e21
    0x27e3da1: lea    r14,[rbx+0x1460]
    0x27e3da8: mov    rdi,r14
    0x27e3dab: mov    esi,ebp
    0x27e3dad: call   1eeb090 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int)@plt>
    0x27e3db2: movsxd rax,DWORD PTR [rax]
    0x27e3db5: test   rax,rax
    0x27e3db8: js     27e3ddb
    0x27e3dba: mov    rcx,QWORD PTR [rbx+0x8]
    0x27e3dbe: mov    QWORD PTR [rcx+rax*8],0x0
    0x27e3dc6: mov    rcx,QWORD PTR [rbx+0x38]
    0x27e3dca: mov    r15,QWORD PTR [rcx+rax*8]
    0x27e3dce: mov    QWORD PTR [rcx+rax*8],0x0
    0x27e3dd6: test   r15,r15
    0x27e3dd9: je     27e3deb
    0x27e3ddb: mov    rdi,r15
    0x27e3dde: call   1efd5d0 <GameCore::Cache::Player::Instance::~Instance()@plt>
    0x27e3de3: mov    rdi,r15
    0x27e3de6: call   1e79f60 <operator delete(void*)@plt>
    0x27e3deb: movsxd rax,ebp
    0x27e3dee: mov    rcx,QWORD PTR [rbx+0x20]
    0x27e3df2: mov    QWORD PTR [rcx+rax*8],0x0
    0x27e3dfa: mov    rdi,r14
    0x27e3dfd: mov    esi,ebp
    0x27e3dff: call   1eeb090 <eastl::vector<int, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int)@plt>
    0x27e3e04: mov    DWORD PTR [rax],0xffffffff
    0x27e3e0a: add    rbx,0x1590
    0x27e3e11: mov    rdi,rbx
    0x27e3e14: mov    esi,ebp
    0x27e3e16: call   1f7e120 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::operator[](unsigned int)@plt>
    0x27e3e1b: mov    DWORD PTR [rax],0xffffffff
    0x27e3e21: add    rsp,0x8
    0x27e3e25: pop    rbx
    0x27e3e26: pop    r14
    0x27e3e28: pop    r15
    0x27e3e2a: pop    rbp
    0x27e3e2b: ret
    */
    throw "TODO: reconstruct 0x27e3d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::PlayerOperation
// XP2 pending 0x203b5f0
c6::player_operations::Message::~Message() {
    /* XP2 assembly
    0x203b5f0: push   rbx
    0x203b5f1: mov    rbx,rdi
    0x203b5f4: mov    rax,QWORD PTR [rip+0x1ae44d5]        # 3b1fad0 <vtable for GameCore::Messages::PlayerOperation+0x2b6f0>
    0x203b5fb: add    rax,0x10
    0x203b5ff: mov    QWORD PTR [rbx],rax
    0x203b602: lea    rdi,[rbx+0x20]
    0x203b606: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x203b60b: mov    rdi,rbx
    0x203b60e: pop    rbx
    0x203b60f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    throw "TODO: reconstruct 0x203b5f0";
}
// XP2 pending 0x2d26f10
c6::player_operations::Message::~Message() {
    /* XP2 assembly
    0x2d26f10: push   rbx
    0x2d26f11: mov    rbx,rdi
    0x2d26f14: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2d26f19: mov    rdi,rbx
    0x2d26f1c: pop    rbx
    0x2d26f1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d26f10";
}
// XP2 pending 0x2d26de0
void c6::player_operations::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d26de0: push   rbp
    0x2d26de1: push   r15
    0x2d26de3: push   r14
    0x2d26de5: push   rbx
    0x2d26de6: sub    rsp,0x28
    0x2d26dea: mov    r14,rdx
    0x2d26ded: mov    r15,rsi
    0x2d26df0: mov    ebp,DWORD PTR [rdi+0x18]
    0x2d26df3: lea    rsi,[rdi+0x20]
    0x2d26df7: lea    rbx,[rsp+0x8]
    0x2d26dfc: mov    rdi,rbx
    0x2d26dff: call   1f36640 <GameCore::Player::Operations::Manager::toString(GameCore::Player::Operations::Request const&)@plt>
    0x2d26e04: mov    rdi,rbx
    0x2d26e07: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2d26e0c: mov    rbx,rax
    0x2d26e0f: lea    rdx,[rip+0x25e2d7]        # 2f850ed <typeinfo name for GameCore::Messages::PlayerConnectionChange+0x3d>
    0x2d26e16: xor    eax,eax
    0x2d26e18: mov    rdi,r15
    0x2d26e1b: mov    rsi,r14
    0x2d26e1e: mov    ecx,ebp
    0x2d26e20: mov    r8,rbx
    0x2d26e23: call   1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    0x2d26e28: lea    rdi,[rsp+0x8]
    0x2d26e2d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d26e32: add    rsp,0x28
    0x2d26e36: pop    rbx
    0x2d26e37: pop    r14
    0x2d26e39: pop    r15
    0x2d26e3b: pop    rbp
    0x2d26e3c: ret
    0x2d26e3d: mov    rbx,rax
    0x2d26e40: lea    rdi,[rsp+0x8]
    0x2d26e45: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2d26e4a: mov    rdi,rbx
    0x2d26e4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d26de0";
}
#endif // XP2 scaffold

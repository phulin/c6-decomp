#include "c6/city_command_requests.hpp"
#include "c6/starting_grants.hpp"

#include "c6/city_transfer.hpp"
#include "c6/message_stream.hpp"
#include "c6/unit_operations.hpp"

#include <algorithm>

namespace c6::city_command_requests {
namespace stream = message_stream;
namespace {

Id Find(std::span<const Hash> rows, Hash value) {
    if (value < rows.size()) return Id(value);
    // A later insertion into the sorted hash table precedes equal hashes.
    const auto it = std::find(rows.rbegin(), rows.rend(), value);
    return it == rows.rend() ? -1 : Id(it.base() - rows.begin() - 1);
}

bool Location(const Arguments& args, PlotCoord& plot) {
    return unit_operations::SingleLocation::Read(args, key::x, key::y, plot);
}

void WriteHeader(std::ostream& output, Hash modifiers) {
    stream::Write(output, Id{1});
    stream::Write(output, modifiers);
}

void ReadHeader(std::istream& input, Hash& modifiers) {
    Id version;
    stream::Read(input, version);
    stream::Read(input, modifiers);
}

} // namespace

// Linux XP2 RVA 0x1fe4ad0
const Hash* Definitions::BuildingAt(Hash index) const {
    return index < buildings.size() ? &buildings[index] : nullptr;
}

// Linux XP2 RVA 0x2907100
Id Definitions::FindBuildingByName(const char* name) const {
    return FindBuilding(initialization::MakeHash(name));
}

// Linux XP2 RVA 0x1fe8280
Hash Definitions::BuildingSize() const {
    return static_cast<Hash>(buildings.size());
}

// Linux XP2 RVA 0x1fe2260
Hash Definitions::GetBuildingCount() const {
    return BuildingSize();
}

// Linux XP2 RVA 0x1fe2b00
const Hash* Definitions::DistrictAt(Hash index) const {
    return index < districts.size() ? &districts[index] : nullptr;
}

// Linux XP2 RVA 0x29070e0
Id Definitions::FindDistrictByName(const char* name) const {
    return FindDistrict(initialization::MakeHash(name));
}

// Linux XP2 RVA 0x1fe8270
Hash Definitions::DistrictSize() const {
    return static_cast<Hash>(districts.size());
}

// Linux XP2 RVA 0x1fe2250
Hash Definitions::GetDistrictCount() const {
    return DistrictSize();
}

// Linux XP2 RVA 0x2907730
Id Definitions::FindBuildingIndex(const char* name) const {
    return FindBuildingIndex(initialization::MakeHash(name));
}

// Linux XP2 RVA 0x29ebbb0
Id Definitions::FindDistrictIndex(const char* name) const {
    return FindDistrictIndex(initialization::MakeHash(name));
}

// Linux XP2 RVA 0x29ef780
Id Definitions::FindDistrictIndex(Hash value) const {
    return FindDistrict(value);
}

// Linux XP2 RVA 0x28e1390
Id Definitions::FindBuildingIndex(Hash value) const {
    return FindBuilding(value);
}

// Linux XP2 RVA 0x1ffb960
Id Definitions::FindBuilding(Hash value) const {
    return Find(buildings, value);
}

// Linux XP2 RVA 0x1ffbc00
Id Definitions::FindDistrict(Hash value) const {
    return Find(districts, value);
}

// Linux XP2 RVA 0x281e720
RangeAttack::RangeAttack() : location{-9999, -9999} {}

// Linux XP2 RVA 0x281e470
std::shared_ptr<Parameters> RangeAttack::MakeParameters() {
    return std::make_shared<RangeAttack>();
}

// Linux XP2 RVA 0x281deb0
bool RangeAttack::Read(const Inputs& in) {
    Location(in.args, location);
    return true;
}

// Linux XP2 RVA 0x281de30
bool RangeAttack::Write(std::ostream& output) const {
    WriteHeader(output, modifiers);
    stream::Write(output, location);
    return true;
}

// Linux XP2 RVA 0x281de70
bool RangeAttack::Read(std::istream& input) {
    ReadHeader(input, modifiers);
    stream::Read(input, location);
    return true;
}

// Linux XP2 RVA 0x2819920
SetFocus::SetFocus() : focus{0, -1, false} {}

// Linux XP2 RVA 0x2819840
std::shared_ptr<Parameters> SetFocus::MakeParameters() {
    return std::make_shared<SetFocus>();
}

// Linux XP2 RVA 0x28195d0
bool SetFocus::Read(const Inputs& in) {
    const auto& a = in.args;
    const auto mode = a.find(key::flags);
    focus.mode = mode == a.end() ? 0 : mode->second;
    if (auto it = a.find(key::yield); it != a.end()) focus.yield = Id(it->second);
    if (auto it = a.find(key::enabled); it != a.end()) focus.enabled = std::uint8_t(it->second) != 0;
    return true;
}

// Linux XP2 RVA 0x2819510
bool SetFocus::Write(std::ostream& output) const {
    WriteHeader(output, modifiers);
    stream::Write(output, focus.mode);
    stream::Write(output, focus.yield);
    stream::Write(output, focus.enabled);
    return true;
}

// Linux XP2 RVA 0x2819570
bool SetFocus::Read(std::istream& input) {
    ReadHeader(input, modifiers);
    stream::Read(input, focus.mode);
    stream::Read(input, focus.yield);
    stream::Read(input, focus.enabled);
    return true;
}

// Linux XP2 RVA 0x281ac10
ManageCitizen::ManageCitizen() : location{{-9999, -9999}, 0} {}

// Linux XP2 RVA 0x281aab0
std::shared_ptr<Parameters> ManageCitizen::MakeParameters() {
    return std::make_shared<ManageCitizen>();
}

// Linux XP2 RVA 0x281a8c0
bool ManageCitizen::Read(const Inputs& in) {
    location.kind = in.args.contains(key::citizen) ? 5 : in.args.contains(key::plot) ? 4 : 0;
    return Location(in.args, location.plot);
}

// Linux XP2 RVA 0x281a820
bool ManageCitizen::Write(std::ostream& output) const {
    WriteHeader(output, modifiers);
    stream::Write(output, location.kind);
    stream::Write(output, location.plot);
    return true;
}

// Linux XP2 RVA 0x281a870
bool ManageCitizen::Read(std::istream& input) {
    ReadHeader(input, modifiers);
    stream::Read(input, location.kind);
    stream::Read(input, location.plot);
    return true;
}

// Linux XP2 RVA 0x281f010
SwapTileOwner::SwapTileOwner() : location{{-9999, -9999}, 0} {}

// Linux XP2 RVA 0x281eee0
std::shared_ptr<Parameters> SwapTileOwner::MakeParameters() {
    return std::make_shared<SwapTileOwner>();
}

// Linux XP2 RVA 0x281ebd0
bool SwapTileOwner::Read(const Inputs& in) {
    if (in.args.contains(key::swap)) location.kind = 6;
    return Location(in.args, location.plot);
}

// Linux XP2 RVA 0x281eb30
bool SwapTileOwner::Write(std::ostream& output) const {
    WriteHeader(output, modifiers);
    stream::Write(output, location.kind);
    stream::Write(output, location.plot);
    return true;
}

// Linux XP2 RVA 0x281eb80
bool SwapTileOwner::Read(std::istream& input) {
    ReadHeader(input, modifiers);
    stream::Read(input, location.kind);
    stream::Read(input, location.plot);
    return true;
}

// Linux XP2 RVA 0x281a4a0
Destroy::Destroy() : directive(0) {}

// Linux XP2 RVA 0x281a160
std::shared_ptr<Parameters> Destroy::MakeParameters() {
    return std::make_shared<Destroy>();
}

// The caller supplies the number or precomputed hash for a directive.
// Linux XP2 RVA 0x2819c00
bool Destroy::Read(const Inputs& in) {
    directive = 0;
    if (auto it = in.args.find(key::flags); it != in.args.end()) directive = Id(it->second);
    else if (auto it = in.args.find(key::directive); it != in.args.end()) directive = Id(it->second);
    return true;
}

// Linux XP2 RVA 0x2819b80
bool Destroy::Write(std::ostream& output) const {
    WriteHeader(output, modifiers);
    stream::Write(output, directive);
    return true;
}

// Linux XP2 RVA 0x2819bc0
bool Destroy::Read(std::istream& input) {
    ReadHeader(input, modifiers);
    stream::Read(input, directive);
    return true;
}

// Linux XP2 RVA 0x281dbc0
Purchase::Purchase() : location{-9999, -9999}, kind(0), index(-1), formation(-1), yield(PurchaseYield::none) {}

// Linux XP2 RVA 0x2821220
std::shared_ptr<Parameters> Purchase::MakeParameters() {
    return std::make_shared<Purchase>();
}

// Linux XP2 RVA 0x2820860
bool Purchase::Read(const Inputs& in) {
    const auto& a = in.args;
    const auto& defs = in.definitions;
    if (auto it = a.find(key::building); it != a.end()) {
        kind = 1;
        const auto found = defs.FindBuildingIndex(it->second);
        if (found == -1) return false;
        index = found;
    } else if (auto it = a.find(key::unit); it != a.end()) {
        kind = 0;
        const auto* unit = defs.grants.FindUnitDefinition(it->second);
        if (!unit) return false;
        index = Id(unit - defs.grants.types.data());
    } else if (a.contains(key::plot)) {
        kind = 4;
    } else if (auto it = a.find(key::district); it != a.end()) {
        kind = 2;
        const auto found = defs.FindDistrict(it->second);
        if (found == -1) return false;
        index = found;
    }
    if (auto it = a.find(key::yield); it != a.end()) yield = PurchaseYield(it->second);
    if (auto it = a.find(key::formation); it != a.end()) formation = Id(it->second);
    return Location(a, location);
}

// Linux XP2 RVA 0x2820720
bool Purchase::Write(std::ostream& output) const {
    WriteHeader(output, modifiers);
    stream::Write(output, kind);
    if (kind == 0 || kind == 1 || kind == 2) stream::Write(output, index);
    if (kind == 0) stream::Write(output, formation);
    stream::Write(output, yield);
    stream::Write(output, location);
    return true;
}

// Linux XP2 RVA 0x28207c0
bool Purchase::Read(std::istream& input) {
    ReadHeader(input, modifiers);
    stream::Read(input, kind);
    if (kind == 0 || kind == 1 || kind == 2) stream::Read(input, index);
    if (kind == 0) stream::Read(input, formation);
    stream::Read(input, yield);
    stream::Read(input, location);
    return true;
}

CityCommand::Payload Purchase::Decode(const Map* map) const {
    PurchaseRequest out;
    out.yield = yield;
    if (kind == 4) out.SetPlot(location);
    else if (kind >= 0 && kind <= 2) {
        const auto* plot = map ? map->GetPlot(location) : nullptr;
        out.parameters = BuildQueueNode{{ProductionKind(kind), index}, formation, plot ? plot->index : -1};
    }
    return out;
}

// Linux XP2 RVA 0x1fe6f80
Command::Command() : type(-1), flags(0) {}

// Linux XP2 RVA 0x1fe4be0
Request::Request() : from_user(false) {}

CityCommand Command::Decode(const Map* map) const {
    if (!parameters) return {type, {}, flags};
    return {type, parameters->Decode(map), flags, parameters->modifiers};
}

// Linux XP2 RVA 0x2d20f80
void Request::Write(std::ostream& output) const {
    stream::Write(output, type);
    stream::Write(output, flags);
    if (parameters) parameters->Write(output);
}

// Linux XP2 RVA 0x2d20fc0
void Request::Read(std::istream& input, const CityCommandRegistry& handlers) {
    stream::Read(input, type);
    stream::Read(input, flags);
    handlers.MakeParameters(type, *this);
    if (parameters) parameters->Read(input);
}

} // namespace c6::city_command_requests

namespace c6 {
namespace requests = city_command_requests;

// Linux XP2 RVA 0x2819450
std::shared_ptr<requests::Parameters> CityCommandRegistry::Handler::MakeParameters() {
    return {};
}

// Linux XP2 RVA 0x2819380
bool CityCommandRegistry::Handler::MakeRequest(const requests::Inputs& in, requests::Request& out) const {
    out.type = GetType();
    out.parameters = make_parameters();
    if (auto it = in.args.find(requests::key::flags); it != in.args.end()) out.flags = Id(it->second);
    if (out.parameters) {
        if (auto it = in.args.find(requests::key::modifiers); it != in.args.end())
            out.parameters->SetModifiers(it->second);
        // Native construction succeeds even if a type lookup stops the reader.
        out.parameters->Read(in);
    }
    return true;
}

// Linux XP2 RVA 0x281b310
bool CityCommandRegistry::MakeRequest(Hash hash, const requests::Inputs& in, requests::Request& out) const {
    out.type = GetHandlerIDFromHash(hash);
    if (out.type == -1) return false;
    const auto* handler = GetHandler(out.type);
    // Slots with neither handler are placeholders for unsupported commands.
    return handler && (handler->can_start || handler->start) && handler->MakeRequest(in, out);
}

// Linux XP2 RVA 0x281b360
bool CityCommandRegistry::MakeParameters(Id type, requests::Request& out) const {
    if (type == -1) return false;
    // Lookup uses the existing request type before overwriting it.
    const auto* handler = GetHandler(out.type);
    if (!handler || (!handler->can_start && !handler->start)) return false;
    out.type = type;
    out.parameters = handler->make_parameters();
    return true;
}

} // namespace c6

namespace c6::city_command_requests {

std::optional<CityCommandContext> World::Resolve(Target target) const {
    if (Hash(target.owner) > 63) return {};
    WorkerCityID key{target.owner, target.id};
    std::optional<WorkerCityID> district;
    if (target.GetType() == 3) {
        if (!district_city) return {};
        const auto id = district_city(key);
        if (!id) return {};
        district = key;
        key.id = *id;
    }
    auto* city = transfers.Find(key);
    if (!city) return {};
    auto ctx = context ? context(*city) : CityCommandContext{transfers, *city};
    ctx.district = district;
    return ctx;
}

CityCommandManager World::Manager(const CityCommandContext& ctx) const {
    return {transfers.cities.grants.game.processor, purchase ? purchase(ctx.city) : nullptr,
        transfers.paused, &ctx, handlers};
}

// Linux XP2 RVA 0x2d213d0
std::unique_ptr<Message> Message::CreateMessage() { return std::make_unique<Message>(); }

// Linux XP2 RVA 0x2d21010
Message::Message() : target{-1, 0, UINT32_MAX} {}

// Linux XP2 RVA 0x2d21070
Message::Message(Target actor, const Request& command) : Message() {
    Init(actor, command);
}

// Linux XP2 RVA 0x2d210e0
void Message::Init(Target actor, const Request& command) {
    target = actor;
    request = command;
}

// Linux XP2 RVA 0x2d21230
void Message::PutInBufferBody(std::ostream& output) const {
    stream::Write(output, target);
    request.Write(output);
}

// Linux XP2 RVA 0x2d21260
void Message::SetFromBufferBody(std::istream& input, const CityCommandRegistry& handlers) {
    stream::Read(input, target);
    request.Read(input, handlers);
}

// Linux XP2 RVA 0x2d21110
void Message::Execute(const World& world) const {
    const Id owner = target.owner;
    const auto ctx = world.Resolve(target);
    if (!ctx) return;
    const auto manager = world.Manager(*ctx);
    const auto command = request.Decode(world.transfers.cities.grants.game.map);
    if (!manager.CanStart(command, false, nullptr)) return;
    manager.Start(command);
    // Independent of the handler's blocker query, even if Start retires the city.
    if (auto& update = world.transfers.effects.update_blocking) update(owner);
}

namespace {

bool Validate(const Cache& cache, Target target, Hash hash, const Arguments& args,
    bool preview, CityCommandResults* results) {
    const auto& world = cache.world;
    const auto ctx = world.Resolve(target);
    if (!ctx) return false;
    Request request;
    if (!world.handlers.MakeRequest(hash, {args, cache.definitions}, request)) return false;
    const auto command = request.Decode(world.transfers.cities.grants.game.map);
    return world.Manager(*ctx).CanStart(command, preview, results);
}

void Broadcast(const Cache& cache, Target target, Hash hash, const Arguments& args) {
    if (Hash(target.owner) > 63 || !cache.turn_active(target.owner)) return;
    Request request;
    if (!cache.world.handlers.MakeRequest(hash, {args, cache.definitions}, request)) return;
    Message message;
    message.Init(target, request);
    cache.broadcast(message);
}

} // namespace

// Linux XP2 RVA 0x271c6c0
bool Cache::CanStartCommand(Target target, Hash hash, const Arguments& args,
    bool preview, CityCommandResults* results) const {
    return Validate(*this, target, hash, args, preview, results);
}

// Linux XP2 RVA 0x271c820
void Cache::RequestCommand(Target target, Hash hash, const Arguments& args) const {
    Broadcast(*this, target, hash, args);
}

// Linux XP2 RVA 0x2c7b310
bool CityCommands::CanStart(Target target, Hash hash, const Arguments& args,
    bool preview, CityCommandResults* results) const {
    return Validate(cache, target, hash, args, preview, results);
}

// Linux XP2 RVA 0x2c7b470
void CityCommands::Request(Target target, Hash hash, const Arguments& args) const {
    Broadcast(cache, target, hash, args);
}

} // namespace c6::city_command_requests

#if 0 // XP2 scaffold
// GameCore::City::Commands::Command
// XP2 pending 0x1fe4bf0
c6::city_command_requests::Command::~Command() {
    /* XP2 assembly
    0x1fe4bf0: add    rdi,0x8
    0x1fe4bf4: jmp    1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x1fe4bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Destroy::ClassParameters
// XP2 pending 0x281a530
c6::city_command_requests::Destroy::~Destroy() {
    /* XP2 assembly
    0x281a530: push   rbx
    0x281a531: mov    rbx,rdi
    0x281a534: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281a539: mov    rdi,rbx
    0x281a53c: pop    rbx
    0x281a53d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281a530";
}
// XP2 pending 0x2819c60
AutoVariableString c6::city_command_requests::Destroy::toString() const {
    /* XP2 assembly
    0x2819c60: push   r14
    0x2819c62: push   rbx
    0x2819c63: push   rax
    0x2819c64: mov    r14,rsi
    0x2819c67: mov    rbx,rdi
    0x2819c6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2819c6f: mov    esi,0x80
    0x2819c74: mov    rdi,rbx
    0x2819c77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2819c7c: mov    edx,DWORD PTR [r14+0x8]
    0x2819c80: mov    ecx,DWORD PTR [r14+0xc]
    0x2819c84: lea    rsi,[rip+0x6fdd96]        # 2f17a21 <typeinfo name for GameCore::City::Commands::Destroy+0x81>
    0x2819c8b: xor    eax,eax
    0x2819c8d: mov    rdi,rbx
    0x2819c90: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2819c95: mov    rax,rbx
    0x2819c98: add    rsp,0x8
    0x2819c9c: pop    rbx
    0x2819c9d: pop    r14
    0x2819c9f: ret
    0x2819ca0: mov    r14,rax
    0x2819ca3: mov    rdi,rbx
    0x2819ca6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2819cab: mov    rdi,r14
    0x2819cae: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2819c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::ManageCitizen::ClassParameters
// XP2 pending 0x281acc0
c6::city_command_requests::ManageCitizen::~ManageCitizen() {
    /* XP2 assembly
    0x281acc0: push   rbx
    0x281acc1: mov    rbx,rdi
    0x281acc4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281acc9: mov    rdi,rbx
    0x281accc: pop    rbx
    0x281accd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281acc0";
}
// XP2 pending 0x281a930
AutoVariableString c6::city_command_requests::ManageCitizen::toString() const {
    /* XP2 assembly
    0x281a930: push   r14
    0x281a932: push   rbx
    0x281a933: push   rax
    0x281a934: mov    rbx,rsi
    0x281a937: mov    r14,rdi
    0x281a93a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281a93f: mov    esi,0x80
    0x281a944: mov    rdi,r14
    0x281a947: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281a94c: mov    ecx,DWORD PTR [rbx+0x14]
    0x281a94f: mov    edx,DWORD PTR [rbx+0x8]
    0x281a952: mov    r8d,DWORD PTR [rbx+0xc]
    0x281a956: mov    r9d,DWORD PTR [rbx+0x10]
    0x281a95a: lea    rsi,[rip+0x6fd221]        # 2f17b82 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0xb2>
    0x281a961: xor    eax,eax
    0x281a963: mov    rdi,r14
    0x281a966: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281a96b: mov    rax,r14
    0x281a96e: add    rsp,0x8
    0x281a972: pop    rbx
    0x281a973: pop    r14
    0x281a975: ret
    0x281a976: mov    rbx,rax
    0x281a979: mov    rdi,r14
    0x281a97c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281a981: mov    rdi,rbx
    0x281a984: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281a930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase::ClassParameters
// XP2 pending 0x281dc60
c6::city_command_requests::Purchase::~Purchase() {
    /* XP2 assembly
    0x281dc60: push   rbx
    0x281dc61: mov    rbx,rdi
    0x281dc64: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281dc69: mov    rdi,rbx
    0x281dc6c: pop    rbx
    0x281dc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281dc60";
}
// XP2 pending 0x281ca20
bool c6::city_command_requests::Purchase::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x281ca20: push   r14
    0x281ca22: push   rbx
    0x281ca23: push   rax
    0x281ca24: mov    r14,rsi
    0x281ca27: mov    rbx,rdi
    0x281ca2a: lea    rsi,[rsp+0x4]
    0x281ca2f: mov    rdi,r14
    0x281ca32: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x281ca37: lea    rsi,[rbx+0x8]
    0x281ca3b: mov    rdi,r14
    0x281ca3e: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x281ca43: lea    rsi,[rbx+0x14]
    0x281ca47: mov    rdi,r14
    0x281ca4a: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x281ca4f: mov    eax,DWORD PTR [rbx+0x14]
    0x281ca52: test   eax,eax
    0x281ca54: je     281ca69
    0x281ca56: cmp    eax,0x1
    0x281ca59: jne    281ca81
    0x281ca5b: lea    rsi,[rbx+0x18]
    0x281ca5f: mov    rdi,r14
    0x281ca62: call   1fb08b0 <void Serialization::EnumFromStream<GameCore::BuildingTypes>(Serialization::IStream&, GameCore::BuildingTypes&)@plt>
    0x281ca67: jmp    281ca81
    0x281ca69: lea    rsi,[rbx+0x18]
    0x281ca6d: mov    rdi,r14
    0x281ca70: call   1ea73c0 <void Serialization::EnumFromStream<GameCore::UnitTypes>(Serialization::IStream&, GameCore::UnitTypes&)@plt>
    0x281ca75: lea    rsi,[rbx+0x1c]
    0x281ca79: mov    rdi,r14
    0x281ca7c: call   1f49dd0 <void Serialization::EnumFromStream<GameCore::MilitaryFormationTypes>(Serialization::IStream&, GameCore::MilitaryFormationTypes&)@plt>
    0x281ca81: lea    rsi,[rbx+0x20]
    0x281ca85: mov    rdi,r14
    0x281ca88: call   1f4efb0 <void Serialization::EnumFromStream<GameCore::YieldTypes>(Serialization::IStream&, GameCore::YieldTypes&)@plt>
    0x281ca8d: add    rbx,0xc
    0x281ca91: mov    rdi,r14
    0x281ca94: mov    rsi,rbx
    0x281ca97: call   1f8f620 <Serialization::operator>>(Serialization::IStream&, GameCore::PlotCoord&)@plt>
    0x281ca9c: mov    al,0x1
    0x281ca9e: add    rsp,0x8
    0x281caa2: pop    rbx
    0x281caa3: pop    r14
    0x281caa5: ret
    */
    throw "TODO: reconstruct 0x281ca20";
}
// XP2 pending 0x281c990
bool c6::city_command_requests::Purchase::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x281c990: push   r14
    0x281c992: push   rbx
    0x281c993: push   rax
    0x281c994: mov    r14,rsi
    0x281c997: mov    rbx,rdi
    0x281c99a: lea    rsi,[rip+0x6fb80f]        # 2f181b0 <GameCore::City::Commands::CurrentVersion>
    0x281c9a1: mov    rdi,r14
    0x281c9a4: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x281c9a9: lea    rsi,[rbx+0x8]
    0x281c9ad: mov    rdi,r14
    0x281c9b0: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x281c9b5: lea    rsi,[rbx+0x14]
    0x281c9b9: mov    rdi,r14
    0x281c9bc: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x281c9c1: mov    eax,DWORD PTR [rbx+0x14]
    0x281c9c4: test   eax,eax
    0x281c9c6: je     281c9db
    0x281c9c8: cmp    eax,0x1
    0x281c9cb: jne    281c9f3
    0x281c9cd: lea    rsi,[rbx+0x18]
    0x281c9d1: mov    rdi,r14
    0x281c9d4: call   1f5e200 <void Serialization::EnumToStream<GameCore::BuildingTypes>(Serialization::OStream&, GameCore::BuildingTypes const&)@plt>
    0x281c9d9: jmp    281c9f3
    0x281c9db: lea    rsi,[rbx+0x18]
    0x281c9df: mov    rdi,r14
    0x281c9e2: call   1faa960 <void Serialization::EnumToStream<GameCore::UnitTypes>(Serialization::OStream&, GameCore::UnitTypes const&)@plt>
    0x281c9e7: lea    rsi,[rbx+0x1c]
    0x281c9eb: mov    rdi,r14
    0x281c9ee: call   1ee9e40 <void Serialization::EnumToStream<GameCore::MilitaryFormationTypes>(Serialization::OStream&, GameCore::MilitaryFormationTypes const&)@plt>
    0x281c9f3: lea    rsi,[rbx+0x20]
    0x281c9f7: mov    rdi,r14
    0x281c9fa: call   1f1b970 <void Serialization::EnumToStream<GameCore::YieldTypes>(Serialization::OStream&, GameCore::YieldTypes const&)@plt>
    0x281c9ff: add    rbx,0xc
    0x281ca03: mov    rdi,r14
    0x281ca06: mov    rsi,rbx
    0x281ca09: call   1f1db30 <Serialization::operator<<(Serialization::OStream&, GameCore::PlotCoord const&)@plt>
    0x281ca0e: mov    al,0x1
    0x281ca10: add    rsp,0x8
    0x281ca14: pop    rbx
    0x281ca15: pop    r14
    0x281ca17: ret
    */
    throw "TODO: reconstruct 0x281c990";
}
// XP2 pending 0x281cab0
bool c6::city_command_requests::Purchase::Read(const Data::TypedVariantMap & kParameters) {
    /* XP2 assembly
    0x281cab0: push   rbp
    0x281cab1: push   r14
    0x281cab3: push   rbx
    0x281cab4: mov    rbx,rsi
    0x281cab7: mov    r14,rdi
    0x281caba: mov    rax,QWORD PTR [rbx]
    0x281cabd: mov    esi,0xb5361112
    0x281cac2: mov    rdi,rbx
    0x281cac5: call   QWORD PTR [rax+0x60]
    0x281cac8: test   rax,rax
    0x281cacb: je     281cb01
    0x281cacd: mov    rdi,rax
    0x281cad0: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cad5: mov    ebp,DWORD PTR [rax]
    0x281cad7: mov    DWORD PTR [r14+0x14],0x1
    0x281cadf: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x281cae4: mov    rdi,rax
    0x281cae7: mov    esi,ebp
    0x281cae9: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x281caee: test   rax,rax
    0x281caf1: je     281cb48
    0x281caf3: mov    rdi,rax
    0x281caf6: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x281cafb: mov    DWORD PTR [r14+0x18],eax
    0x281caff: jmp    281cb6a
    0x281cb01: mov    rax,QWORD PTR [rbx]
    0x281cb04: mov    esi,0x8ec26d13
    0x281cb09: mov    rdi,rbx
    0x281cb0c: call   QWORD PTR [rax+0x60]
    0x281cb0f: test   rax,rax
    0x281cb12: je     281cb4f
    0x281cb14: mov    rdi,rax
    0x281cb17: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cb1c: mov    ebp,DWORD PTR [rax]
    0x281cb1e: mov    DWORD PTR [r14+0x14],0x0
    0x281cb26: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x281cb2b: mov    rdi,rax
    0x281cb2e: mov    esi,ebp
    0x281cb30: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x281cb35: test   rax,rax
    0x281cb38: je     281cb48
    0x281cb3a: mov    rdi,rax
    0x281cb3d: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x281cb42: mov    DWORD PTR [r14+0x18],eax
    0x281cb46: jmp    281cb6a
    0x281cb48: xor    eax,eax
    0x281cb4a: pop    rbx
    0x281cb4b: pop    r14
    0x281cb4d: pop    rbp
    0x281cb4e: ret
    0x281cb4f: mov    rax,QWORD PTR [rbx]
    0x281cb52: mov    esi,0xd17440ae
    0x281cb57: mov    rdi,rbx
    0x281cb5a: call   QWORD PTR [rax+0x60]
    0x281cb5d: test   rax,rax
    0x281cb60: je     281cb6a
    0x281cb62: mov    DWORD PTR [r14+0x14],0x4
    0x281cb6a: mov    rax,QWORD PTR [rbx]
    0x281cb6d: mov    esi,0x2b8aba02
    0x281cb72: mov    rdi,rbx
    0x281cb75: call   QWORD PTR [rax+0x60]
    0x281cb78: test   rax,rax
    0x281cb7b: je     281cb8b
    0x281cb7d: mov    rdi,rax
    0x281cb80: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cb85: mov    eax,DWORD PTR [rax]
    0x281cb87: mov    DWORD PTR [r14+0x20],eax
    0x281cb8b: mov    rax,QWORD PTR [rbx]
    0x281cb8e: mov    esi,0x7ec3eadf
    0x281cb93: mov    rdi,rbx
    0x281cb96: call   QWORD PTR [rax+0x60]
    0x281cb99: test   rax,rax
    0x281cb9c: je     281cbac
    0x281cb9e: mov    rdi,rax
    0x281cba1: call   1e600b0 <Data::TypedVariant::GetValue() const@plt>
    0x281cba6: mov    eax,DWORD PTR [rax]
    0x281cba8: mov    DWORD PTR [r14+0x1c],eax
    0x281cbac: add    r14,0xc
    0x281cbb0: mov    esi,0x53777b05
    0x281cbb5: mov    edx,0x4a6c4a44
    0x281cbba: mov    rdi,rbx
    0x281cbbd: mov    rcx,r14
    0x281cbc0: pop    rbx
    0x281cbc1: pop    r14
    0x281cbc3: pop    rbp
    0x281cbc4: jmp    1e9e9f0 <GameCore::SharedParameters::SingleLocation::Read(Data::TypedVariantMap const&, unsigned int, unsigned int, GameCore::PlotCoord*)@plt>
    */
    throw "TODO: reconstruct 0x281cab0";
}
// XP2 pending 0x281cbd0
AutoVariableString c6::city_command_requests::Purchase::toString() const {
    /* XP2 assembly
    0x281cbd0: push   rbp
    0x281cbd1: push   r15
    0x281cbd3: push   r14
    0x281cbd5: push   rbx
    0x281cbd6: push   rax
    0x281cbd7: mov    rbx,rsi
    0x281cbda: mov    r14,rdi
    0x281cbdd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281cbe2: mov    esi,0x80
    0x281cbe7: mov    rdi,r14
    0x281cbea: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281cbef: mov    ecx,DWORD PTR [rbx+0x14]
    0x281cbf2: test   ecx,ecx
    0x281cbf4: je     281cc3e
    0x281cbf6: cmp    ecx,0x1
    0x281cbf9: jne    281cc84
    0x281cbff: mov    r15d,DWORD PTR [rbx+0x8]
    0x281cc03: mov    edi,DWORD PTR [rbx+0x18]
    0x281cc06: call   1f57cb0 <GameCore::Types::GetName(GameCore::BuildingTypes)@plt>
    0x281cc0b: mov    rcx,rax
    0x281cc0e: mov    r8d,DWORD PTR [rbx+0x18]
    0x281cc12: mov    r9d,DWORD PTR [rbx+0x20]
    0x281cc16: mov    ebp,DWORD PTR [rbx+0xc]
    0x281cc19: mov    ebx,DWORD PTR [rbx+0x10]
    0x281cc1c: lea    rsi,[rip+0x6fb3ed]        # 2f18010 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0xc0>
    0x281cc23: mov    eax,0x0
    0x281cc28: mov    rdi,r14
    0x281cc2b: mov    edx,r15d
    0x281cc2e: push   rbx
    0x281cc2f: push   rbp
    0x281cc30: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281cc35: add    rsp,0x10
    0x281cc39: jmp    281ccdc
    0x281cc3e: mov    r15d,DWORD PTR [rbx+0x8]
    0x281cc42: mov    edi,DWORD PTR [rbx+0x18]
    0x281cc45: call   1e96810 <GameCore::Types::GetName(GameCore::UnitTypes)@plt>
    0x281cc4a: mov    rcx,rax
    0x281cc4d: mov    r8d,DWORD PTR [rbx+0x18]
    0x281cc51: mov    r9d,DWORD PTR [rbx+0x1c]
    0x281cc55: mov    r10d,DWORD PTR [rbx+0x20]
    0x281cc59: mov    ebp,DWORD PTR [rbx+0xc]
    0x281cc5c: mov    ebx,DWORD PTR [rbx+0x10]
    0x281cc5f: sub    rsp,0x8
    0x281cc63: lea    rsi,[rip+0x6fb409]        # 2f18073 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x123>
    0x281cc6a: mov    eax,0x0
    0x281cc6f: mov    rdi,r14
    0x281cc72: mov    edx,r15d
    0x281cc75: push   rbx
    0x281cc76: push   rbp
    0x281cc77: push   r10
    0x281cc79: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281cc7e: add    rsp,0x20
    0x281cc82: jmp    281ccdc
    0x281cc84: mov    edx,DWORD PTR [rbx+0x8]
    0x281cc87: cmp    ecx,0x4
    0x281cc8a: jne    281ccaa
    0x281cc8c: mov    ecx,DWORD PTR [rbx+0x20]
    0x281cc8f: mov    r8d,DWORD PTR [rbx+0xc]
    0x281cc93: mov    r9d,DWORD PTR [rbx+0x10]
    0x281cc97: lea    rsi,[rip+0x6fb44c]        # 2f180ea <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x19a>
    0x281cc9e: xor    eax,eax
    0x281cca0: mov    rdi,r14
    0x281cca3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281cca8: jmp    281ccdc
    0x281ccaa: mov    r8d,DWORD PTR [rbx+0x18]
    0x281ccae: mov    r9d,DWORD PTR [rbx+0x1c]
    0x281ccb2: mov    r10d,DWORD PTR [rbx+0x20]
    0x281ccb6: mov    ebp,DWORD PTR [rbx+0xc]
    0x281ccb9: mov    ebx,DWORD PTR [rbx+0x10]
    0x281ccbc: sub    rsp,0x8
    0x281ccc0: lea    rsi,[rip+0x6fb46d]        # 2f18134 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::NameCity::ClassParameters>+0x1e4>
    0x281ccc7: mov    eax,0x0
    0x281cccc: mov    rdi,r14
    0x281cccf: push   rbx
    0x281ccd0: push   rbp
    0x281ccd1: push   r10
    0x281ccd3: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281ccd8: add    rsp,0x20
    0x281ccdc: mov    rax,r14
    0x281ccdf: add    rsp,0x8
    0x281cce3: pop    rbx
    0x281cce4: pop    r14
    0x281cce6: pop    r15
    0x281cce8: pop    rbp
    0x281cce9: ret
    0x281ccea: mov    rbx,rax
    0x281cced: mov    rdi,r14
    0x281ccf0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281ccf5: mov    rdi,rbx
    0x281ccf8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281cbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::RangeAttack::ClassParameters
// XP2 pending 0x281e7c0
c6::city_command_requests::RangeAttack::~RangeAttack() {
    /* XP2 assembly
    0x281e7c0: push   rbx
    0x281e7c1: mov    rbx,rdi
    0x281e7c4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281e7c9: mov    rdi,rbx
    0x281e7cc: pop    rbx
    0x281e7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281e7c0";
}
// XP2 pending 0x281ded0
AutoVariableString c6::city_command_requests::RangeAttack::toString() const {
    /* XP2 assembly
    0x281ded0: push   r14
    0x281ded2: push   rbx
    0x281ded3: push   rax
    0x281ded4: mov    rbx,rsi
    0x281ded7: mov    r14,rdi
    0x281deda: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281dedf: mov    esi,0x80
    0x281dee4: mov    rdi,r14
    0x281dee7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281deec: mov    edx,DWORD PTR [rbx+0x8]
    0x281deef: mov    ecx,DWORD PTR [rbx+0xc]
    0x281def2: mov    r8d,DWORD PTR [rbx+0x10]
    0x281def6: lea    rsi,[rip+0x6fa474]        # 2f18371 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Purchase::ClassParameters>+0xb1>
    0x281defd: xor    eax,eax
    0x281deff: mov    rdi,r14
    0x281df02: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281df07: mov    rax,r14
    0x281df0a: add    rsp,0x8
    0x281df0e: pop    rbx
    0x281df0f: pop    r14
    0x281df11: ret
    0x281df12: mov    rbx,rax
    0x281df15: mov    rdi,r14
    0x281df18: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281df1d: mov    rdi,rbx
    0x281df20: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281ded0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::SetFocus::ClassParameters
// XP2 pending 0x28199c0
c6::city_command_requests::SetFocus::~SetFocus() {
    /* XP2 assembly
    0x28199c0: push   rbx
    0x28199c1: mov    rbx,rdi
    0x28199c4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x28199c9: mov    rdi,rbx
    0x28199cc: pop    rbx
    0x28199cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x28199c0";
}
// XP2 pending 0x2819660
AutoVariableString c6::city_command_requests::SetFocus::toString() const {
    /* XP2 assembly
    0x2819660: push   r14
    0x2819662: push   rbx
    0x2819663: push   rax
    0x2819664: mov    rbx,rsi
    0x2819667: mov    r14,rdi
    0x281966a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281966f: mov    esi,0x80
    0x2819674: mov    rdi,r14
    0x2819677: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281967c: mov    edx,DWORD PTR [rbx+0x8]
    0x281967f: mov    ecx,DWORD PTR [rbx+0xc]
    0x2819682: mov    r8d,DWORD PTR [rbx+0x10]
    0x2819686: movzx  r9d,BYTE PTR [rbx+0x14]
    0x281968b: lea    rsi,[rip+0x6fe106]        # 2f17798 <typeinfo name for GameCore::City::Commands::BaseHandler+0x88>
    0x2819692: xor    eax,eax
    0x2819694: mov    rdi,r14
    0x2819697: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281969c: mov    rax,r14
    0x281969f: add    rsp,0x8
    0x28196a3: pop    rbx
    0x28196a4: pop    r14
    0x28196a6: ret
    0x28196a7: mov    rbx,rax
    0x28196aa: mov    rdi,r14
    0x28196ad: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28196b2: mov    rdi,rbx
    0x28196b5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2819660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::SwapTileOwner::ClassParameters
// XP2 pending 0x281f0b0
c6::city_command_requests::SwapTileOwner::~SwapTileOwner() {
    /* XP2 assembly
    0x281f0b0: push   rbx
    0x281f0b1: mov    rbx,rdi
    0x281f0b4: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x281f0b9: mov    rdi,rbx
    0x281f0bc: pop    rbx
    0x281f0bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x281f0b0";
}
// XP2 pending 0x281ec20
AutoVariableString c6::city_command_requests::SwapTileOwner::toString() const {
    /* XP2 assembly
    0x281ec20: push   r14
    0x281ec22: push   rbx
    0x281ec23: push   rax
    0x281ec24: mov    rbx,rsi
    0x281ec27: mov    r14,rdi
    0x281ec2a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x281ec2f: mov    esi,0x80
    0x281ec34: mov    rdi,r14
    0x281ec37: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x281ec3c: mov    ecx,DWORD PTR [rbx+0x14]
    0x281ec3f: mov    edx,DWORD PTR [rbx+0x8]
    0x281ec42: mov    r8d,DWORD PTR [rbx+0xc]
    0x281ec46: mov    r9d,DWORD PTR [rbx+0x10]
    0x281ec4a: lea    rsi,[rip+0x6f8f31]        # 2f17b82 <typeinfo name for std::__1::default_delete<GameCore::City::Commands::Destroy::ClassParameters>+0xb2>
    0x281ec51: xor    eax,eax
    0x281ec53: mov    rdi,r14
    0x281ec56: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x281ec5b: mov    rax,r14
    0x281ec5e: add    rsp,0x8
    0x281ec62: pop    rbx
    0x281ec63: pop    r14
    0x281ec65: ret
    0x281ec66: mov    rbx,rax
    0x281ec69: mov    rdi,r14
    0x281ec6c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x281ec71: mov    rdi,rbx
    0x281ec74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x281ec20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Purchase::ClassParameters
// XP2 pending 0x28214b0
c6::city_command_requests::Purchase::Purchase() {
    /* XP2 assembly
    0x28214b0: push   rbx
    0x28214b1: mov    rbx,rdi
    0x28214b4: call   1e0fe30 <GameCore::City::Commands::Purchase::ClassParameters::ClassParameters()@plt>
    0x28214b9: mov    rax,QWORD PTR [rip+0x12eead8]        # 3b0ff98 <vtable for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x55ae0>
    0x28214c0: add    rax,0x10
    0x28214c4: mov    QWORD PTR [rbx],rax
    0x28214c7: pop    rbx
    0x28214c8: ret
    */
    throw "TODO: reconstruct 0x28214b0";
}
// XP2 pending 0x2821560
c6::city_command_requests::Purchase::~Purchase() {
    /* XP2 assembly
    0x2821560: push   rbx
    0x2821561: mov    rbx,rdi
    0x2821564: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2821569: mov    rdi,rbx
    0x282156c: pop    rbx
    0x282156d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2821560";
}
// XP2 pending 0x28209d0
AutoVariableString c6::city_command_requests::Purchase::toString() const {
    /* XP2 assembly
    0x28209d0: push   rbp
    0x28209d1: push   r15
    0x28209d3: push   r14
    0x28209d5: push   rbx
    0x28209d6: push   rax
    0x28209d7: mov    rbx,rsi
    0x28209da: mov    r14,rdi
    0x28209dd: cmp    DWORD PTR [rbx+0x14],0x2
    0x28209e1: jne    2820a34
    0x28209e3: mov    rdi,r14
    0x28209e6: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28209eb: mov    esi,0x80
    0x28209f0: mov    rdi,r14
    0x28209f3: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28209f8: mov    r15d,DWORD PTR [rbx+0x8]
    0x28209fc: mov    edi,DWORD PTR [rbx+0x18]
    0x28209ff: call   1ec4cb0 <GameCore::Types::GetName(GameCore::DistrictTypes)@plt>
    0x2820a04: mov    rcx,rax
    0x2820a07: mov    r8d,DWORD PTR [rbx+0x18]
    0x2820a0b: mov    r9d,DWORD PTR [rbx+0x20]
    0x2820a0f: mov    ebp,DWORD PTR [rbx+0xc]
    0x2820a12: mov    ebx,DWORD PTR [rbx+0x10]
    0x2820a15: lea    rsi,[rip+0x6f821f]        # 2f18c3b <typeinfo name for GameCore::City::Commands::XP1::Purchase::ClassParameters+0x9b>
    0x2820a1c: mov    eax,0x0
    0x2820a21: mov    rdi,r14
    0x2820a24: mov    edx,r15d
    0x2820a27: push   rbx
    0x2820a28: push   rbp
    0x2820a29: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2820a2e: add    rsp,0x10
    0x2820a32: jmp    2820a3f
    0x2820a34: mov    rdi,r14
    0x2820a37: mov    rsi,rbx
    0x2820a3a: call   1fa2ba0 <GameCore::City::Commands::Purchase::ClassParameters::toString() const@plt>
    0x2820a3f: mov    rax,r14
    0x2820a42: add    rsp,0x8
    0x2820a46: pop    rbx
    0x2820a47: pop    r14
    0x2820a49: pop    r15
    0x2820a4b: pop    rbp
    0x2820a4c: ret
    0x2820a4d: mov    rbx,rax
    0x2820a50: mov    rdi,r14
    0x2820a53: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2820a58: mov    rdi,rbx
    0x2820a5b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28209d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>
// XP2 pending 0x22465b0
c6::city_command_requests::Definitions::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22465b0: xorps  xmm0,xmm0
    0x22465b3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22465b7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22465bb: movups XMMWORD PTR [rdi],xmm0
    0x22465be: ret
    */
    throw "TODO: reconstruct 0x22465b0";
}
// XP2 pending 0x2249cb0
c6::city_command_requests::Definitions::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249cb0: push   rbx
    0x2249cb1: mov    rbx,rdi
    0x2249cb4: call   1ec62f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::clear()@plt>
    0x2249cb9: lea    rdi,[rbx+0x18]
    0x2249cbd: call   1e71730 <std::__1::__vector_base<GameCore::Definition::Building*, std::__1::allocator<GameCore::Definition::Building*> >::~__vector_base()@plt>
    0x2249cc2: mov    rdi,rbx
    0x2249cc5: pop    rbx
    0x2249cc6: jmp    1e71730 <std::__1::__vector_base<GameCore::Definition::Building*, std::__1::allocator<GameCore::Definition::Building*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249cb0";
}
// XP2 pending 0x229e760
void c6::city_command_requests::Definitions::clear() {
    /* XP2 assembly
    0x229e760: push   r15
    0x229e762: push   r14
    0x229e764: push   rbx
    0x229e765: mov    r14,rdi
    0x229e768: mov    rbx,QWORD PTR [r14]
    0x229e76b: mov    r15,QWORD PTR [r14+0x8]
    0x229e76f: cmp    rbx,r15
    0x229e772: je     229e797
    0x229e774: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229e780: mov    rdi,QWORD PTR [rbx]
    0x229e783: test   rdi,rdi
    0x229e786: je     229e78e
    0x229e788: mov    rax,QWORD PTR [rdi]
    0x229e78b: call   QWORD PTR [rax+0x8]
    0x229e78e: add    rbx,0x8
    0x229e792: cmp    r15,rbx
    0x229e795: jne    229e780
    0x229e797: mov    rax,QWORD PTR [r14]
    0x229e79a: mov    rcx,QWORD PTR [r14+0x18]
    0x229e79e: mov    QWORD PTR [r14+0x8],rax
    0x229e7a2: mov    QWORD PTR [r14+0x20],rcx
    0x229e7a6: pop    rbx
    0x229e7a7: pop    r14
    0x229e7a9: pop    r15
    0x229e7ab: ret
    */
    throw "TODO: reconstruct 0x229e760";
}
// XP2 pending 0x22b09b0
void c6::city_command_requests::Definitions::reserve(uint32_t count) {
    /* XP2 assembly
    0x22b09b0: push   r14
    0x22b09b2: push   rbx
    0x22b09b3: push   rax
    0x22b09b4: mov    rbx,rdi
    0x22b09b7: mov    r14d,esi
    0x22b09ba: mov    rsi,r14
    0x22b09bd: call   1f61a10 <std::__1::vector<GameCore::Definition::Building*, std::__1::allocator<GameCore::Definition::Building*> >::reserve(unsigned long)@plt>
    0x22b09c2: add    rbx,0x18
    0x22b09c6: mov    rdi,rbx
    0x22b09c9: mov    rsi,r14
    0x22b09cc: add    rsp,0x8
    0x22b09d0: pop    rbx
    0x22b09d1: pop    r14
    0x22b09d3: jmp    1f61a10 <std::__1::vector<GameCore::Definition::Building*, std::__1::allocator<GameCore::Definition::Building*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22b09b0";
}
// XP2 pending 0x22b09f0
void c6::city_command_requests::Definitions::push_back(GameCore::Definition::Building * value) {
    /* XP2 assembly
    0x22b09f0: push   r14
    0x22b09f2: push   rbx
    0x22b09f3: push   rax
    0x22b09f4: mov    rbx,rdi
    0x22b09f7: mov    QWORD PTR [rsp],rsi
    0x22b09fb: test   rsi,rsi
    0x22b09fe: je     22b0a48
    0x22b0a00: mov    rax,QWORD PTR [rbx+0x8]
    0x22b0a04: cmp    rax,QWORD PTR [rbx+0x10]
    0x22b0a08: jae    22b0a18
    0x22b0a0a: mov    rcx,QWORD PTR [rsp]
    0x22b0a0e: mov    QWORD PTR [rax],rcx
    0x22b0a11: add    QWORD PTR [rbx+0x8],0x8
    0x22b0a16: jmp    22b0a23
    0x22b0a18: mov    rsi,rsp
    0x22b0a1b: mov    rdi,rbx
    0x22b0a1e: call   1e38790 <void std::__1::vector<GameCore::Definition::Building*, std::__1::allocator<GameCore::Definition::Building*> >::__emplace_back_slow_path<GameCore::Definition::Building*&>(GameCore::Definition::Building*&)@plt>
    0x22b0a23: mov    rdi,QWORD PTR [rbx+0x18]
    0x22b0a27: mov    rsi,QWORD PTR [rbx+0x20]
    0x22b0a2b: lea    rbx,[rbx+0x18]
    0x22b0a2f: mov    r14,rsp
    0x22b0a32: mov    rdx,r14
    0x22b0a35: call   1e13760 <std::__1::__wrap_iter<GameCore::Definition::Building**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Building**>, GameCore::Definition::Building*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::push_back(GameCore::Definition::Building*)::{lambda(GameCore::Definition::Building const*, GameCore::Definition::Building const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Building**>, std::__1::__wrap_iter<GameCore::Definition::Building**>, GameCore::Definition::Building* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::push_back(GameCore::Definition::Building*)::{lambda(GameCore::Definition::Building const*, GameCore::Definition::Building const*)#1})@plt>
    0x22b0a3a: mov    rdi,rbx
    0x22b0a3d: mov    rsi,rax
    0x22b0a40: mov    rdx,r14
    0x22b0a43: call   1e38ee0 <std::__1::__wrap_iter<GameCore::Definition::Building**> std::__1::vector<GameCore::Definition::Building*, std::__1::allocator<GameCore::Definition::Building*> >::emplace<GameCore::Definition::Building*&>(std::__1::__wrap_iter<GameCore::Definition::Building* const*>, GameCore::Definition::Building*&)@plt>
    0x22b0a48: add    rsp,0x8
    0x22b0a4c: pop    rbx
    0x22b0a4d: pop    r14
    0x22b0a4f: ret
    */
    throw "TODO: reconstruct 0x22b09f0";
}
// XP2 pending 0x22845c0
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::begin() {
    /* XP2 assembly
    0x22845c0: mov    rax,QWORD PTR [rdi]
    0x22845c3: ret
    */
    throw "TODO: reconstruct 0x22845c0";
}
// XP2 pending 0x1fe2970
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::begin() const {
    /* XP2 assembly
    0x1fe2970: mov    rax,QWORD PTR [rdi]
    0x1fe2973: ret
    */
    throw "TODO: reconstruct 0x1fe2970";
}
// XP2 pending 0x22845d0
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::end() {
    /* XP2 assembly
    0x22845d0: mov    rax,QWORD PTR [rdi+0x8]
    0x22845d4: ret
    */
    throw "TODO: reconstruct 0x22845d0";
}
// XP2 pending 0x1fe2980
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::end() const {
    /* XP2 assembly
    0x1fe2980: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe2984: ret
    */
    throw "TODO: reconstruct 0x1fe2980";
}
// XP2 pending 0x2112720
const GameCore::Definition::Building * c6::city_command_requests::Definitions::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2112720: push   rbp
    0x2112721: push   r15
    0x2112723: push   r14
    0x2112725: push   rbx
    0x2112726: push   rax
    0x2112727: mov    r15d,esi
    0x211272a: mov    rbx,QWORD PTR [rdi]
    0x211272d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2112731: xor    r14d,r14d
    0x2112734: cmp    rbx,rbp
    0x2112737: je     211275b
    0x2112739: nop    DWORD PTR [rax+0x0]
    0x2112740: mov    rdi,QWORD PTR [rbx]
    0x2112743: call   1e0f910 <GameCore::Definition::Building::GetDatabaseRowId() const@plt>
    0x2112748: cmp    eax,r15d
    0x211274b: je     2112758
    0x211274d: add    rbx,0x8
    0x2112751: cmp    rbp,rbx
    0x2112754: jne    2112740
    0x2112756: jmp    211275b
    0x2112758: mov    r14,QWORD PTR [rbx]
    0x211275b: mov    rax,r14
    0x211275e: add    rsp,0x8
    0x2112762: pop    rbx
    0x2112763: pop    r14
    0x2112765: pop    r15
    0x2112767: pop    rbp
    0x2112768: ret
    */
    throw "TODO: reconstruct 0x2112720";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>
// XP2 pending 0x22468f0
c6::city_command_requests::Definitions::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22468f0: xorps  xmm0,xmm0
    0x22468f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22468f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22468fb: movups XMMWORD PTR [rdi],xmm0
    0x22468fe: ret
    */
    throw "TODO: reconstruct 0x22468f0";
}
// XP2 pending 0x2249630
c6::city_command_requests::Definitions::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2249630: push   rbx
    0x2249631: mov    rbx,rdi
    0x2249634: call   1ef7fd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::clear()@plt>
    0x2249639: lea    rdi,[rbx+0x18]
    0x224963d: call   1e78db0 <std::__1::__vector_base<GameCore::Definition::District*, std::__1::allocator<GameCore::Definition::District*> >::~__vector_base()@plt>
    0x2249642: mov    rdi,rbx
    0x2249645: pop    rbx
    0x2249646: jmp    1e78db0 <std::__1::__vector_base<GameCore::Definition::District*, std::__1::allocator<GameCore::Definition::District*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2249630";
}
// XP2 pending 0x229fe20
void c6::city_command_requests::Definitions::clear() {
    /* XP2 assembly
    0x229fe20: push   r15
    0x229fe22: push   r14
    0x229fe24: push   rbx
    0x229fe25: mov    r14,rdi
    0x229fe28: mov    rbx,QWORD PTR [r14]
    0x229fe2b: mov    r15,QWORD PTR [r14+0x8]
    0x229fe2f: cmp    rbx,r15
    0x229fe32: je     229fe57
    0x229fe34: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x229fe40: mov    rdi,QWORD PTR [rbx]
    0x229fe43: test   rdi,rdi
    0x229fe46: je     229fe4e
    0x229fe48: mov    rax,QWORD PTR [rdi]
    0x229fe4b: call   QWORD PTR [rax+0x8]
    0x229fe4e: add    rbx,0x8
    0x229fe52: cmp    r15,rbx
    0x229fe55: jne    229fe40
    0x229fe57: mov    rax,QWORD PTR [r14]
    0x229fe5a: mov    rcx,QWORD PTR [r14+0x18]
    0x229fe5e: mov    QWORD PTR [r14+0x8],rax
    0x229fe62: mov    QWORD PTR [r14+0x20],rcx
    0x229fe66: pop    rbx
    0x229fe67: pop    r14
    0x229fe69: pop    r15
    0x229fe6b: ret
    */
    throw "TODO: reconstruct 0x229fe20";
}
// XP2 pending 0x22c2b30
void c6::city_command_requests::Definitions::reserve(uint32_t count) {
    /* XP2 assembly
    0x22c2b30: push   r14
    0x22c2b32: push   rbx
    0x22c2b33: push   rax
    0x22c2b34: mov    rbx,rdi
    0x22c2b37: mov    r14d,esi
    0x22c2b3a: mov    rsi,r14
    0x22c2b3d: call   1f4bff0 <std::__1::vector<GameCore::Definition::District*, std::__1::allocator<GameCore::Definition::District*> >::reserve(unsigned long)@plt>
    0x22c2b42: add    rbx,0x18
    0x22c2b46: mov    rdi,rbx
    0x22c2b49: mov    rsi,r14
    0x22c2b4c: add    rsp,0x8
    0x22c2b50: pop    rbx
    0x22c2b51: pop    r14
    0x22c2b53: jmp    1f4bff0 <std::__1::vector<GameCore::Definition::District*, std::__1::allocator<GameCore::Definition::District*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22c2b30";
}
// XP2 pending 0x22c2b70
void c6::city_command_requests::Definitions::push_back(GameCore::Definition::District * value) {
    /* XP2 assembly
    0x22c2b70: push   r14
    0x22c2b72: push   rbx
    0x22c2b73: push   rax
    0x22c2b74: mov    rbx,rdi
    0x22c2b77: mov    QWORD PTR [rsp],rsi
    0x22c2b7b: test   rsi,rsi
    0x22c2b7e: je     22c2bc8
    0x22c2b80: mov    rax,QWORD PTR [rbx+0x8]
    0x22c2b84: cmp    rax,QWORD PTR [rbx+0x10]
    0x22c2b88: jae    22c2b98
    0x22c2b8a: mov    rcx,QWORD PTR [rsp]
    0x22c2b8e: mov    QWORD PTR [rax],rcx
    0x22c2b91: add    QWORD PTR [rbx+0x8],0x8
    0x22c2b96: jmp    22c2ba3
    0x22c2b98: mov    rsi,rsp
    0x22c2b9b: mov    rdi,rbx
    0x22c2b9e: call   1efa620 <void std::__1::vector<GameCore::Definition::District*, std::__1::allocator<GameCore::Definition::District*> >::__emplace_back_slow_path<GameCore::Definition::District*&>(GameCore::Definition::District*&)@plt>
    0x22c2ba3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22c2ba7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22c2bab: lea    rbx,[rbx+0x18]
    0x22c2baf: mov    r14,rsp
    0x22c2bb2: mov    rdx,r14
    0x22c2bb5: call   1f0a2e0 <std::__1::__wrap_iter<GameCore::Definition::District**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::District**>, GameCore::Definition::District*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::push_back(GameCore::Definition::District*)::{lambda(GameCore::Definition::District const*, GameCore::Definition::District const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::District**>, std::__1::__wrap_iter<GameCore::Definition::District**>, GameCore::Definition::District* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::push_back(GameCore::Definition::District*)::{lambda(GameCore::Definition::District const*, GameCore::Definition::District const*)#1})@plt>
    0x22c2bba: mov    rdi,rbx
    0x22c2bbd: mov    rsi,rax
    0x22c2bc0: mov    rdx,r14
    0x22c2bc3: call   1f8eed0 <std::__1::__wrap_iter<GameCore::Definition::District**> std::__1::vector<GameCore::Definition::District*, std::__1::allocator<GameCore::Definition::District*> >::emplace<GameCore::Definition::District*&>(std::__1::__wrap_iter<GameCore::Definition::District* const*>, GameCore::Definition::District*&)@plt>
    0x22c2bc8: add    rsp,0x8
    0x22c2bcc: pop    rbx
    0x22c2bcd: pop    r14
    0x22c2bcf: ret
    */
    throw "TODO: reconstruct 0x22c2b70";
}
// XP2 pending 0x228d1f0
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::begin() {
    /* XP2 assembly
    0x228d1f0: mov    rax,QWORD PTR [rdi]
    0x228d1f3: ret
    */
    throw "TODO: reconstruct 0x228d1f0";
}
// XP2 pending 0x1fe24d0
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::begin() const {
    /* XP2 assembly
    0x1fe24d0: mov    rax,QWORD PTR [rdi]
    0x1fe24d3: ret
    */
    throw "TODO: reconstruct 0x1fe24d0";
}
// XP2 pending 0x228d200
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::end() {
    /* XP2 assembly
    0x228d200: mov    rax,QWORD PTR [rdi+0x8]
    0x228d204: ret
    */
    throw "TODO: reconstruct 0x228d200";
}
// XP2 pending 0x1fe24e0
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::end() const {
    /* XP2 assembly
    0x1fe24e0: mov    rax,QWORD PTR [rdi+0x8]
    0x1fe24e4: ret
    */
    throw "TODO: reconstruct 0x1fe24e0";
}
// XP2 pending 0x2112780
const GameCore::Definition::District * c6::city_command_requests::Definitions::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x2112780: push   rbp
    0x2112781: push   r15
    0x2112783: push   r14
    0x2112785: push   rbx
    0x2112786: push   rax
    0x2112787: mov    r15d,esi
    0x211278a: mov    rbx,QWORD PTR [rdi]
    0x211278d: mov    rbp,QWORD PTR [rdi+0x8]
    0x2112791: xor    r14d,r14d
    0x2112794: cmp    rbx,rbp
    0x2112797: je     21127bb
    0x2112799: nop    DWORD PTR [rax+0x0]
    0x21127a0: mov    rdi,QWORD PTR [rbx]
    0x21127a3: call   1f5ff20 <GameCore::Definition::District::GetDatabaseRowId() const@plt>
    0x21127a8: cmp    eax,r15d
    0x21127ab: je     21127b8
    0x21127ad: add    rbx,0x8
    0x21127b1: cmp    rbp,rbx
    0x21127b4: jne    21127a0
    0x21127b6: jmp    21127bb
    0x21127b8: mov    r14,QWORD PTR [rbx]
    0x21127bb: mov    rax,r14
    0x21127be: add    rsp,0x8
    0x21127c2: pop    rbx
    0x21127c3: pop    r14
    0x21127c5: pop    r15
    0x21127c7: pop    rbp
    0x21127c8: ret
    */
    throw "TODO: reconstruct 0x2112780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::CityCommands
// XP2 pending 0x2c7b270
c6::city_command_requests::CityCommands::CityCommands() {
    /* XP2 assembly
    0x2c7b270: push   rbx
    0x2c7b271: mov    rbx,rdi
    0x2c7b274: call   1e36460 <GameCore::Interfaces::ICityCommands1::ICityCommands1()@plt>
    0x2c7b279: mov    rax,QWORD PTR [rip+0xe94e50]        # 3b100d0 <vtable for GameCore::Exports::CityCommands+0x24cf0>
    0x2c7b280: add    rax,0x10
    0x2c7b284: mov    QWORD PTR [rbx],rax
    0x2c7b287: mov    DWORD PTR [rbx+0x8],0x1
    0x2c7b28e: pop    rbx
    0x2c7b28f: ret
    */
    throw "TODO: reconstruct 0x2c7b270";
}
// XP2 pending 0x2c7b290
c6::city_command_requests::CityCommands::~CityCommands() {
    /* XP2 assembly
    0x2c7b290: ret
    */
    throw "TODO: reconstruct 0x2c7b290";
}
// XP2 pending 0x2c7b2a0
void * c6::city_command_requests::CityCommands::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7b2a0: push   r15
    0x2c7b2a2: push   r14
    0x2c7b2a4: push   rbx
    0x2c7b2a5: mov    r15,rdx
    0x2c7b2a8: mov    rbx,rsi
    0x2c7b2ab: mov    r14,rdi
    0x2c7b2ae: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7b2b3: mov    rcx,rdx
    0x2c7b2b6: mov    rdi,rbx
    0x2c7b2b9: mov    rsi,r15
    0x2c7b2bc: mov    rdx,rax
    0x2c7b2bf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b2c4: test   al,al
    0x2c7b2c6: jne    2c7b2e2
    0x2c7b2c8: call   1f2aa90 <GameCore::Interfaces::ICityCommands1::GetInterfaceId()@plt>
    0x2c7b2cd: mov    rcx,rdx
    0x2c7b2d0: mov    rdi,rbx
    0x2c7b2d3: mov    rsi,r15
    0x2c7b2d6: mov    rdx,rax
    0x2c7b2d9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7b2de: test   al,al
    0x2c7b2e0: je     2c7b2ec
    0x2c7b2e2: mov    rdi,r14
    0x2c7b2e5: call   1f710c0 <GameCore::Exports::CityCommands::IncrementReference()@plt>
    0x2c7b2ea: jmp    2c7b2ef
    0x2c7b2ec: xor    r14d,r14d
    0x2c7b2ef: mov    rax,r14
    0x2c7b2f2: pop    rbx
    0x2c7b2f3: pop    r14
    0x2c7b2f5: pop    r15
    0x2c7b2f7: ret
    */
    throw "TODO: reconstruct 0x2c7b2a0";
}
// XP2 pending 0x2c7b300
void c6::city_command_requests::CityCommands::Destroy() {
    /* XP2 assembly
    0x2c7b300: jmp    1f67670 <GameCore::Exports::CityCommands::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7b300";
}
// XP2 pending 0x2c7b590
unsigned int c6::city_command_requests::CityCommands::IncrementReference() {
    /* XP2 assembly
    0x2c7b590: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7b593: add    eax,0x1
    0x2c7b596: mov    DWORD PTR [rdi+0x8],eax
    0x2c7b599: ret
    */
    throw "TODO: reconstruct 0x2c7b590";
}
// XP2 pending 0x2c7b5a0
unsigned int c6::city_command_requests::CityCommands::DecrementReference() {
    /* XP2 assembly
    0x2c7b5a0: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7b5a3: cmp    eax,0x1
    0x2c7b5a6: jne    2c7b5b5
    0x2c7b5a8: push   rax
    0x2c7b5a9: call   1f86bc0 <GameCore::Exports::CityCommands::operator delete(void*)@plt>
    0x2c7b5ae: xor    eax,eax
    0x2c7b5b0: add    rsp,0x8
    0x2c7b5b4: ret
    0x2c7b5b5: add    eax,0xffffffff
    0x2c7b5b8: mov    DWORD PTR [rdi+0x8],eax
    0x2c7b5bb: ret
    */
    throw "TODO: reconstruct 0x2c7b5a0";
}
// XP2 pending 0x2c7b250
void c6::city_command_requests::CityCommands::operator delete(void * p) {
    /* XP2 assembly
    0x2c7b250: push   rax
    0x2c7b251: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7b256: pop    rax
    0x2c7b257: ret
    0x2c7b258: mov    rdi,rax
    0x2c7b25b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7b250";
}
// XP2 pending 0x2c7b260
void * c6::city_command_requests::CityCommands::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7b260: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7b260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CityCommand
// XP2 pending 0x271c9a0
c6::city_command_requests::Message::~Message() {
    /* XP2 assembly
    0x271c9a0: push   rbx
    0x271c9a1: mov    rbx,rdi
    0x271c9a4: mov    rax,QWORD PTR [rip+0x13f6675]        # 3b13020 <vtable for GameCore::Messages::CityCommand+0x1f200>
    0x271c9ab: add    rax,0x10
    0x271c9af: mov    QWORD PTR [rbx],rax
    0x271c9b2: lea    rdi,[rbx+0x20]
    0x271c9b6: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x271c9bb: mov    rdi,rbx
    0x271c9be: pop    rbx
    0x271c9bf: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    throw "TODO: reconstruct 0x271c9a0";
}
// XP2 pending 0x2d213b0
c6::city_command_requests::Message::~Message() {
    /* XP2 assembly
    0x2d213b0: push   rbx
    0x2d213b1: mov    rbx,rdi
    0x2d213b4: call   1f78720 <GameCore::Messages::CityCommand::~CityCommand()@plt>
    0x2d213b9: mov    rdi,rbx
    0x2d213bc: pop    rbx
    0x2d213bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d213b0";
}
// XP2 pending 0x2d21350
const char * c6::city_command_requests::Message::GetInstanceName() {
    /* XP2 assembly
    0x2d21350: mov    rax,QWORD PTR [rip+0xde6189]        # 3b074e0 <GameCore::Messages::CityCommand::ms_szIntanceName-0xf90c0>
    0x2d21357: mov    rax,QWORD PTR [rax]
    0x2d2135a: ret
    */
    throw "TODO: reconstruct 0x2d21350";
}
// XP2 pending 0x2d21290
void c6::city_command_requests::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d21290: push   rbp
    0x2d21291: push   r15
    0x2d21293: push   r14
    0x2d21295: push   r13
    0x2d21297: push   r12
    0x2d21299: push   rbx
    0x2d2129a: push   rax
    0x2d2129b: mov    r14,rdx
    0x2d2129e: mov    r15,rsi
    0x2d212a1: mov    rbp,rdi
    0x2d212a4: lea    rbx,[rbp+0x18]
    0x2d212a8: mov    rdi,rbx
    0x2d212ab: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x2d212b0: mov    r13d,eax
    0x2d212b3: mov    rdi,rbx
    0x2d212b6: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d212bb: mov    r12d,eax
    0x2d212be: mov    rdi,rbx
    0x2d212c1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d212c6: mov    ebx,eax
    0x2d212c8: mov    r9d,DWORD PTR [rbp+0x20]
    0x2d212cc: cmp    r13d,0x3
    0x2d212d0: jne    2d212db
    0x2d212d2: lea    rdx,[rip+0x263330]        # 2f84609 <RecycledIDContainerVersion_Current+0x15>
    0x2d212d9: jmp    2d212e2
    0x2d212db: lea    rdx,[rip+0x26334d]        # 2f8462f <RecycledIDContainerVersion_Current+0x3b>
    0x2d212e2: xor    eax,eax
    0x2d212e4: mov    rdi,r15
    0x2d212e7: mov    rsi,r14
    0x2d212ea: mov    ecx,r12d
    0x2d212ed: mov    r8d,ebx
    0x2d212f0: add    rsp,0x8
    0x2d212f4: pop    rbx
    0x2d212f5: pop    r12
    0x2d212f7: pop    r13
    0x2d212f9: pop    r14
    0x2d212fb: pop    r15
    0x2d212fd: pop    rbp
    0x2d212fe: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d21290";
}
#endif // XP2 scaffold

#include "GameCore/City/Founding.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameCore/City/Transfer.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

#include <algorithm>

namespace Simulation::CityCommandRequests {
namespace stream = MessageStream;
namespace {

Id Find(std::span<const Hash> rows, Hash value) {
    if (value < rows.size()) return Id(value);
    // A later insertion into the sorted hash table precedes equal hashes.
    const auto it = std::find(rows.rbegin(), rows.rend(), value);
    return it == rows.rend() ? -1 : Id(it.base() - rows.begin() - 1);
}

bool Location(const Arguments& args, PlotCoord& plot) {
    return GameCore::SharedParameters::SingleLocation::Read(args, Key::x, Key::y, plot);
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
    return FindBuilding(GameCore::Utilities::MakeHash(name));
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
    return FindDistrict(GameCore::Utilities::MakeHash(name));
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
    return FindBuildingIndex(GameCore::Utilities::MakeHash(name));
}

// Linux XP2 RVA 0x29ebbb0
Id Definitions::FindDistrictIndex(const char* name) const {
    return FindDistrictIndex(GameCore::Utilities::MakeHash(name));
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

// Linux XP2 RVA 0x281e7c0
RangeAttack::~RangeAttack() = default;

// Linux XP2 RVA 0x281e470
std::shared_ptr<Parameters> RangeAttack::MakeParameters() {
    return std::shared_ptr<Parameters>(new RangeAttack);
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

// Linux XP2 RVA 0x28199c0
SetFocus::~SetFocus() = default;

// Linux XP2 RVA 0x2819840
std::shared_ptr<Parameters> SetFocus::MakeParameters() {
    return std::shared_ptr<Parameters>(new SetFocus);
}

// Linux XP2 RVA 0x28195d0
bool SetFocus::Read(const Inputs& in) {
    const auto& a = in.args;
    const auto mode = a.find(Key::flags);
    focus.mode = mode == a.end() ? 0 : mode->second;
    if (auto it = a.find(Key::yield); it != a.end()) focus.yield = Id(it->second);
    if (auto it = a.find(Key::enabled); it != a.end()) focus.enabled = std::uint8_t(it->second) != 0;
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

// Linux XP2 RVA 0x281acc0
ManageCitizen::~ManageCitizen() = default;

// Linux XP2 RVA 0x281aab0
std::shared_ptr<Parameters> ManageCitizen::MakeParameters() {
    return std::shared_ptr<Parameters>(new ManageCitizen);
}

// Linux XP2 RVA 0x281a8c0
bool ManageCitizen::Read(const Inputs& in) {
    location.kind = in.args.contains(Key::citizen) ? 5 : in.args.contains(Key::plot) ? 4 : 0;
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

// Linux XP2 RVA 0x281f0b0
SwapTileOwner::~SwapTileOwner() = default;

// Linux XP2 RVA 0x281eee0
std::shared_ptr<Parameters> SwapTileOwner::MakeParameters() {
    return std::shared_ptr<Parameters>(new SwapTileOwner);
}

// Linux XP2 RVA 0x281ebd0
bool SwapTileOwner::Read(const Inputs& in) {
    if (in.args.contains(Key::swap)) location.kind = 6;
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

// Linux XP2 RVA 0x281a530
Destroy::~Destroy() = default;

// Linux XP2 RVA 0x281a160
std::shared_ptr<Parameters> Destroy::MakeParameters() {
    return std::shared_ptr<Parameters>(new Destroy);
}

// The caller supplies the number or precomputed hash for a directive.
// Linux XP2 RVA 0x2819c00
bool Destroy::Read(const Inputs& in) {
    directive = 0;
    if (auto it = in.args.find(Key::flags); it != in.args.end()) directive = Id(it->second);
    else if (auto it = in.args.find(Key::directive); it != in.args.end()) directive = Id(it->second);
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
PurchaseBase::PurchaseBase() : location{-9999, -9999}, kind(0), index(-1), formation(-1), yield(PurchaseYield::none) {}

// Linux XP2 RVA 0x281dc60
PurchaseBase::~PurchaseBase() = default;

// Linux XP2 RVA 0x28214b0
Purchase::Purchase() = default;

// Linux XP2 RVA 0x2821560
Purchase::~Purchase() = default;

// Linux XP2 RVA 0x2821220
std::shared_ptr<Parameters> Purchase::MakeParameters() {
    return std::shared_ptr<Parameters>(new Purchase);
}

// Linux XP2 RVA 0x2820860
bool Purchase::Read(const Inputs& in) {
    return ReadFields(in, true);
}

// Linux XP2 RVA 0x281cab0
bool PurchaseBase::Read(const Inputs& in) {
    return ReadFields(in, false);
}

bool PurchaseBase::ReadFields(const Inputs& in, bool districts) {
    const auto& a = in.args;
    const auto& defs = in.definitions;
    if (auto it = a.find(Key::building); it != a.end()) {
        kind = 1;
        const auto found = defs.FindBuildingIndex(it->second);
        if (found == -1) return false;
        index = found;
    } else if (auto it = a.find(Key::unit); it != a.end()) {
        kind = 0;
        const auto* unit = defs.grants.FindUnitDefinition(it->second);
        if (!unit) return false;
        index = Id(unit - defs.grants.types.data());
    } else if (a.contains(Key::plot)) {
        kind = 4;
    } else if (auto it = a.find(Key::district); districts && it != a.end()) {
        kind = 2;
        const auto found = defs.FindDistrict(it->second);
        if (found == -1) return false;
        index = found;
    }
    if (auto it = a.find(Key::yield); it != a.end()) yield = PurchaseYield(it->second);
    if (auto it = a.find(Key::formation); it != a.end()) formation = Id(it->second);
    return Location(a, location);
}

// Linux XP2 RVA 0x2820720
bool Purchase::Write(std::ostream& output) const {
    return WriteFields(output, true);
}

// Linux XP2 RVA 0x281c990
bool PurchaseBase::Write(std::ostream& output) const {
    return WriteFields(output, false);
}

bool PurchaseBase::WriteFields(std::ostream& output, bool districts) const {
    WriteHeader(output, modifiers);
    stream::Write(output, kind);
    if (kind == 0 || kind == 1 || (districts && kind == 2)) stream::Write(output, index);
    if (kind == 0) stream::Write(output, formation);
    stream::Write(output, yield);
    stream::Write(output, location);
    return true;
}

// Linux XP2 RVA 0x28207c0
bool Purchase::Read(std::istream& input) {
    return ReadFields(input, true);
}

// Linux XP2 RVA 0x281ca20
bool PurchaseBase::Read(std::istream& input) {
    return ReadFields(input, false);
}

bool PurchaseBase::ReadFields(std::istream& input, bool districts) {
    ReadHeader(input, modifiers);
    stream::Read(input, kind);
    if (kind == 0 || kind == 1 || (districts && kind == 2)) stream::Read(input, index);
    if (kind == 0) stream::Read(input, formation);
    stream::Read(input, yield);
    stream::Read(input, location);
    return true;
}

CityCommand::Payload PurchaseBase::Decode(const GameCore::Map::IInstance* map) const {
    PurchaseRequest out;
    out.yield = yield;
    if (kind == 4) out.SetPlot(location);
    else if (kind >= 0 && kind <= 2) {
        const auto* plot = map ? map->GetPlot(location) : nullptr;
        out.parameters = GameCore::City::BuildQueueNode{{ProductionKind(kind), index}, formation, plot ? plot->index : -1};
    }
    return out;
}

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x1fe6f80
Command::Command() : type(-1), flags(0) {}

} // namespace GameCore::City::Commands

namespace Simulation::CityCommandRequests {

// Linux XP2 RVA 0x1fe4be0
Request::Request() : from_user(false) {}

}

namespace GameCore::City::Commands {

Simulation::CityCommand Command::Decode(const GameCore::Map::IInstance* map) const {
    if (!parameters) return {type, {}, flags};
    return {type, parameters->Decode(map), flags, parameters->modifiers};
}

} // namespace GameCore::City::Commands

namespace Simulation::CityCommandRequests {

// Linux XP2 RVA 0x2d20f80
void Request::Write(std::ostream& output) const {
    stream::Write(output, type);
    stream::Write(output, flags);
    if (parameters) parameters->Write(output);
}

// Linux XP2 RVA 0x2d20fc0
void Request::Read(std::istream& input, const GameCore::City::Commands::Manager& handlers) {
    stream::Read(input, type);
    stream::Read(input, flags);
    handlers.MakeParameters(type, *this);
    if (parameters) parameters->Read(input);
}

} // namespace Simulation::CityCommandRequests

namespace Simulation {
namespace requests = CityCommandRequests;

}

namespace GameCore::City::Commands {

// Linux XP2 RVA 0x2819450
std::shared_ptr<Simulation::CityCommandRequests::Parameters> Manager::Handler::MakeParameters() {
    return {};
}

} // namespace GameCore::City::Commands

namespace GameCore::City::Commands {
namespace requests = Simulation::CityCommandRequests;

// Linux XP2 RVA 0x2819380
bool BaseHandler::MakeRequest(const requests::Inputs& in, requests::Request& out) const {
    out.type = GetType();
    out.parameters = NewParameters();
    if (auto it = in.args.find(requests::Key::flags); it != in.args.end()) out.flags = Id(it->second);
    if (out.parameters) {
        if (auto it = in.args.find(requests::Key::modifiers); it != in.args.end())
            out.parameters->SetModifiers(it->second);
        // Native construction succeeds even if a type lookup stops the reader.
        out.parameters->Read(in);
    }
    return true;
}

// Linux XP2 RVA 0x281b310
bool Manager::MakeRequest(Hash hash, const Simulation::CityCommandRequests::Inputs& in, Simulation::CityCommandRequests::Request& out) const {
    out.type = GetHandlerIDFromHash(hash);
    if (out.type == -1) return false;
    const auto* handler = GetHandler(out.type);
    // Slots with neither handler are placeholders for unsupported commands.
    return handler && handler->Supported() && handler->MakeRequest(in, out);
}

// Linux XP2 RVA 0x281b360
bool Manager::MakeParameters(Id type, Simulation::CityCommandRequests::Request& out) const {
    if (type == -1) return false;
    // Lookup uses the existing request type before overwriting it.
    const auto* handler = GetHandler(out.type);
    if (!handler || !handler->Supported()) return false;
    out.type = type;
    out.parameters = handler->NewParameters();
    return true;
}

} // namespace GameCore::City::Commands

namespace Simulation::CityCommandRequests {

std::optional<CityCommandContext> World::Resolve(Target target) const {
    if (Hash(int(target.GetOwner())) > 63) return {};
    WorkerCityID key{int(target.GetOwner()), target.GetID()};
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

}

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d213d0
std::unique_ptr<CityCommand> CityCommand::CreateMessage() { return std::make_unique<CityCommand>(); }

// Linux XP2 RVA 0x2d21010
CityCommand::CityCommand() : target{} {}

// Linux XP2 RVA 0x2d21070
CityCommand::CityCommand(Simulation::CityCommandRequests::Target actor, const Simulation::CityCommandRequests::Request& command) : CityCommand() {
    Init(actor, command);
}

// Linux XP2 RVA 0x2d210e0
void CityCommand::Init(Simulation::CityCommandRequests::Target actor, const Simulation::CityCommandRequests::Request& command) {
    target = actor;
    request = command;
}

// Linux XP2 RVA 0x2d21230
void CityCommand::PutInBufferBody(std::ostream& output) const {
    Simulation::MessageStream::Write(output, target);
    request.Write(output);
}

// Linux XP2 RVA 0x2d21260
void CityCommand::SetFromBufferBody(std::istream& input, const GameCore::City::Commands::Manager& handlers) {
    Simulation::MessageStream::Read(input, target);
    request.Read(input, handlers);
}

// Linux XP2 RVA 0x2d21110
void CityCommand::Execute(const Simulation::CityCommandRequests::World& world) const {
    const Simulation::CityCommandRequests::Id owner = int(target.GetOwner());
    const auto ctx = world.Resolve(target);
    if (!ctx) return;
    const auto manager = world.Manager(*ctx);
    const auto command = request.Decode(world.transfers.cities.grants.game.map);
    if (!manager.CanStart(command, false, nullptr)) return;
    manager.Start(command);
    // Independent of the handler's blocker query, even if Start retires the city.
    if (auto& update = world.transfers.effects.update_blocking) update(owner);
}

} // namespace GameCore::Messages

namespace Simulation::CityCommandRequests {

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
    if (Hash(int(target.GetOwner())) > 63 || !cache.turn_active(int(target.GetOwner()))) return;
    Request request;
    if (!cache.world.handlers.MakeRequest(hash, {args, cache.definitions}, request)) return;
    GameCore::Messages::CityCommand message;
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

}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b310
bool CityCommands::CanStart(Simulation::CityCommandRequests::Target target, Simulation::CityCommandRequests::Hash hash, const Simulation::CityCommandRequests::Arguments& args,
    bool preview, Simulation::CityCommandResults* results) const {
    return Simulation::CityCommandRequests::Validate(cache, target, hash, args, preview, results);
}

// Linux XP2 RVA 0x2c7b470
void CityCommands::Request(Simulation::CityCommandRequests::Target target, Simulation::CityCommandRequests::Hash hash, const Simulation::CityCommandRequests::Arguments& args) const {
    Simulation::CityCommandRequests::Broadcast(cache, target, hash, args);
}

// XP2 pending 0x2c7b250
void CityCommands::Deallocate(void * p) {
    /* XP2 assembly
    0x2c7b250: push   rax
    0x2c7b251: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7b256: pop    rax
    0x2c7b257: ret
    0x2c7b258: mov    rdi,rax
    0x2c7b25b: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2c7b250);
}

// XP2 pending 0x2c7b260
void* CityCommands::Allocate(size_t bytes) {
    /* XP2 assembly
    0x2c7b260: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    ::xp2::unimplemented(0x2c7b260);
}

// XP2 pending 0x2c7b270
void CityCommands::Construct() {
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
    ::xp2::unimplemented(0x2c7b270);
}

// XP2 pending 0x2c7b290
void CityCommands::Destruct() {
    /* XP2 assembly
    0x2c7b290: ret
    */
    ::xp2::unimplemented(0x2c7b290);
}

// XP2 pending 0x2c7b2a0
void * CityCommands::QueryInterface(::Types::GUID guidInterface) {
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
    ::xp2::unimplemented(0x2c7b2a0);
}

// XP2 pending 0x2c7b300
void CityCommands::Destroy() {
    /* XP2 assembly
    0x2c7b300: jmp    1f67670 <GameCore::Exports::CityCommands::DecrementReference()@plt>
    */
    ::xp2::unimplemented(0x2c7b300);
}

// XP2 pending 0x2c7b590
unsigned int CityCommands::IncrementReference() {
    /* XP2 assembly
    0x2c7b590: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7b593: add    eax,0x1
    0x2c7b596: mov    DWORD PTR [rdi+0x8],eax
    0x2c7b599: ret
    */
    ::xp2::unimplemented(0x2c7b590);
}

// XP2 pending 0x2c7b5a0
unsigned int CityCommands::DecrementReference() {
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
    ::xp2::unimplemented(0x2c7b5a0);
}

} // namespace GameCore::Exports

namespace GameCore::Messages {

// XP2 pending 0x271c9a0
// XP2 pending 0x2d213b0
void CityCommand::Destruct() {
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
    /* XP2 assembly
    0x2d213b0: push   rbx
    0x2d213b1: mov    rbx,rdi
    0x2d213b4: call   1f78720 <GameCore::Messages::CityCommand::~CityCommand()@plt>
    0x2d213b9: mov    rdi,rbx
    0x2d213bc: pop    rbx
    0x2d213bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x271c9a0);
}

// XP2 pending 0x2d21290
void CityCommand::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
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
    ::xp2::unimplemented(0x2d21290);
}

// XP2 pending 0x2d21350
const char * CityCommand::GetInstanceName() {
    /* XP2 assembly
    0x2d21350: mov    rax,QWORD PTR [rip+0xde6189]        # 3b074e0 <GameCore::Messages::CityCommand::ms_szIntanceName-0xf90c0>
    0x2d21357: mov    rax,QWORD PTR [rax]
    0x2d2135a: ret
    */
    ::xp2::unimplemented(0x2d21350);
}

} // namespace GameCore::Messages

namespace Simulation::CityCommandRequests {

// XP2 pending 0x281cbd0
std::string PurchaseBase::toString() const {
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
    xp2::unimplemented(0x281cbd0);
}

// XP2 pending 0x28209d0
std::string Purchase::toString() const {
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
    xp2::unimplemented(0x28209d0);
}

// XP2 pending 0x281ded0
std::string RangeAttack::toString() const {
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
    ::xp2::unimplemented(0x281ded0);
}

// XP2 pending 0x281a930
std::string ManageCitizen::toString() const {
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
    ::xp2::unimplemented(0x281a930);
}

// XP2 pending 0x2819660
std::string SetFocus::toString() const {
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
    ::xp2::unimplemented(0x2819660);
}

// XP2 pending 0x281ec20
std::string SwapTileOwner::toString() const {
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
    ::xp2::unimplemented(0x281ec20);
}

// XP2 pending 0x2819c60
std::string Destroy::toString() const {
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
    xp2::unimplemented(0x2819c60);
}

CityCommand::Payload RangeAttack::Decode(const GameCore::Map::IInstance*) const { return location; }

CityCommand::Payload SetFocus::Decode(const GameCore::Map::IInstance*) const { return focus; }

CityCommand::Payload ManageCitizen::Decode(const GameCore::Map::IInstance*) const { return location; }

CityCommand::Payload SwapTileOwner::Decode(const GameCore::Map::IInstance*) const { return location; }

CityCommand::Payload Destroy::Decode(const GameCore::Map::IInstance*) const { return directive; }

} // namespace Simulation::CityCommandRequests

namespace GameCore::Messages {

// Linux XP2 RVA 0x2d21440
bool CityCommand::GetUnreadiesTurn() const { return true; }

} // namespace GameCore::Messages

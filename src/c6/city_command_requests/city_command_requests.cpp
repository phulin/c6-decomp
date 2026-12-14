#include "c6/city_command_requests/city_command_requests.hpp"
#include "c6/initialization/starting_grants.hpp"

#include "c6/city_transfer/city_transfer.hpp"
#include "c6/message_stream/message_stream.hpp"
#include "c6/unit_operations/unit_operations.hpp"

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

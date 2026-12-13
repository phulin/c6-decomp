#include "c6/city_command_requests.hpp"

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
        const auto found = defs.FindBuilding(it->second);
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
            out.parameters->modifiers = it->second;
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
// GameCore::Cache::City::Manager
// XP2 pending 0x271c100
const GameCore::Cache::City::Instance * GameCore::Cache::City::Manager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    throw "TODO: reconstruct 0x271c100";
}
// XP2 pending 0x271c170
const GameCore::Cache::City::Instance * GameCore::Cache::City::Manager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x271c170";
}
// XP2 pending 0x271c1f0
const GameCore::Cache::District::Instance * GameCore::Cache::City::Manager::GetDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    throw "TODO: reconstruct 0x271c1f0";
}
// XP2 pending 0x271c260
const GameCore::Cache::District::Instance * GameCore::Cache::City::Manager::GetDistrictAt(const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x271c260";
}
// XP2 pending 0x271c2e0
const GameCore::Cache::District::Instance * GameCore::Cache::City::Manager::GetDistrictAt(uint uiPlotIndex) {
    throw "TODO: reconstruct 0x271c2e0";
}
// XP2 pending 0x271c370
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(const GameCore::Cache::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x271c370";
}
// XP2 pending 0x271c390
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(int iPlotIndex) {
    throw "TODO: reconstruct 0x271c390";
}
// XP2 pending 0x271c3c0
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(int x, int y) {
    throw "TODO: reconstruct 0x271c3c0";
}
// XP2 pending 0x271c3f0
const GameCore::Cache::Map::Plot::CityAttributes & GameCore::Cache::City::Manager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x271c3f0";
}
// XP2 pending 0x271c410
int GameCore::Cache::City::Manager::GetCityIndexFromPlot(const GameCore::Player::ComponentID & kCityID, const GameCore::PlotCoord & kLocation) {
    throw "TODO: reconstruct 0x271c410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Command
// XP2 pending 0x1fe4bf0
c6::city_command_requests::Command::~Command() {
    throw "TODO: reconstruct 0x1fe4bf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Destroy::ClassParameters
// XP2 pending 0x281a530
c6::city_command_requests::Destroy::~Destroy() {
    throw "TODO: reconstruct 0x281a530";
}
// XP2 pending 0x2819c60
AutoVariableString c6::city_command_requests::Destroy::toString() const {
    throw "TODO: reconstruct 0x2819c60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::ManageCitizen::ClassParameters
// XP2 pending 0x281acc0
c6::city_command_requests::ManageCitizen::~ManageCitizen() {
    throw "TODO: reconstruct 0x281acc0";
}
// XP2 pending 0x281a930
AutoVariableString c6::city_command_requests::ManageCitizen::toString() const {
    throw "TODO: reconstruct 0x281a930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::Purchase::ClassParameters
// XP2 pending 0x281dc60
c6::city_command_requests::Purchase::~Purchase() {
    throw "TODO: reconstruct 0x281dc60";
}
// XP2 pending 0x281ca20
bool c6::city_command_requests::Purchase::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x281ca20";
}
// XP2 pending 0x281c990
bool c6::city_command_requests::Purchase::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x281c990";
}
// XP2 pending 0x281cab0
bool c6::city_command_requests::Purchase::Read(const Data::TypedVariantMap & kParameters) {
    throw "TODO: reconstruct 0x281cab0";
}
// XP2 pending 0x281cbd0
AutoVariableString c6::city_command_requests::Purchase::toString() const {
    throw "TODO: reconstruct 0x281cbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::RangeAttack::ClassParameters
// XP2 pending 0x281e7c0
c6::city_command_requests::RangeAttack::~RangeAttack() {
    throw "TODO: reconstruct 0x281e7c0";
}
// XP2 pending 0x281ded0
AutoVariableString c6::city_command_requests::RangeAttack::toString() const {
    throw "TODO: reconstruct 0x281ded0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::SetFocus::ClassParameters
// XP2 pending 0x28199c0
c6::city_command_requests::SetFocus::~SetFocus() {
    throw "TODO: reconstruct 0x28199c0";
}
// XP2 pending 0x2819660
AutoVariableString c6::city_command_requests::SetFocus::toString() const {
    throw "TODO: reconstruct 0x2819660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::SwapTileOwner::ClassParameters
// XP2 pending 0x281f0b0
c6::city_command_requests::SwapTileOwner::~SwapTileOwner() {
    throw "TODO: reconstruct 0x281f0b0";
}
// XP2 pending 0x281ec20
AutoVariableString c6::city_command_requests::SwapTileOwner::toString() const {
    throw "TODO: reconstruct 0x281ec20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Commands::XP1::Purchase::ClassParameters
// XP2 pending 0x28214b0
c6::city_command_requests::Purchase::Purchase() {
    throw "TODO: reconstruct 0x28214b0";
}
// XP2 pending 0x2821560
c6::city_command_requests::Purchase::~Purchase() {
    throw "TODO: reconstruct 0x2821560";
}
// XP2 pending 0x28209d0
AutoVariableString c6::city_command_requests::Purchase::toString() const {
    throw "TODO: reconstruct 0x28209d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>
// XP2 pending 0x22465b0
c6::city_command_requests::Definitions::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22465b0";
}
// XP2 pending 0x2249cb0
c6::city_command_requests::Definitions::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2249cb0";
}
// XP2 pending 0x229e760
void c6::city_command_requests::Definitions::clear() {
    throw "TODO: reconstruct 0x229e760";
}
// XP2 pending 0x22b09b0
void c6::city_command_requests::Definitions::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22b09b0";
}
// XP2 pending 0x22b09f0
void c6::city_command_requests::Definitions::push_back(GameCore::Definition::Building * value) {
    throw "TODO: reconstruct 0x22b09f0";
}
// XP2 pending 0x22845c0
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::begin() {
    throw "TODO: reconstruct 0x22845c0";
}
// XP2 pending 0x1fe2970
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::begin() const {
    throw "TODO: reconstruct 0x1fe2970";
}
// XP2 pending 0x22845d0
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::end() {
    throw "TODO: reconstruct 0x22845d0";
}
// XP2 pending 0x1fe2980
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::end() const {
    throw "TODO: reconstruct 0x1fe2980";
}
// XP2 pending 0x1fe4ad0
const GameCore::Definition::Building * c6::city_command_requests::Definitions::At(uint32_t index) const {
    throw "TODO: reconstruct 0x1fe4ad0";
}
// XP2 pending 0x2112720
const GameCore::Definition::Building * c6::city_command_requests::Definitions::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2112720";
}
// XP2 pending 0x2907100
const GameCore::Definition::Building * c6::city_command_requests::Definitions::Find(const char * t) const {
    throw "TODO: reconstruct 0x2907100";
}
// XP2 pending 0x28e1390
int32_t c6::city_command_requests::Definitions::FindIndex(uint32_t uiHashOrIndex) const {
    throw "TODO: reconstruct 0x28e1390";
}
// XP2 pending 0x2907730
int32_t c6::city_command_requests::Definitions::FindIndex(const char * t) const {
    throw "TODO: reconstruct 0x2907730";
}
// XP2 pending 0x1fe8280
uint32_t c6::city_command_requests::Definitions::size() const {
    throw "TODO: reconstruct 0x1fe8280";
}
// XP2 pending 0x1fe2260
uint32_t c6::city_command_requests::Definitions::GetCount() const {
    throw "TODO: reconstruct 0x1fe2260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>
// XP2 pending 0x22468f0
c6::city_command_requests::Definitions::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22468f0";
}
// XP2 pending 0x2249630
c6::city_command_requests::Definitions::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2249630";
}
// XP2 pending 0x229fe20
void c6::city_command_requests::Definitions::clear() {
    throw "TODO: reconstruct 0x229fe20";
}
// XP2 pending 0x22c2b30
void c6::city_command_requests::Definitions::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22c2b30";
}
// XP2 pending 0x22c2b70
void c6::city_command_requests::Definitions::push_back(GameCore::Definition::District * value) {
    throw "TODO: reconstruct 0x22c2b70";
}
// XP2 pending 0x228d1f0
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::begin() {
    throw "TODO: reconstruct 0x228d1f0";
}
// XP2 pending 0x1fe24d0
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::begin() const {
    throw "TODO: reconstruct 0x1fe24d0";
}
// XP2 pending 0x228d200
c6::city_command_requests::Definitions::iterator c6::city_command_requests::Definitions::end() {
    throw "TODO: reconstruct 0x228d200";
}
// XP2 pending 0x1fe24e0
c6::city_command_requests::Definitions::const_iterator c6::city_command_requests::Definitions::end() const {
    throw "TODO: reconstruct 0x1fe24e0";
}
// XP2 pending 0x1fe2b00
const GameCore::Definition::District * c6::city_command_requests::Definitions::At(uint32_t index) const {
    throw "TODO: reconstruct 0x1fe2b00";
}
// XP2 pending 0x2112780
const GameCore::Definition::District * c6::city_command_requests::Definitions::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x2112780";
}
// XP2 pending 0x29070e0
const GameCore::Definition::District * c6::city_command_requests::Definitions::Find(const char * t) const {
    throw "TODO: reconstruct 0x29070e0";
}
// XP2 pending 0x29ef780
int32_t c6::city_command_requests::Definitions::FindIndex(uint32_t uiHashOrIndex) const {
    throw "TODO: reconstruct 0x29ef780";
}
// XP2 pending 0x29ebbb0
int32_t c6::city_command_requests::Definitions::FindIndex(const char * t) const {
    throw "TODO: reconstruct 0x29ebbb0";
}
// XP2 pending 0x1fe8270
uint32_t c6::city_command_requests::Definitions::size() const {
    throw "TODO: reconstruct 0x1fe8270";
}
// XP2 pending 0x1fe2250
uint32_t c6::city_command_requests::Definitions::GetCount() const {
    throw "TODO: reconstruct 0x1fe2250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::CityCommands
// XP2 pending 0x2c7b270
c6::city_command_requests::CityCommands::CityCommands() {
    throw "TODO: reconstruct 0x2c7b270";
}
// XP2 pending 0x2c7b290
c6::city_command_requests::CityCommands::~CityCommands() {
    throw "TODO: reconstruct 0x2c7b290";
}
// XP2 pending 0x2c7b2a0
void * c6::city_command_requests::CityCommands::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c7b2a0";
}
// XP2 pending 0x2c7b300
void c6::city_command_requests::CityCommands::Destroy() {
    throw "TODO: reconstruct 0x2c7b300";
}
// XP2 pending 0x2c7b590
unsigned int c6::city_command_requests::CityCommands::IncrementReference() {
    throw "TODO: reconstruct 0x2c7b590";
}
// XP2 pending 0x2c7b5a0
unsigned int c6::city_command_requests::CityCommands::DecrementReference() {
    throw "TODO: reconstruct 0x2c7b5a0";
}
// XP2 pending 0x2c7b250
void c6::city_command_requests::CityCommands::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c7b250";
}
// XP2 pending 0x2c7b260
void * c6::city_command_requests::CityCommands::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c7b260";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CityCommand
// XP2 pending 0x271c9a0
c6::city_command_requests::Message::~Message() {
    throw "TODO: reconstruct 0x271c9a0";
}
// XP2 pending 0x2d213b0
c6::city_command_requests::Message::~Message() {
    throw "TODO: reconstruct 0x2d213b0";
}
// XP2 pending 0x2d21350
const char * c6::city_command_requests::Message::GetInstanceName() {
    throw "TODO: reconstruct 0x2d21350";
}
// XP2 pending 0x2d21290
void c6::city_command_requests::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d21290";
}
#endif // XP2 scaffold

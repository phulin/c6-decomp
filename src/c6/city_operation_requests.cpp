#include "c6/city_operation_requests.hpp"

#include "c6/turn.hpp"
#include "c6/message_stream/message_stream.hpp"

#include <algorithm>

namespace c6 {

// Linux XP2 RVA 0x271c960
bool CachedTurn::IsTurnActive() const {
    return active;
}

// Linux XP2 RVA 0x27e3260
bool CachedTurn::CanUnreadyTurn() const {
    if (static_cast<std::uint32_t>(owner) >= turns.players.size()) return false;
    const auto& player = turns.players[owner];
    return player.valid && player.CanUnreadyTurn(turns.GetPhaseTurnMode(), turns.IsTurnProcessing());
}

namespace city_operations {

// Linux XP2 RVA 0x2d21840
std::string_view Message::GetInstanceName() {
    return "CityOperation";
}

// Linux XP2 RVA 0x2d215b0
Message::Message() : type(0x7ce9adc2), name(GetInstanceName()) {}

// Linux XP2 RVA 0x2d21610
Message::Message(Id player, Hash id, const BuildRequest& order) : Message() {
    Init(player, id, order);
}

// Linux XP2 RVA 0x2d218a0
std::unique_ptr<Message> Message::CreateMessage() {
    return std::make_unique<Message>();
}

// Linux XP2 RVA 0x2d21680
void Message::Init(Id player, Hash id, const BuildRequest& order) {
    owner = player;
    city = id;
    request = order;
}

// Linux XP2 RVA 0x2d21910
bool Message::GetUnreadiesTurn() const {
    return true;
}

// Linux XP2 RVA 0x2d216b0
void Message::Execute(const Cache& cache) const {
    if (!cache.bound(owner)) return;
    auto* queue = cache.find(city);
    if (!queue) return;
    cache.manager.Add(*queue, request, static_cast<BuildInsertMode>(0));
    cache.update_blocking(owner);
}

bool Cache::bound(Id id) const {
    return Hash(id) < 64 && id == manager.owner;
}

// Linux XP2 RVA 0x271c4b0
bool Cache::CanStartOperation(Id owner, Hash city, Hash operation, const BuildFields& fields,
                              bool preview, ProductionDiagnostics* results) const {
    if (!bound(owner)) return false;
    auto* queue = find(city);
    if (!queue) return false;
    BuildRequest request;
    if (!manager.MakeRequest(operation, *queue, map, fields, request)) return false;
    if (lock) lock(true);
    struct Unlock {
        const std::function<void(bool)>& lock;
        ~Unlock() { if (lock) lock(false); }
    } guard{lock};
    return manager.CanStart(*queue, request, preview, results);
}

void Cache::send(Hash city, Hash operation, const BuildFields& fields) const {
    BuildRequest request;
    if (!manager.MakeRequest(operation, definitions, map, fields, request)) return;
    Message message;
    message.Init(manager.owner, city, request);
    broadcast(message);
}

// Linux XP2 RVA 0x271c5c0
void Cache::RequestOperation(Id owner, Hash city, Hash operation, const BuildFields& fields) const {
    if (!bound(owner) || (!player.IsTurnActive() && !player.CanUnreadyTurn())) return;
    send(city, operation, fields);
}

// Linux XP2 RVA 0x2c7bf20
bool CityOperations::CanStart(Id owner, Hash city, Hash operation, const BuildFields& fields,
                              bool preview, ProductionDiagnostics* results) const {
    if (!cache.bound(owner)) return false;
    auto* queue = cache.find(city);
    if (!queue) return false;
    BuildRequest request;
    return cache.manager.MakeRequest(operation, *queue, cache.map, fields, request) &&
           cache.manager.CanStart(*queue, request, preview, results);
}

// Linux XP2 RVA 0x2c7c010
void CityOperations::Request(Id owner, Hash city, Hash operation, const BuildFields& fields) const {
    if (cache.bound(owner) && cache.player.IsTurnActive()) cache.send(city, operation, fields);
}

// Linux XP2 RVA 0x2c7e2d0
void RequestCityOperation(const Cache& cache, Id owner, Hash city, Hash operation, const BuildFields& fields) {
    if (operation == CityBuildOperation::hash) cache.RequestOperation(owner, city, operation, fields);
}

namespace {
using Kind = ProductionKind;
namespace wire = message_stream;

Id lookup(std::span<const Hash> rows, Hash key) {
    if (key < rows.size()) return static_cast<Id>(key);
    if (key == UINT32_MAX) return -1;
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : static_cast<Id>(it - rows.begin());
}

Hash encode(std::span<const Hash> rows, Id index) {
    if (Hash(index) < rows.size()) return rows[index];
    return lookup(rows, Hash(index)) == -1 ? UINT32_MAX : Hash(index);
}

template<class T>
T read(std::istream& input) {
    T value;
    wire::Read(input, value);
    return value;
}

PlotCoord location(const BuildParameters& params, const Map& map) {
    if (params.raw_location) return *params.raw_location;
    const auto* plot = map.GetPlot(params.plot);
    return plot ? plot->location : PlotCoord{-9999, -9999};
}
} // namespace

// Linux XP2 RVA 0x2015830
template<> Hash Types<Kind::building>::IndexToHash(Id index) const {
    return encode(rows, index);
}

// Linux XP2 RVA 0x1ffb930
template<> Id Types<Kind::building>::HashToIndex(Hash hash) const {
    return lookup(rows, hash);
}

// Linux XP2 RVA 0x200dea0
template<> void Types<Kind::building>::WriteIndexToHash(std::ostream& out, Id index) const {
    wire::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4ed30
template<> void Types<Kind::building>::Write(std::ostream& out, Id index) const {
    WriteIndexToHash(out, index);
}

// Linux XP2 RVA 0x2d4ed60
template<> Id Types<Kind::building>::Read(std::istream& in) const {
    return HashToIndex(read<Hash>(in));
}

// Linux XP2 RVA 0x2005d70
template<> Hash Types<Kind::unit>::IndexToHash(Id index) const {
    return encode(rows, index);
}

// Linux XP2 RVA 0x1ffc120
template<> Id Types<Kind::unit>::HashToIndex(Hash hash) const {
    return lookup(rows, hash);
}

// Linux XP2 RVA 0x2002750
template<> void Types<Kind::unit>::WriteIndexToHash(std::ostream& out, Id index) const {
    wire::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4ec50
template<> void Types<Kind::unit>::Write(std::ostream& out, Id index) const {
    WriteIndexToHash(out, index);
}

// Linux XP2 RVA 0x2d4ec80
template<> Id Types<Kind::unit>::Read(std::istream& in) const {
    return HashToIndex(read<Hash>(in));
}

// Linux XP2 RVA 0x20054a0
template<> Hash Types<Kind::district>::IndexToHash(Id index) const {
    return encode(rows, index);
}

// Linux XP2 RVA 0x1ffbbd0
template<> Id Types<Kind::district>::HashToIndex(Hash hash) const {
    return lookup(rows, hash);
}

// Linux XP2 RVA 0x20024c0
template<> void Types<Kind::district>::WriteIndexToHash(std::ostream& out, Id index) const {
    wire::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4ebe0
template<> void Types<Kind::district>::Write(std::ostream& out, Id index) const {
    WriteIndexToHash(out, index);
}

// Linux XP2 RVA 0x2d4ec10
template<> Id Types<Kind::district>::Read(std::istream& in) const {
    return HashToIndex(read<Hash>(in));
}

// Linux XP2 RVA 0x20e9ab0
template<> Hash Types<Kind::project>::IndexToHash(Id index) const {
    return encode(rows, index);
}

// Linux XP2 RVA 0x1ffc3c0
template<> Id Types<Kind::project>::HashToIndex(Hash hash) const {
    return lookup(rows, hash);
}

// Linux XP2 RVA 0x20e81f0
template<> void Types<Kind::project>::WriteIndexToHash(std::ostream& out, Id index) const {
    wire::Write(out, IndexToHash(index));
}

// Linux XP2 RVA 0x2d4f500
template<> void Types<Kind::project>::Write(std::ostream& out, Id index) const {
    WriteIndexToHash(out, index);
}

// Linux XP2 RVA 0x2d4f530
template<> Id Types<Kind::project>::Read(std::istream& in) const {
    return HashToIndex(read<Hash>(in));
}

// Linux XP2 RVA 0x2d50050
void Codec::WriteOperation(std::ostream& out, Id id) {
    wire::Write(out, id);
}

// Linux XP2 RVA 0x2d50080
Id Codec::ReadOperation(std::istream& in) {
    return read<Id>(in);
}

// Linux XP2 RVA 0x2d4fc90
void Codec::WriteFormation(std::ostream& out, Id formation) {
    wire::Write(out, formation);
}

// Linux XP2 RVA 0x2d4fcc0
Id Codec::ReadFormation(std::istream& in) {
    return read<Id>(in);
}

// Linux XP2 RVA 0x2d21800
void Codec::WriteMode(std::ostream& out, BuildInsertMode mode) {
    wire::Write(out, mode);
}

// Linux XP2 RVA 0x2d21820
BuildInsertMode Codec::ReadMode(std::istream& in) {
    return read<BuildInsertMode>(in);
}

// Linux XP2 RVA 0x2821770
void Codec::WriteParameters(std::ostream& out, const BuildParameters& params) const {
    wire::Write(out, Hash{1});
    buildings.Write(out, params.Type(Kind::building));
    units.Write(out, params.Type(Kind::unit));
    WriteFormation(out, params.formation);
    districts.Write(out, params.Type(Kind::district));
    projects.Write(out, params.Type(Kind::project));
    wire::Write(out, params.modifiers);
    wire::Write(out, location(params, map));
}

// Linux XP2 RVA 0x28216f0
void Codec::ReadParameters(std::istream& in, BuildParameters& params) const {
    read<Hash>(in);
    params.SetBuildingType(buildings.Read(in));
    params.SetUnitType(units.Read(in));
    params.SetMilitaryFormationType(ReadFormation(in));
    params.SetDistrictType(districts.Read(in));
    params.SetProjectType(projects.Read(in));
    params.SetModifiers(read<Hash>(in));
    params.SetLocation(read<PlotCoord>(in), map);
}

// Linux XP2 RVA 0x2d214d0
void Codec::WriteRequest(std::ostream& out, const BuildRequest& order) const {
    WriteOperation(out, order.operation);
    wire::Write(out, order.parameters ? order.parameters->item.kind : static_cast<Kind>(-1));
    if (order.parameters) WriteParameters(out, *order.parameters);
    WriteMode(out, order.mode);
    wire::Write(out, order.index);
    wire::Write(out, order.source);
}

// Linux XP2 RVA 0x2d21530
void Codec::ReadRequest(std::istream& in, BuildRequest& order) const {
    order.operation = ReadOperation(in);
    const auto kind = read<Kind>(in);
    manager.MakeParameters(order);
    if (order.parameters) {
        order.parameters->item.kind = kind;
        ReadParameters(in, *order.parameters);
    }
    order.mode = ReadMode(in);
    order.index = read<Id>(in);
    order.source = read<Id>(in);
}

// Linux XP2 RVA 0x2d21750
void Codec::PutInBufferBody(std::ostream& out, const Message& message) const {
    wire::Write(out, NotificationTarget{static_cast<std::int16_t>(message.owner),
                                        message.component_type, message.city});
    WriteRequest(out, message.request);
}

// Linux XP2 RVA 0x2d21780
void Codec::SetFromBufferBody(std::istream& in, Message& message) const {
    const auto target = read<NotificationTarget>(in);
    message.owner = target.owner;
    message.component_type = target.type;
    message.city = target.id;
    ReadRequest(in, message.request);
}

// Version 2 Build operations contain only the type selected by the subtype.
// Linux XP2 RVA 0x2822620
void Codec::WriteBuild(std::ostream& out, const BuildOperation& order) const {
    if (!order.parameters) throw std::invalid_argument("missing build parameters");
    const auto& params = *order.parameters;
    wire::Write(out, Id{2});
    WriteOperation(out, order.operation);
    wire::Write(out, params.item.kind);
    wire::Write(out, order.flags);
    switch (params.item.kind) {
    case Kind::unit:
        units.Write(out, params.GetUnitType());
        WriteFormation(out, params.GetMilitaryFormationType());
        break;
    case Kind::building: buildings.Write(out, params.GetBuildingType()); break;
    case Kind::district: districts.Write(out, params.GetDistrictType()); break;
    case Kind::project: projects.Write(out, params.GetProjectType()); break;
    default: break;
    }
    wire::Write(out, params.modifiers);
    wire::Write(out, location(params, map));
}

// Linux XP2 RVA 0x2822740
void Codec::ReadBuild(std::istream& in, BuildOperation& order) const {
    read<Id>(in);
    order.operation = ReadOperation(in);
    const auto kind = read<Kind>(in);
    order.flags = read<Hash>(in);
    order.parameters = CityBuildOperation::MakeParameters();
    auto& params = *order.parameters;
    params.item.kind = kind;
    switch (kind) {
    case Kind::unit:
        params.SetUnitType(units.Read(in));
        params.SetMilitaryFormationType(ReadFormation(in));
        break;
    case Kind::building: params.SetBuildingType(buildings.Read(in)); break;
    case Kind::district: params.SetDistrictType(districts.Read(in)); break;
    case Kind::project: params.SetProjectType(projects.Read(in)); break;
    default: break;
    }
    params.SetModifiers(read<Hash>(in));
    params.SetLocation(read<PlotCoord>(in), map);
}

} // namespace city_operations
} // namespace c6

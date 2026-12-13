#include "c6/city_operation_requests.hpp"

#include "c6/turn.hpp"
#include "c6/message_stream.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Cache::Player::Instance
// XP2 pending 0x27e2300
c6::CachedTurn::CachedTurn(GameCore::PlayerTypes eID) {
    throw "TODO: reconstruct 0x27e2300";
}
// XP2 pending 0x27e23f0
c6::CachedTurn::~CachedTurn() {
    throw "TODO: reconstruct 0x27e23f0";
}
// XP2 pending 0x27e2430
void c6::CachedTurn::Initialize(const GameCore::Player::Instance * pkPlayer, bool bInitializeChildObjects) {
    throw "TODO: reconstruct 0x27e2430";
}
// XP2 pending 0x27e2a00
void c6::CachedTurn::Uninitialize() {
    throw "TODO: reconstruct 0x27e2a00";
}
// XP2 pending 0x27e2b50
void c6::CachedTurn::Update(const GameCore::Player::Instance * pkPlayer, bool bUpdateChildObjects, bool bSyncCheck) {
    throw "TODO: reconstruct 0x27e2b50";
}
// XP2 pending 0x27e2f00
void c6::CachedTurn::Update(const GameCore::Cache::Player::EventStream::PlayerEntry & kEventData, bool bUpdateChildObjects) {
    throw "TODO: reconstruct 0x27e2f00";
}
// XP2 pending 0x27e2b40
bool c6::CachedTurn::IsInitialized() const {
    throw "TODO: reconstruct 0x27e2b40";
}
// XP2 pending 0x27063a0
GameCore::PlayerTypes c6::CachedTurn::GetID() const {
    throw "TODO: reconstruct 0x27063a0";
}
// XP2 pending 0x279b930
GameCore::Cache::Player::PlayerID c6::CachedTurn::GetComponentID() const {
    throw "TODO: reconstruct 0x279b930";
}
// XP2 pending 0x279b5a0
GameCore::TeamTypes c6::CachedTurn::GetTeam() const {
    throw "TODO: reconstruct 0x279b5a0";
}
// XP2 pending 0x27796d0
bool c6::CachedTurn::IsAlive() const {
    throw "TODO: reconstruct 0x27796d0";
}
// XP2 pending 0x2706370
bool c6::CachedTurn::WasEverAlive() const {
    throw "TODO: reconstruct 0x2706370";
}
// XP2 pending 0x278a410
bool c6::CachedTurn::IsHuman() const {
    throw "TODO: reconstruct 0x278a410";
}
// XP2 pending 0x279b980
bool c6::CachedTurn::IsAI() const {
    throw "TODO: reconstruct 0x279b980";
}
// XP2 pending 0x27e2f40
bool c6::CachedTurn::IsBarbarian() const {
    throw "TODO: reconstruct 0x27e2f40";
}
// XP2 pending 0x280edf0
bool c6::CachedTurn::IsFreeCities() const {
    throw "TODO: reconstruct 0x280edf0";
}
// XP2 pending 0x278a400
bool c6::CachedTurn::IsMajor() const {
    throw "TODO: reconstruct 0x278a400";
}
// XP2 pending 0x279b970
bool c6::CachedTurn::IsMinor() const {
    throw "TODO: reconstruct 0x279b970";
}
// XP2 pending 0x27e3220
bool c6::CachedTurn::IsTurnActiveComplete() const {
    throw "TODO: reconstruct 0x27e3220";
}
// XP2 pending 0x2c8d250
bool c6::CachedTurn::NeedsTurnActiveUpdate() const {
    throw "TODO: reconstruct 0x2c8d250";
}
// XP2 pending 0x2c8d240
bool c6::CachedTurn::IsSimultaneousTurns() const {
    throw "TODO: reconstruct 0x2c8d240";
}
// XP2 pending 0x279b950
int c6::CachedTurn::GetScore() const {
    throw "TODO: reconstruct 0x279b950";
}
// XP2 pending 0x27e2fe0
int c6::CachedTurn::GetCategoryScore(int eCategory) const {
    throw "TODO: reconstruct 0x27e2fe0";
}
// XP2 pending 0x27e3040
GameCore::FixedPoint c6::CachedTurn::GetCivilianLoyalty() const {
    throw "TODO: reconstruct 0x27e3040";
}
// XP2 pending 0x27e30a0
int c6::CachedTurn::GetFavor() const {
    throw "TODO: reconstruct 0x27e30a0";
}
// XP2 pending 0x27e30d0
GameCore::FixedPoint c6::CachedTurn::GetFavorPerTurn() const {
    throw "TODO: reconstruct 0x27e30d0";
}
// XP2 pending 0x27e3150
std::__1::string c6::CachedTurn::GetFavorPerTurnToolTip() const {
    throw "TODO: reconstruct 0x27e3150";
}
// XP2 pending 0x27e31f0
int c6::CachedTurn::GetFavorEnteringCongress() const {
    throw "TODO: reconstruct 0x27e31f0";
}
// XP2 pending 0x279b960
GameCore::EraTypes c6::CachedTurn::GetEra() const {
    throw "TODO: reconstruct 0x279b960";
}
// XP2 pending 0x2c8d230
GameCore::CivilizationTypes c6::CachedTurn::GetCivilization() const {
    throw "TODO: reconstruct 0x2c8d230";
}
// XP2 pending 0x27e2f80
GameCore::FixedPoint c6::CachedTurn::GetYieldRate(GameCore::YieldTypes eYield) const {
    throw "TODO: reconstruct 0x27e2f80";
}
// XP2 pending 0x27e32a0
const GameCore::Cache::Player::Cities & c6::CachedTurn::GetCities() const {
    throw "TODO: reconstruct 0x27e32a0";
}
// XP2 pending 0x27e32b0
const GameCore::Cache::Player::Districts & c6::CachedTurn::GetDistricts() const {
    throw "TODO: reconstruct 0x27e32b0";
}
// XP2 pending 0x27e32c0
const GameCore::Cache::Player::Techs & c6::CachedTurn::GetTechs() const {
    throw "TODO: reconstruct 0x27e32c0";
}
// XP2 pending 0x27e32d0
const GameCore::Cache::Player::Resources & c6::CachedTurn::GetResources() const {
    throw "TODO: reconstruct 0x27e32d0";
}
// XP2 pending 0x27e32e0
const GameCore::Cache::Player::Culture & c6::CachedTurn::GetCulture() const {
    throw "TODO: reconstruct 0x27e32e0";
}
// XP2 pending 0x27e32f0
const GameCore::Cache::Player::Diplomacy & c6::CachedTurn::GetDiplomacy() const {
    throw "TODO: reconstruct 0x27e32f0";
}
// XP2 pending 0x27e3300
const GameCore::Cache::AI::Diplomatic & c6::CachedTurn::GetDiplomaticAI() const {
    throw "TODO: reconstruct 0x27e3300";
}
// XP2 pending 0x27e3310
const GameCore::Cache::AI::GrandStrategic & c6::CachedTurn::GetGrandStrategicAI() const {
    throw "TODO: reconstruct 0x27e3310";
}
// XP2 pending 0x27e3320
const GameCore::Cache::Player::Religion & c6::CachedTurn::GetReligion() const {
    throw "TODO: reconstruct 0x27e3320";
}
// XP2 pending 0x27e3330
const GameCore::Cache::Player::Trade & c6::CachedTurn::GetTrade() const {
    throw "TODO: reconstruct 0x27e3330";
}
// XP2 pending 0x27e3340
const GameCore::Cache::Player::Treasury & c6::CachedTurn::GetTreasury() const {
    throw "TODO: reconstruct 0x27e3340";
}
// XP2 pending 0x27e3350
const GameCore::Cache::Player::Units & c6::CachedTurn::GetUnits() const {
    throw "TODO: reconstruct 0x27e3350";
}
// XP2 pending 0x27e3360
const GameCore::Cache::Player::WMDs & c6::CachedTurn::GetWMDs() const {
    throw "TODO: reconstruct 0x27e3360";
}
// XP2 pending 0x27e3370
const GameCore::Cache::Player::Improvements & c6::CachedTurn::GetImprovements() const {
    throw "TODO: reconstruct 0x27e3370";
}
// XP2 pending 0x27e3380
const GameCore::Cache::Player::Stats & c6::CachedTurn::GetStats() const {
    throw "TODO: reconstruct 0x27e3380";
}
// XP2 pending 0x27e3390
const GameCore::Cache::Player::GreatPeoplePoints & c6::CachedTurn::GetGreatPeoplePoints() const {
    throw "TODO: reconstruct 0x27e3390";
}
// XP2 pending 0x27e33a0
const GameCore::Cache::Player::Influence & c6::CachedTurn::GetInfluence() const {
    throw "TODO: reconstruct 0x27e33a0";
}
// XP2 pending 0x27e33b0
const GameCore::Cache::AI::InfluenceMap & c6::CachedTurn::GetInfluenceMap() const {
    throw "TODO: reconstruct 0x27e33b0";
}
// XP2 pending 0x27e33c0
const GameCore::Cache::Player::Governors & c6::CachedTurn::GetGovernors() const {
    throw "TODO: reconstruct 0x27e33c0";
}
// XP2 pending 0x27e28d0
GameCore::Cache::Player::Cities & c6::CachedTurn::EditCities() {
    throw "TODO: reconstruct 0x27e28d0";
}
// XP2 pending 0x27e28e0
GameCore::Cache::Player::Districts & c6::CachedTurn::EditDistricts() {
    throw "TODO: reconstruct 0x27e28e0";
}
// XP2 pending 0x27e2900
GameCore::Cache::Player::Techs & c6::CachedTurn::EditTechs() {
    throw "TODO: reconstruct 0x27e2900";
}
// XP2 pending 0x27e2960
GameCore::Cache::Player::Resources & c6::CachedTurn::EditResources() {
    throw "TODO: reconstruct 0x27e2960";
}
// XP2 pending 0x27e2910
GameCore::Cache::Player::Culture & c6::CachedTurn::EditCulture() {
    throw "TODO: reconstruct 0x27e2910";
}
// XP2 pending 0x27e2920
GameCore::Cache::Player::Diplomacy & c6::CachedTurn::EditDiplomacy() {
    throw "TODO: reconstruct 0x27e2920";
}
// XP2 pending 0x27e2930
GameCore::Cache::AI::Diplomatic & c6::CachedTurn::EditDiplomaticAI() {
    throw "TODO: reconstruct 0x27e2930";
}
// XP2 pending 0x27e2940
GameCore::Cache::AI::GrandStrategic & c6::CachedTurn::EditGrandStrategicAI() {
    throw "TODO: reconstruct 0x27e2940";
}
// XP2 pending 0x27e2950
GameCore::Cache::Player::Religion & c6::CachedTurn::EditReligion() {
    throw "TODO: reconstruct 0x27e2950";
}
// XP2 pending 0x27e2970
GameCore::Cache::Player::Trade & c6::CachedTurn::EditTrade() {
    throw "TODO: reconstruct 0x27e2970";
}
// XP2 pending 0x27e2980
GameCore::Cache::Player::Treasury & c6::CachedTurn::EditTreasury() {
    throw "TODO: reconstruct 0x27e2980";
}
// XP2 pending 0x27e28f0
GameCore::Cache::Player::Units & c6::CachedTurn::EditUnits() {
    throw "TODO: reconstruct 0x27e28f0";
}
// XP2 pending 0x27e2990
GameCore::Cache::Player::WMDs & c6::CachedTurn::EditWMDs() {
    throw "TODO: reconstruct 0x27e2990";
}
// XP2 pending 0x27e29a0
GameCore::Cache::Player::Improvements & c6::CachedTurn::EditImprovements() {
    throw "TODO: reconstruct 0x27e29a0";
}
// XP2 pending 0x27e29b0
GameCore::Cache::Player::Stats & c6::CachedTurn::EditStats() {
    throw "TODO: reconstruct 0x27e29b0";
}
// XP2 pending 0x27e29c0
GameCore::Cache::Player::GreatPeoplePoints & c6::CachedTurn::EditGreatPeoplePoints() {
    throw "TODO: reconstruct 0x27e29c0";
}
// XP2 pending 0x27e29d0
GameCore::Cache::Player::Influence & c6::CachedTurn::EditInfluence() {
    throw "TODO: reconstruct 0x27e29d0";
}
// XP2 pending 0x27e29e0
GameCore::Cache::AI::InfluenceMap & c6::CachedTurn::EditInfluenceMap() {
    throw "TODO: reconstruct 0x27e29e0";
}
// XP2 pending 0x27e29f0
GameCore::Cache::Player::Governors & c6::CachedTurn::EditGovernors() {
    throw "TODO: reconstruct 0x27e29f0";
}
// XP2 pending 0x279e630
const Data::TypedVariantMap & c6::CachedTurn::GetProperties() const {
    throw "TODO: reconstruct 0x279e630";
}
// XP2 pending 0x279e580
const Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1, 0> > & c6::CachedTurn::GetAgendas() const {
    throw "TODO: reconstruct 0x279e580";
}
// XP2 pending 0x28134a0
const Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1, 0> > & c6::CachedTurn::GetAgendaVisibilities() const {
    throw "TODO: reconstruct 0x28134a0";
}
// XP2 pending 0x27e2750
void c6::CachedTurn::Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Constants1 * pkData) {
    throw "TODO: reconstruct 0x27e2750";
}
// XP2 pending 0x27e2790
void c6::CachedTurn::Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    throw "TODO: reconstruct 0x27e2790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::CityOperations
// XP2 pending 0x2c7be80
c6::city_operations::CityOperations::CityOperations() {
    throw "TODO: reconstruct 0x2c7be80";
}
// XP2 pending 0x2c7bea0
c6::city_operations::CityOperations::~CityOperations() {
    throw "TODO: reconstruct 0x2c7bea0";
}
// XP2 pending 0x2c7beb0
void * c6::city_operations::CityOperations::QueryInterface(Types::GUID guidInterface) {
    throw "TODO: reconstruct 0x2c7beb0";
}
// XP2 pending 0x2c7bf10
void c6::city_operations::CityOperations::Destroy() {
    throw "TODO: reconstruct 0x2c7bf10";
}
// XP2 pending 0x2c7c140
unsigned int c6::city_operations::CityOperations::IncrementReference() {
    throw "TODO: reconstruct 0x2c7c140";
}
// XP2 pending 0x2c7c150
unsigned int c6::city_operations::CityOperations::DecrementReference() {
    throw "TODO: reconstruct 0x2c7c150";
}
// XP2 pending 0x2c7be60
void c6::city_operations::CityOperations::operator delete(void * p) {
    throw "TODO: reconstruct 0x2c7be60";
}
// XP2 pending 0x2c7be70
void * c6::city_operations::CityOperations::operator new(size_t bytes) {
    throw "TODO: reconstruct 0x2c7be70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CityOperation
// XP2 pending 0x271c970
c6::city_operations::Message::~Message() {
    throw "TODO: reconstruct 0x271c970";
}
// XP2 pending 0x2d21880
c6::city_operations::Message::~Message() {
    throw "TODO: reconstruct 0x2d21880";
}
// XP2 pending 0x2d217b0
void c6::city_operations::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    throw "TODO: reconstruct 0x2d217b0";
}
#endif // XP2 scaffold

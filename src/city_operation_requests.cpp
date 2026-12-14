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
    /* XP2 assembly
    0x27e2300: push   rbp
    0x27e2301: push   r15
    0x27e2303: push   r14
    0x27e2305: push   r13
    0x27e2307: push   r12
    0x27e2309: push   rbx
    0x27e230a: push   rax
    0x27e230b: mov    r12d,esi
    0x27e230e: mov    rbx,rdi
    0x27e2311: call   1e85eb0 <GameCore::Player::Reflection::Constants1::Constants1()@plt>
    0x27e2316: lea    r14,[rbx+0x10]
    0x27e231a: mov    rdi,r14
    0x27e231d: call   1e6c480 <GameCore::Player::Reflection::Variants1::Variants1()@plt>
    0x27e2322: lea    r15,[rbx+0x58]
    0x27e2326: mov    rdi,r15
    0x27e2329: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x27e232e: mov    QWORD PTR [rbx+0xb0],0x0
    0x27e2339: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x27e233e: mov    r13d,eax
    0x27e2341: lea    rdx,[rip+0x733010]        # 2f15358 <typeinfo name for GameCore::Cache::PlayerInfluence::EventStream::Manager+0x38>
    0x27e2348: mov    edi,0x1ac0
    0x27e234d: mov    ecx,0x71
    0x27e2352: mov    r8d,0x33
    0x27e2358: xor    r9d,r9d
    0x27e235b: mov    esi,r13d
    0x27e235e: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x27e2363: mov    rbp,rax
    0x27e2366: mov    rdi,rbp
    0x27e2369: mov    rsi,rbx
    0x27e236c: call   1dffc10 <GameCore::Cache::Player::InstanceValues::InstanceValues(GameCore::Cache::Player::Instance*)@plt>
    0x27e2371: mov    QWORD PTR [rbx+0xb0],rbp
    0x27e2378: mov    BYTE PTR [rbx+0x1c],0x0
    0x27e237c: mov    BYTE PTR [rbx+0x24],0x0
    0x27e2380: mov    BYTE PTR [rbx+0xc],0x0
    0x27e2384: mov    DWORD PTR [rbx+0x4],0xffffffff
    0x27e238b: mov    DWORD PTR [rbx],r12d
    0x27e238e: add    rsp,0x8
    0x27e2392: pop    rbx
    0x27e2393: pop    r12
    0x27e2395: pop    r13
    0x27e2397: pop    r14
    0x27e2399: pop    r15
    0x27e239b: pop    rbp
    0x27e239c: ret
    0x27e239d: mov    rbx,rax
    0x27e23a0: lea    rdx,[rip+0x732fb1]        # 2f15358 <typeinfo name for GameCore::Cache::PlayerInfluence::EventStream::Manager+0x38>
    0x27e23a7: mov    ecx,0x71
    0x27e23ac: mov    r8d,0x33
    0x27e23b2: xor    r9d,r9d
    0x27e23b5: mov    rdi,rbp
    0x27e23b8: mov    esi,r13d
    0x27e23bb: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x27e23c0: jmp    27e23ca
    0x27e23c2: mov    rbx,rax
    0x27e23c5: jmp    27e23d2
    0x27e23c7: mov    rbx,rax
    0x27e23ca: mov    rdi,r15
    0x27e23cd: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27e23d2: mov    rdi,r14
    0x27e23d5: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27e23da: mov    rdi,rbx
    0x27e23dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e2300";
}
// XP2 pending 0x27e23f0
c6::CachedTurn::~CachedTurn() {
    /* XP2 assembly
    0x27e23f0: push   r14
    0x27e23f2: push   rbx
    0x27e23f3: push   rax
    0x27e23f4: mov    rbx,rdi
    0x27e23f7: mov    r14,QWORD PTR [rbx+0xb0]
    0x27e23fe: test   r14,r14
    0x27e2401: je     27e2413
    0x27e2403: mov    rdi,r14
    0x27e2406: call   1e72c00 <GameCore::Cache::Player::InstanceValues::~InstanceValues()@plt>
    0x27e240b: mov    rdi,r14
    0x27e240e: call   1e79f60 <operator delete(void*)@plt>
    0x27e2413: lea    rdi,[rbx+0x58]
    0x27e2417: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x27e241c: add    rbx,0x10
    0x27e2420: mov    rdi,rbx
    0x27e2423: add    rsp,0x8
    0x27e2427: pop    rbx
    0x27e2428: pop    r14
    0x27e242a: jmp    1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    */
    throw "TODO: reconstruct 0x27e23f0";
}
// XP2 pending 0x27e2430
void c6::CachedTurn::Initialize(const GameCore::Player::Instance * pkPlayer, bool bInitializeChildObjects) {
    /* XP2 assembly
    0x27e2430: push   rbp
    0x27e2431: push   r15
    0x27e2433: push   r14
    0x27e2435: push   rbx
    0x27e2436: push   rax
    0x27e2437: mov    r15d,edx
    0x27e243a: mov    r14,rsi
    0x27e243d: mov    rbx,rdi
    0x27e2440: mov    rdi,r14
    0x27e2443: mov    rsi,rbx
    0x27e2446: call   1e88e50 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Constants1*)@plt>
    0x27e244b: lea    rsi,[rbx+0x10]
    0x27e244f: xor    edx,edx
    0x27e2451: mov    rdi,r14
    0x27e2454: call   1f0ffa0 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Variants1*, bool)@plt>
    0x27e2459: test   r15d,r15d
    0x27e245c: je     27e273f
    0x27e2462: lea    rbp,[rbx+0x58]
    0x27e2466: mov    rdi,r14
    0x27e2469: call   1f53670 <GameCore::Player::Instance::GetDynamicProperties() const@plt>
    0x27e246e: xor    edx,edx
    0x27e2470: xor    ecx,ecx
    0x27e2472: mov    rdi,rbp
    0x27e2475: mov    rsi,rax
    0x27e2478: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x27e247d: mov    rdi,rbx
    0x27e2480: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x27e2485: mov    rbp,rax
    0x27e2488: mov    rdi,r14
    0x27e248b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27e2490: mov    edx,0x1
    0x27e2495: mov    rdi,rbp
    0x27e2498: mov    rsi,rax
    0x27e249b: call   1f8f3e0 <GameCore::Cache::Player::Cities::Initialize(GameCore::Player::Cities const*, bool)@plt>
    0x27e24a0: mov    rdi,rbx
    0x27e24a3: call   1e02bd0 <GameCore::Cache::Player::Instance::EditDistricts()@plt>
    0x27e24a8: mov    rbp,rax
    0x27e24ab: mov    rdi,r14
    0x27e24ae: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x27e24b3: mov    edx,0x1
    0x27e24b8: mov    rdi,rbp
    0x27e24bb: mov    rsi,rax
    0x27e24be: call   1e242a0 <GameCore::Cache::Player::Districts::Initialize(GameCore::Player::Districts const*, bool)@plt>
    0x27e24c3: mov    rdi,rbx
    0x27e24c6: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x27e24cb: mov    rbp,rax
    0x27e24ce: mov    rdi,r14
    0x27e24d1: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27e24d6: mov    edx,0x1
    0x27e24db: mov    rdi,rbp
    0x27e24de: mov    rsi,rax
    0x27e24e1: call   1f7dd10 <GameCore::Cache::Player::Units::Initialize(GameCore::Player::Units const*, bool)@plt>
    0x27e24e6: mov    rdi,rbx
    0x27e24e9: call   1ee0940 <GameCore::Cache::Player::Instance::EditTechs()@plt>
    0x27e24ee: mov    rbp,rax
    0x27e24f1: mov    rdi,r14
    0x27e24f4: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x27e24f9: movzx  r15d,r15b
    0x27e24fd: mov    rdi,rbp
    0x27e2500: mov    rsi,rax
    0x27e2503: mov    edx,r15d
    0x27e2506: call   1e84040 <GameCore::Cache::Player::Techs::Initialize(GameCore::Player::Techs const*, bool)@plt>
    0x27e250b: mov    rdi,rbx
    0x27e250e: call   1f557d0 <GameCore::Cache::Player::Instance::EditCulture()@plt>
    0x27e2513: mov    rbp,rax
    0x27e2516: mov    rdi,r14
    0x27e2519: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27e251e: mov    rdi,rbp
    0x27e2521: mov    rsi,rax
    0x27e2524: mov    edx,r15d
    0x27e2527: call   1f263f0 <GameCore::Cache::Player::Culture::Initialize(GameCore::Player::Culture const*, bool)@plt>
    0x27e252c: mov    rdi,rbx
    0x27e252f: call   1e24ec0 <GameCore::Cache::Player::Instance::EditDiplomacy()@plt>
    0x27e2534: mov    rbp,rax
    0x27e2537: mov    rdi,r14
    0x27e253a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27e253f: mov    rdi,rbp
    0x27e2542: mov    rsi,rax
    0x27e2545: mov    edx,r15d
    0x27e2548: call   1e26420 <GameCore::Cache::Player::Diplomacy::Initialize(GameCore::Player::Diplomacy const*, bool)@plt>
    0x27e254d: mov    rdi,rbx
    0x27e2550: call   1f4c200 <GameCore::Cache::Player::Instance::EditDiplomaticAI()@plt>
    0x27e2555: mov    rbp,rax
    0x27e2558: mov    rdi,r14
    0x27e255b: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x27e2560: mov    rdi,rbp
    0x27e2563: mov    rsi,rax
    0x27e2566: mov    edx,r15d
    0x27e2569: call   1e6ad50 <GameCore::Cache::AI::Diplomatic::Initialize(GameCore::AI::Diplomatic const*, bool)@plt>
    0x27e256e: mov    rdi,rbx
    0x27e2571: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e2576: mov    rbp,rax
    0x27e2579: mov    rdi,r14
    0x27e257c: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x27e2581: mov    rdi,rbp
    0x27e2584: mov    rsi,rax
    0x27e2587: mov    edx,r15d
    0x27e258a: call   1f687c0 <GameCore::Cache::AI::GrandStrategic::Initialize(GameCore::AI::GrandStrategic const*, bool)@plt>
    0x27e258f: mov    rdi,rbx
    0x27e2592: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e2597: mov    rbp,rax
    0x27e259a: mov    rdi,r14
    0x27e259d: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x27e25a2: mov    rdi,rbp
    0x27e25a5: mov    rsi,rax
    0x27e25a8: mov    edx,r15d
    0x27e25ab: call   1f30de0 <GameCore::Cache::AI::GrandStrategic::Initialize(GameCore::AI::CultureAi const*, bool)@plt>
    0x27e25b0: mov    rdi,rbx
    0x27e25b3: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e25b8: mov    rbp,rax
    0x27e25bb: mov    rdi,r14
    0x27e25be: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x27e25c3: mov    rdi,rbp
    0x27e25c6: mov    rsi,rax
    0x27e25c9: mov    edx,r15d
    0x27e25cc: call   1ef2720 <GameCore::Cache::AI::GrandStrategic::Initialize(GameCore::AI::Research const*, bool)@plt>
    0x27e25d1: mov    rdi,rbx
    0x27e25d4: call   1f670a0 <GameCore::Cache::Player::Instance::EditReligion()@plt>
    0x27e25d9: mov    rbp,rax
    0x27e25dc: mov    rdi,r14
    0x27e25df: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x27e25e4: mov    rdi,rbp
    0x27e25e7: mov    rsi,rax
    0x27e25ea: mov    edx,r15d
    0x27e25ed: call   1dfeda0 <GameCore::Cache::Player::Religion::Initialize(GameCore::Player::Religion const*, bool)@plt>
    0x27e25f2: mov    rdi,rbx
    0x27e25f5: call   1eba5a0 <GameCore::Cache::Player::Instance::EditResources()@plt>
    0x27e25fa: mov    rbp,rax
    0x27e25fd: mov    rdi,r14
    0x27e2600: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e2605: mov    rdi,rbp
    0x27e2608: mov    rsi,rax
    0x27e260b: mov    edx,r15d
    0x27e260e: call   1ebbd20 <GameCore::Cache::Player::Resources::Initialize(GameCore::Player::Resources const*, bool)@plt>
    0x27e2613: mov    rdi,rbx
    0x27e2616: call   1f42ae0 <GameCore::Cache::Player::Instance::EditTrade()@plt>
    0x27e261b: mov    rbp,rax
    0x27e261e: mov    rdi,r14
    0x27e2621: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x27e2626: mov    rdi,rbp
    0x27e2629: mov    rsi,rax
    0x27e262c: mov    edx,r15d
    0x27e262f: call   1f73dd0 <GameCore::Cache::Player::Trade::Initialize(GameCore::Player::Trade const*, bool)@plt>
    0x27e2634: mov    rdi,rbx
    0x27e2637: call   1fa5f30 <GameCore::Cache::Player::Instance::EditTreasury()@plt>
    0x27e263c: mov    rbp,rax
    0x27e263f: mov    rdi,r14
    0x27e2642: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x27e2647: mov    rdi,rbp
    0x27e264a: mov    rsi,rax
    0x27e264d: mov    edx,r15d
    0x27e2650: call   1f75da0 <GameCore::Cache::Player::Treasury::Initialize(GameCore::Player::Treasury const*, bool)@plt>
    0x27e2655: mov    rdi,rbx
    0x27e2658: call   1e551a0 <GameCore::Cache::Player::Instance::EditWMDs()@plt>
    0x27e265d: mov    rbp,rax
    0x27e2660: mov    rdi,r14
    0x27e2663: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x27e2668: mov    rdi,rbp
    0x27e266b: mov    rsi,rax
    0x27e266e: call   1ee6850 <GameCore::Cache::Player::WMDs::Initialize(GameCore::Player::WMDs const*)@plt>
    0x27e2673: mov    rdi,rbx
    0x27e2676: call   1f5a790 <GameCore::Cache::Player::Instance::EditImprovements()@plt>
    0x27e267b: mov    rbp,rax
    0x27e267e: mov    rdi,r14
    0x27e2681: call   1e3c3a0 <GameCore::Player::Instance::GetImprovements() const@plt>
    0x27e2686: mov    rdi,rbp
    0x27e2689: mov    rsi,rax
    0x27e268c: call   1e552f0 <GameCore::Cache::Player::Improvements::Initialize(GameCore::Player::Improvements const*)@plt>
    0x27e2691: mov    rdi,rbx
    0x27e2694: call   1e58bd0 <GameCore::Cache::Player::Instance::EditStats()@plt>
    0x27e2699: mov    rbp,rax
    0x27e269c: mov    rdi,r14
    0x27e269f: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27e26a4: mov    edx,0x1
    0x27e26a9: mov    rdi,rbp
    0x27e26ac: mov    rsi,rax
    0x27e26af: call   1e788f0 <GameCore::Cache::Player::Stats::Initialize(GameCore::Player::Stats const*, bool)@plt>
    0x27e26b4: mov    rdi,rbx
    0x27e26b7: call   1fa5f70 <GameCore::Cache::Player::Instance::EditGreatPeoplePoints()@plt>
    0x27e26bc: mov    rbp,rax
    0x27e26bf: mov    rdi,r14
    0x27e26c2: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x27e26c7: mov    rdi,rbp
    0x27e26ca: mov    rsi,rax
    0x27e26cd: mov    edx,r15d
    0x27e26d0: call   1f67cd0 <GameCore::Cache::Player::GreatPeoplePoints::Initialize(GameCore::Player::GreatPeoplePoints const*, bool)@plt>
    0x27e26d5: mov    rdi,rbx
    0x27e26d8: call   1f4dad0 <GameCore::Cache::Player::Instance::EditInfluence()@plt>
    0x27e26dd: mov    rbp,rax
    0x27e26e0: mov    rdi,r14
    0x27e26e3: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x27e26e8: mov    rdi,rbp
    0x27e26eb: mov    rsi,rax
    0x27e26ee: mov    edx,r15d
    0x27e26f1: call   1e44760 <GameCore::Cache::Player::Influence::Initialize(GameCore::Player::Influence const*, bool)@plt>
    0x27e26f6: mov    rdi,rbx
    0x27e26f9: call   1f0d900 <GameCore::Cache::Player::Instance::EditInfluenceMap()@plt>
    0x27e26fe: mov    rbp,rax
    0x27e2701: mov    rdi,r14
    0x27e2704: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x27e2709: mov    rdi,rbp
    0x27e270c: mov    rsi,rax
    0x27e270f: call   1f61be0 <GameCore::Cache::AI::InfluenceMap::Initialize(GameCore::AI::InfluenceMap const*)@plt>
    0x27e2714: mov    rdi,rbx
    0x27e2717: call   1f4bdd0 <GameCore::Cache::Player::Instance::EditGovernors()@plt>
    0x27e271c: mov    rbx,rax
    0x27e271f: mov    rdi,r14
    0x27e2722: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x27e2727: mov    rdi,rbx
    0x27e272a: mov    rsi,rax
    0x27e272d: mov    edx,r15d
    0x27e2730: add    rsp,0x8
    0x27e2734: pop    rbx
    0x27e2735: pop    r14
    0x27e2737: pop    r15
    0x27e2739: pop    rbp
    0x27e273a: jmp    1f03960 <GameCore::Cache::Player::Governors::Initialize(GameCore::Player::Governors const*, bool)@plt>
    0x27e273f: add    rsp,0x8
    0x27e2743: pop    rbx
    0x27e2744: pop    r14
    0x27e2746: pop    r15
    0x27e2748: pop    rbp
    0x27e2749: ret
    */
    throw "TODO: reconstruct 0x27e2430";
}
// XP2 pending 0x27e2a00
void c6::CachedTurn::Uninitialize() {
    /* XP2 assembly
    0x27e2a00: push   rbx
    0x27e2a01: mov    rbx,rdi
    0x27e2a04: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x27e2a09: mov    rdi,rax
    0x27e2a0c: call   1ed8070 <GameCore::Cache::Player::Cities::Uninitialize()@plt>
    0x27e2a11: mov    rdi,rbx
    0x27e2a14: call   1e02bd0 <GameCore::Cache::Player::Instance::EditDistricts()@plt>
    0x27e2a19: mov    rdi,rax
    0x27e2a1c: call   1e32ad0 <GameCore::Cache::Player::Districts::Uninitialize()@plt>
    0x27e2a21: mov    rdi,rbx
    0x27e2a24: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x27e2a29: mov    rdi,rax
    0x27e2a2c: call   1f4d800 <GameCore::Cache::Player::Units::Uninitialize()@plt>
    0x27e2a31: mov    rdi,rbx
    0x27e2a34: call   1ee0940 <GameCore::Cache::Player::Instance::EditTechs()@plt>
    0x27e2a39: mov    rdi,rax
    0x27e2a3c: call   1f7f100 <GameCore::Cache::Player::Techs::Uninitialize()@plt>
    0x27e2a41: mov    rdi,rbx
    0x27e2a44: call   1f557d0 <GameCore::Cache::Player::Instance::EditCulture()@plt>
    0x27e2a49: mov    rdi,rax
    0x27e2a4c: call   1f55de0 <GameCore::Cache::Player::Culture::Uninitialize()@plt>
    0x27e2a51: mov    rdi,rbx
    0x27e2a54: call   1e24ec0 <GameCore::Cache::Player::Instance::EditDiplomacy()@plt>
    0x27e2a59: mov    rdi,rax
    0x27e2a5c: call   1e21100 <GameCore::Cache::Player::Diplomacy::Uninitialize()@plt>
    0x27e2a61: mov    rdi,rbx
    0x27e2a64: call   1f4c200 <GameCore::Cache::Player::Instance::EditDiplomaticAI()@plt>
    0x27e2a69: mov    rdi,rax
    0x27e2a6c: call   1f48db0 <GameCore::Cache::AI::Diplomatic::Uninitialize()@plt>
    0x27e2a71: mov    rdi,rbx
    0x27e2a74: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e2a79: mov    rdi,rax
    0x27e2a7c: call   1f9de30 <GameCore::Cache::AI::GrandStrategic::Uninitialize()@plt>
    0x27e2a81: mov    rdi,rbx
    0x27e2a84: call   1f670a0 <GameCore::Cache::Player::Instance::EditReligion()@plt>
    0x27e2a89: mov    rdi,rax
    0x27e2a8c: call   1f0cc30 <GameCore::Cache::Player::Religion::Uninitialize()@plt>
    0x27e2a91: mov    rdi,rbx
    0x27e2a94: call   1eba5a0 <GameCore::Cache::Player::Instance::EditResources()@plt>
    0x27e2a99: mov    rdi,rax
    0x27e2a9c: call   1f65ef0 <GameCore::Cache::Player::Resources::Uninitialize()@plt>
    0x27e2aa1: mov    rdi,rbx
    0x27e2aa4: call   1f42ae0 <GameCore::Cache::Player::Instance::EditTrade()@plt>
    0x27e2aa9: mov    rdi,rax
    0x27e2aac: call   1e43010 <GameCore::Cache::Player::Trade::Uninitialize()@plt>
    0x27e2ab1: mov    rdi,rbx
    0x27e2ab4: call   1fa5f30 <GameCore::Cache::Player::Instance::EditTreasury()@plt>
    0x27e2ab9: mov    rdi,rax
    0x27e2abc: call   1ef5490 <GameCore::Cache::Player::Treasury::Uninitialize()@plt>
    0x27e2ac1: mov    rdi,rbx
    0x27e2ac4: call   1e551a0 <GameCore::Cache::Player::Instance::EditWMDs()@plt>
    0x27e2ac9: mov    rdi,rax
    0x27e2acc: call   1f020d0 <GameCore::Cache::Player::WMDs::Uninitialize()@plt>
    0x27e2ad1: mov    rdi,rbx
    0x27e2ad4: call   1f5a790 <GameCore::Cache::Player::Instance::EditImprovements()@plt>
    0x27e2ad9: mov    rdi,rax
    0x27e2adc: call   1ece7c0 <GameCore::Cache::Player::Improvements::Uninitialize()@plt>
    0x27e2ae1: mov    rdi,rbx
    0x27e2ae4: call   1e58bd0 <GameCore::Cache::Player::Instance::EditStats()@plt>
    0x27e2ae9: mov    rdi,rax
    0x27e2aec: call   1f8afc0 <GameCore::Cache::Player::Stats::Uninitialize()@plt>
    0x27e2af1: mov    rdi,rbx
    0x27e2af4: call   1fa5f70 <GameCore::Cache::Player::Instance::EditGreatPeoplePoints()@plt>
    0x27e2af9: mov    rdi,rax
    0x27e2afc: call   1f432f0 <GameCore::Cache::Player::GreatPeoplePoints::Uninitialize()@plt>
    0x27e2b01: mov    rdi,rbx
    0x27e2b04: call   1f4dad0 <GameCore::Cache::Player::Instance::EditInfluence()@plt>
    0x27e2b09: mov    rdi,rax
    0x27e2b0c: call   1f38330 <GameCore::Cache::Player::Influence::Uninitialize()@plt>
    0x27e2b11: mov    rdi,rbx
    0x27e2b14: call   1f0d900 <GameCore::Cache::Player::Instance::EditInfluenceMap()@plt>
    0x27e2b19: mov    rdi,rax
    0x27e2b1c: call   1e68f90 <GameCore::Cache::AI::InfluenceMap::Uninitialize()@plt>
    0x27e2b21: mov    rdi,rbx
    0x27e2b24: call   1f4bdd0 <GameCore::Cache::Player::Instance::EditGovernors()@plt>
    0x27e2b29: mov    rdi,rax
    0x27e2b2c: pop    rbx
    0x27e2b2d: jmp    1e93320 <GameCore::Cache::Player::Governors::Uninitialize()@plt>
    */
    throw "TODO: reconstruct 0x27e2a00";
}
// XP2 pending 0x27e2b50
void c6::CachedTurn::Update(const GameCore::Player::Instance * pkPlayer, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27e2b50: push   rbp
    0x27e2b51: push   r15
    0x27e2b53: push   r14
    0x27e2b55: push   r12
    0x27e2b57: push   rbx
    0x27e2b58: sub    rsp,0x50
    0x27e2b5c: mov    r15d,ecx
    0x27e2b5f: mov    ebp,edx
    0x27e2b61: mov    rbx,rsi
    0x27e2b64: mov    r14,rdi
    0x27e2b67: test   r15d,r15d
    0x27e2b6a: je     27e2b90
    0x27e2b6c: lea    r12,[rsp+0x8]
    0x27e2b71: mov    rdi,r12
    0x27e2b74: call   1e6c480 <GameCore::Player::Reflection::Variants1::Variants1()@plt>
    0x27e2b79: xor    edx,edx
    0x27e2b7b: mov    rdi,rbx
    0x27e2b7e: mov    rsi,r12
    0x27e2b81: call   1f0ffa0 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Variants1*, bool)@plt>
    0x27e2b86: lea    rdi,[rsp+0x8]
    0x27e2b8b: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27e2b90: lea    rsi,[r14+0x10]
    0x27e2b94: xor    edx,edx
    0x27e2b96: mov    rdi,rbx
    0x27e2b99: call   1f0ffa0 <GameCore::Cache::Player::Instance::Fill(GameCore::Player::Instance const*, GameCore::Player::Reflection::Variants1*, bool)@plt>
    0x27e2b9e: test   bpl,bpl
    0x27e2ba1: je     27e2ed3
    0x27e2ba7: lea    rbp,[r14+0x58]
    0x27e2bab: mov    rdi,rbx
    0x27e2bae: call   1f53670 <GameCore::Player::Instance::GetDynamicProperties() const@plt>
    0x27e2bb3: xor    edx,edx
    0x27e2bb5: xor    ecx,ecx
    0x27e2bb7: mov    rdi,rbp
    0x27e2bba: mov    rsi,rax
    0x27e2bbd: call   1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    0x27e2bc2: mov    rdi,r14
    0x27e2bc5: call   1e3e210 <GameCore::Cache::Player::Instance::EditCities()@plt>
    0x27e2bca: mov    rbp,rax
    0x27e2bcd: mov    rdi,rbx
    0x27e2bd0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x27e2bd5: movzx  r15d,r15b
    0x27e2bd9: mov    edx,0x1
    0x27e2bde: mov    rdi,rbp
    0x27e2be1: mov    rsi,rax
    0x27e2be4: mov    ecx,r15d
    0x27e2be7: call   1e27cc0 <GameCore::Cache::Player::Cities::Update(GameCore::Player::Cities const*, bool, bool)@plt>
    0x27e2bec: mov    rdi,r14
    0x27e2bef: call   1e02bd0 <GameCore::Cache::Player::Instance::EditDistricts()@plt>
    0x27e2bf4: mov    rbp,rax
    0x27e2bf7: mov    rdi,rbx
    0x27e2bfa: call   1e16f80 <GameCore::Player::Instance::GetDistricts() const@plt>
    0x27e2bff: mov    edx,0x1
    0x27e2c04: mov    rdi,rbp
    0x27e2c07: mov    rsi,rax
    0x27e2c0a: mov    ecx,r15d
    0x27e2c0d: call   1e8a150 <GameCore::Cache::Player::Districts::Update(GameCore::Player::Districts const*, bool, bool)@plt>
    0x27e2c12: mov    rdi,r14
    0x27e2c15: call   1ead6d0 <GameCore::Cache::Player::Instance::EditUnits()@plt>
    0x27e2c1a: mov    rbp,rax
    0x27e2c1d: mov    rdi,rbx
    0x27e2c20: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x27e2c25: mov    edx,0x1
    0x27e2c2a: mov    rdi,rbp
    0x27e2c2d: mov    rsi,rax
    0x27e2c30: mov    ecx,r15d
    0x27e2c33: call   1fa4dd0 <GameCore::Cache::Player::Units::Update(GameCore::Player::Units const*, bool, bool)@plt>
    0x27e2c38: mov    rdi,r14
    0x27e2c3b: call   1ee0940 <GameCore::Cache::Player::Instance::EditTechs()@plt>
    0x27e2c40: mov    rbp,rax
    0x27e2c43: mov    rdi,rbx
    0x27e2c46: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x27e2c4b: mov    edx,0x1
    0x27e2c50: mov    rdi,rbp
    0x27e2c53: mov    rsi,rax
    0x27e2c56: mov    ecx,r15d
    0x27e2c59: call   1e26f30 <GameCore::Cache::Player::Techs::Update(GameCore::Player::Techs const*, bool, bool)@plt>
    0x27e2c5e: mov    rdi,r14
    0x27e2c61: call   1f557d0 <GameCore::Cache::Player::Instance::EditCulture()@plt>
    0x27e2c66: mov    rbp,rax
    0x27e2c69: mov    rdi,rbx
    0x27e2c6c: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x27e2c71: mov    edx,0x1
    0x27e2c76: mov    rdi,rbp
    0x27e2c79: mov    rsi,rax
    0x27e2c7c: mov    ecx,r15d
    0x27e2c7f: call   1fa3c50 <GameCore::Cache::Player::Culture::Update(GameCore::Player::Culture const*, bool, bool)@plt>
    0x27e2c84: mov    rdi,r14
    0x27e2c87: call   1e24ec0 <GameCore::Cache::Player::Instance::EditDiplomacy()@plt>
    0x27e2c8c: mov    rbp,rax
    0x27e2c8f: mov    rdi,rbx
    0x27e2c92: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x27e2c97: mov    edx,0x1
    0x27e2c9c: mov    rdi,rbp
    0x27e2c9f: mov    rsi,rax
    0x27e2ca2: mov    ecx,r15d
    0x27e2ca5: call   1ebb7a0 <GameCore::Cache::Player::Diplomacy::Update(GameCore::Player::Diplomacy const*, bool, bool)@plt>
    0x27e2caa: mov    rdi,r14
    0x27e2cad: call   1f4c200 <GameCore::Cache::Player::Instance::EditDiplomaticAI()@plt>
    0x27e2cb2: mov    rbp,rax
    0x27e2cb5: mov    rdi,rbx
    0x27e2cb8: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x27e2cbd: mov    edx,0x1
    0x27e2cc2: mov    rdi,rbp
    0x27e2cc5: mov    rsi,rax
    0x27e2cc8: call   1f8db40 <GameCore::Cache::AI::Diplomatic::Update(GameCore::AI::Diplomatic const*, bool)@plt>
    0x27e2ccd: mov    rdi,r14
    0x27e2cd0: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e2cd5: mov    rbp,rax
    0x27e2cd8: mov    rdi,rbx
    0x27e2cdb: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x27e2ce0: mov    edx,0x1
    0x27e2ce5: mov    rdi,rbp
    0x27e2ce8: mov    rsi,rax
    0x27e2ceb: call   1f7cc70 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::AI::GrandStrategic const*, bool)@plt>
    0x27e2cf0: mov    rdi,r14
    0x27e2cf3: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e2cf8: mov    rbp,rax
    0x27e2cfb: mov    rdi,rbx
    0x27e2cfe: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x27e2d03: mov    edx,0x1
    0x27e2d08: mov    rdi,rbp
    0x27e2d0b: mov    rsi,rax
    0x27e2d0e: call   1f10780 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::AI::CultureAi const*, bool)@plt>
    0x27e2d13: mov    rdi,r14
    0x27e2d16: call   1f7a9b0 <GameCore::Cache::Player::Instance::EditGrandStrategicAI()@plt>
    0x27e2d1b: mov    rbp,rax
    0x27e2d1e: mov    rdi,rbx
    0x27e2d21: call   1efb6e0 <GameCore::Player::Instance::GetResearchAI() const@plt>
    0x27e2d26: mov    edx,0x1
    0x27e2d2b: mov    rdi,rbp
    0x27e2d2e: mov    rsi,rax
    0x27e2d31: call   1e8a3c0 <GameCore::Cache::AI::GrandStrategic::Update(GameCore::AI::Research const*, bool)@plt>
    0x27e2d36: mov    rdi,r14
    0x27e2d39: call   1f670a0 <GameCore::Cache::Player::Instance::EditReligion()@plt>
    0x27e2d3e: mov    rbp,rax
    0x27e2d41: mov    rdi,rbx
    0x27e2d44: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x27e2d49: mov    edx,0x1
    0x27e2d4e: mov    rdi,rbp
    0x27e2d51: mov    rsi,rax
    0x27e2d54: mov    ecx,r15d
    0x27e2d57: call   1e7a1f0 <GameCore::Cache::Player::Religion::Update(GameCore::Player::Religion const*, bool, bool)@plt>
    0x27e2d5c: mov    rdi,r14
    0x27e2d5f: call   1eba5a0 <GameCore::Cache::Player::Instance::EditResources()@plt>
    0x27e2d64: mov    rbp,rax
    0x27e2d67: mov    rdi,rbx
    0x27e2d6a: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x27e2d6f: mov    edx,0x1
    0x27e2d74: mov    rdi,rbp
    0x27e2d77: mov    rsi,rax
    0x27e2d7a: mov    ecx,r15d
    0x27e2d7d: call   1f32a80 <GameCore::Cache::Player::Resources::Update(GameCore::Player::Resources const*, bool, bool)@plt>
    0x27e2d82: mov    rdi,r14
    0x27e2d85: call   1f42ae0 <GameCore::Cache::Player::Instance::EditTrade()@plt>
    0x27e2d8a: mov    rbp,rax
    0x27e2d8d: mov    rdi,rbx
    0x27e2d90: call   1f6db60 <GameCore::Player::Instance::GetTrade() const@plt>
    0x27e2d95: mov    edx,0x1
    0x27e2d9a: mov    rdi,rbp
    0x27e2d9d: mov    rsi,rax
    0x27e2da0: mov    ecx,r15d
    0x27e2da3: call   1e27210 <GameCore::Cache::Player::Trade::Update(GameCore::Player::Trade const*, bool, bool)@plt>
    0x27e2da8: mov    rdi,r14
    0x27e2dab: call   1fa5f30 <GameCore::Cache::Player::Instance::EditTreasury()@plt>
    0x27e2db0: mov    rbp,rax
    0x27e2db3: mov    rdi,rbx
    0x27e2db6: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x27e2dbb: mov    edx,0x1
    0x27e2dc0: mov    rdi,rbp
    0x27e2dc3: mov    rsi,rax
    0x27e2dc6: mov    ecx,r15d
    0x27e2dc9: call   1e95fe0 <GameCore::Cache::Player::Treasury::Update(GameCore::Player::Treasury const*, bool, bool)@plt>
    0x27e2dce: mov    rdi,r14
    0x27e2dd1: call   1e551a0 <GameCore::Cache::Player::Instance::EditWMDs()@plt>
    0x27e2dd6: mov    rbp,rax
    0x27e2dd9: mov    rdi,rbx
    0x27e2ddc: call   1f63ed0 <GameCore::Player::Instance::GetWMDs() const@plt>
    0x27e2de1: mov    edx,0x1
    0x27e2de6: mov    rdi,rbp
    0x27e2de9: mov    rsi,rax
    0x27e2dec: mov    ecx,r15d
    0x27e2def: call   1e02a00 <GameCore::Cache::Player::WMDs::Update(GameCore::Player::WMDs const*, bool, bool)@plt>
    0x27e2df4: mov    rdi,r14
    0x27e2df7: call   1f5a790 <GameCore::Cache::Player::Instance::EditImprovements()@plt>
    0x27e2dfc: mov    rbp,rax
    0x27e2dff: mov    rdi,rbx
    0x27e2e02: call   1e3c3a0 <GameCore::Player::Instance::GetImprovements() const@plt>
    0x27e2e07: mov    edx,0x1
    0x27e2e0c: mov    rdi,rbp
    0x27e2e0f: mov    rsi,rax
    0x27e2e12: mov    ecx,r15d
    0x27e2e15: call   1e87c20 <GameCore::Cache::Player::Improvements::Update(GameCore::Player::Improvements const*, bool, bool)@plt>
    0x27e2e1a: mov    rdi,r14
    0x27e2e1d: call   1e58bd0 <GameCore::Cache::Player::Instance::EditStats()@plt>
    0x27e2e22: mov    rbp,rax
    0x27e2e25: mov    rdi,rbx
    0x27e2e28: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x27e2e2d: mov    edx,0x1
    0x27e2e32: mov    rdi,rbp
    0x27e2e35: mov    rsi,rax
    0x27e2e38: mov    ecx,r15d
    0x27e2e3b: call   1f25690 <GameCore::Cache::Player::Stats::Update(GameCore::Player::Stats const*, bool, bool)@plt>
    0x27e2e40: mov    rdi,r14
    0x27e2e43: call   1fa5f70 <GameCore::Cache::Player::Instance::EditGreatPeoplePoints()@plt>
    0x27e2e48: mov    rbp,rax
    0x27e2e4b: mov    rdi,rbx
    0x27e2e4e: call   1f7fe50 <GameCore::Player::Instance::GetGreatPeoplePoints() const@plt>
    0x27e2e53: mov    edx,0x1
    0x27e2e58: mov    rdi,rbp
    0x27e2e5b: mov    rsi,rax
    0x27e2e5e: mov    ecx,r15d
    0x27e2e61: call   1f0fc80 <GameCore::Cache::Player::GreatPeoplePoints::Update(GameCore::Player::GreatPeoplePoints const*, bool, bool)@plt>
    0x27e2e66: mov    rdi,r14
    0x27e2e69: call   1f4dad0 <GameCore::Cache::Player::Instance::EditInfluence()@plt>
    0x27e2e6e: mov    rbp,rax
    0x27e2e71: mov    rdi,rbx
    0x27e2e74: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x27e2e79: mov    edx,0x1
    0x27e2e7e: mov    rdi,rbp
    0x27e2e81: mov    rsi,rax
    0x27e2e84: mov    ecx,r15d
    0x27e2e87: call   1f7a020 <GameCore::Cache::Player::Influence::Update(GameCore::Player::Influence const*, bool, bool)@plt>
    0x27e2e8c: mov    rdi,r14
    0x27e2e8f: call   1f0d900 <GameCore::Cache::Player::Instance::EditInfluenceMap()@plt>
    0x27e2e94: mov    rbp,rax
    0x27e2e97: mov    rdi,rbx
    0x27e2e9a: call   1ee6be0 <GameCore::Player::Instance::GetInfluenceMap() const@plt>
    0x27e2e9f: mov    rdi,rbp
    0x27e2ea2: mov    rsi,rax
    0x27e2ea5: mov    edx,r15d
    0x27e2ea8: call   1e58180 <GameCore::Cache::AI::InfluenceMap::Update(GameCore::AI::InfluenceMap const*, bool)@plt>
    0x27e2ead: mov    rdi,r14
    0x27e2eb0: call   1f4bdd0 <GameCore::Cache::Player::Instance::EditGovernors()@plt>
    0x27e2eb5: mov    rbp,rax
    0x27e2eb8: mov    rdi,rbx
    0x27e2ebb: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x27e2ec0: mov    edx,0x1
    0x27e2ec5: mov    rdi,rbp
    0x27e2ec8: mov    rsi,rax
    0x27e2ecb: mov    ecx,r15d
    0x27e2ece: call   1f61830 <GameCore::Cache::Player::Governors::Update(GameCore::Player::Governors const*, bool, bool)@plt>
    0x27e2ed3: add    rsp,0x50
    0x27e2ed7: pop    rbx
    0x27e2ed8: pop    r12
    0x27e2eda: pop    r14
    0x27e2edc: pop    r15
    0x27e2ede: pop    rbp
    0x27e2edf: ret
    0x27e2ee0: mov    rbx,rax
    0x27e2ee3: lea    rdi,[rsp+0x8]
    0x27e2ee8: call   1e582d0 <GameCore::Player::Reflection::Variants1::~Variants1()@plt>
    0x27e2eed: mov    rdi,rbx
    0x27e2ef0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e2b50";
}
// XP2 pending 0x27e2f00
void c6::CachedTurn::Update(const GameCore::Cache::Player::EventStream::PlayerEntry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27e2f00: push   r14
    0x27e2f02: push   rbx
    0x27e2f03: push   rax
    0x27e2f04: mov    r14,rsi
    0x27e2f07: mov    rbx,rdi
    0x27e2f0a: lea    rsi,[r14+0x8]
    0x27e2f0e: lea    rdi,[rbx+0x10]
    0x27e2f12: call   1eb3440 <GameCore::Player::Reflection::Variants1::operator=(GameCore::Player::Reflection::Variants1 const&)@plt>
    0x27e2f17: add    rbx,0x58
    0x27e2f1b: add    r14,0x50
    0x27e2f1f: xor    edx,edx
    0x27e2f21: xor    ecx,ecx
    0x27e2f23: mov    rdi,rbx
    0x27e2f26: mov    rsi,r14
    0x27e2f29: add    rsp,0x8
    0x27e2f2d: pop    rbx
    0x27e2f2e: pop    r14
    0x27e2f30: jmp    1e73580 <Data::TypedVariantMap::Copy(Data::TypedVariantMap const&, Types::ArrayMap<unsigned int, bool, 128u, 1u, 0u, Platform::StaticHeapAllocator> const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x27e2f00";
}
// XP2 pending 0x27e2b40
bool c6::CachedTurn::IsInitialized() const {
    /* XP2 assembly
    0x27e2b40: cmp    DWORD PTR [rdi],0x0
    0x27e2b43: setns  al
    0x27e2b46: ret
    */
    throw "TODO: reconstruct 0x27e2b40";
}
// XP2 pending 0x27063a0
GameCore::PlayerTypes c6::CachedTurn::GetID() const {
    /* XP2 assembly
    0x27063a0: mov    eax,DWORD PTR [rdi]
    0x27063a2: ret
    */
    throw "TODO: reconstruct 0x27063a0";
}
// XP2 pending 0x279b930
GameCore::Cache::Player::PlayerID c6::CachedTurn::GetComponentID() const {
    /* XP2 assembly
    0x279b930: push   rbx
    0x279b931: mov    rbx,rdi
    0x279b934: mov    esi,DWORD PTR [rsi]
    0x279b936: xor    edx,edx
    0x279b938: mov    ecx,0x12
    0x279b93d: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x279b942: mov    rax,rbx
    0x279b945: pop    rbx
    0x279b946: ret
    */
    throw "TODO: reconstruct 0x279b930";
}
// XP2 pending 0x279b5a0
GameCore::TeamTypes c6::CachedTurn::GetTeam() const {
    /* XP2 assembly
    0x279b5a0: mov    eax,DWORD PTR [rdi+0x4]
    0x279b5a3: ret
    */
    throw "TODO: reconstruct 0x279b5a0";
}
// XP2 pending 0x27796d0
bool c6::CachedTurn::IsAlive() const {
    /* XP2 assembly
    0x27796d0: mov    al,BYTE PTR [rdi+0x1c]
    0x27796d3: ret
    */
    throw "TODO: reconstruct 0x27796d0";
}
// XP2 pending 0x2706370
bool c6::CachedTurn::WasEverAlive() const {
    /* XP2 assembly
    0x2706370: mov    al,BYTE PTR [rdi+0xc]
    0x2706373: ret
    */
    throw "TODO: reconstruct 0x2706370";
}
// XP2 pending 0x278a410
bool c6::CachedTurn::IsHuman() const {
    /* XP2 assembly
    0x278a410: mov    al,BYTE PTR [rdi+0x24]
    0x278a413: ret
    */
    throw "TODO: reconstruct 0x278a410";
}
// XP2 pending 0x279b980
bool c6::CachedTurn::IsAI() const {
    /* XP2 assembly
    0x279b980: push   rbx
    0x279b981: mov    rbx,rdi
    0x279b984: call   1f6b0a0 <GameCore::Cache::Player::Instance::WasEverAlive() const@plt>
    0x279b989: test   al,al
    0x279b98b: je     279b999
    0x279b98d: mov    rdi,rbx
    0x279b990: call   1f6d1d0 <GameCore::Cache::Player::Instance::IsHuman() const@plt>
    0x279b995: xor    al,0x1
    0x279b997: jmp    279b99b
    0x279b999: xor    eax,eax
    0x279b99b: pop    rbx
    0x279b99c: ret
    */
    throw "TODO: reconstruct 0x279b980";
}
// XP2 pending 0x27e2f40
bool c6::CachedTurn::IsBarbarian() const {
    /* XP2 assembly
    0x27e2f40: push   rbx
    0x27e2f41: mov    rbx,rdi
    0x27e2f44: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e2f49: mov    esi,DWORD PTR [rbx]
    0x27e2f4b: mov    rdi,rax
    0x27e2f4e: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e2f53: test   al,al
    0x27e2f55: je     27e2f6f
    0x27e2f57: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e2f5c: mov    esi,DWORD PTR [rbx]
    0x27e2f5e: mov    rdi,rax
    0x27e2f61: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e2f66: mov    rdi,rax
    0x27e2f69: pop    rbx
    0x27e2f6a: jmp    1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x27e2f6f: xor    eax,eax
    0x27e2f71: pop    rbx
    0x27e2f72: ret
    */
    throw "TODO: reconstruct 0x27e2f40";
}
// XP2 pending 0x280edf0
bool c6::CachedTurn::IsFreeCities() const {
    /* XP2 assembly
    0x280edf0: mov    al,BYTE PTR [rdi+0x1f]
    0x280edf3: ret
    */
    throw "TODO: reconstruct 0x280edf0";
}
// XP2 pending 0x278a400
bool c6::CachedTurn::IsMajor() const {
    /* XP2 assembly
    0x278a400: mov    al,BYTE PTR [rdi+0x1d]
    0x278a403: ret
    */
    throw "TODO: reconstruct 0x278a400";
}
// XP2 pending 0x279b970
bool c6::CachedTurn::IsMinor() const {
    /* XP2 assembly
    0x279b970: mov    al,BYTE PTR [rdi+0x1e]
    0x279b973: ret
    */
    throw "TODO: reconstruct 0x279b970";
}
// XP2 pending 0x27e3220
bool c6::CachedTurn::IsTurnActiveComplete() const {
    /* XP2 assembly
    0x27e3220: push   rbx
    0x27e3221: mov    rbx,rdi
    0x27e3224: call   1ee11f0 <GameCore::Cache::Player::Instance::IsTurnActive() const@plt>
    0x27e3229: test   al,al
    0x27e322b: je     27e3258
    0x27e322d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e3232: mov    esi,DWORD PTR [rbx]
    0x27e3234: mov    rdi,rax
    0x27e3237: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e323c: test   al,al
    0x27e323e: je     27e3258
    0x27e3240: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e3245: mov    esi,DWORD PTR [rbx]
    0x27e3247: mov    rdi,rax
    0x27e324a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e324f: mov    rdi,rax
    0x27e3252: pop    rbx
    0x27e3253: jmp    1e8b030 <GameCore::Player::Instance::IsTurnActiveComplete() const@plt>
    0x27e3258: xor    eax,eax
    0x27e325a: pop    rbx
    0x27e325b: ret
    */
    throw "TODO: reconstruct 0x27e3220";
}
// XP2 pending 0x2c8d250
bool c6::CachedTurn::NeedsTurnActiveUpdate() const {
    /* XP2 assembly
    0x2c8d250: mov    al,BYTE PTR [rdi+0x21]
    0x2c8d253: ret
    */
    throw "TODO: reconstruct 0x2c8d250";
}
// XP2 pending 0x2c8d240
bool c6::CachedTurn::IsSimultaneousTurns() const {
    /* XP2 assembly
    0x2c8d240: mov    al,BYTE PTR [rdi+0x23]
    0x2c8d243: ret
    */
    throw "TODO: reconstruct 0x2c8d240";
}
// XP2 pending 0x279b950
int c6::CachedTurn::GetScore() const {
    /* XP2 assembly
    0x279b950: mov    eax,DWORD PTR [rdi+0x10]
    0x279b953: ret
    */
    throw "TODO: reconstruct 0x279b950";
}
// XP2 pending 0x27e2fe0
int c6::CachedTurn::GetCategoryScore(int eCategory) const {
    /* XP2 assembly
    0x27e2fe0: push   rbp
    0x27e2fe1: push   rbx
    0x27e2fe2: push   rax
    0x27e2fe3: mov    ebp,esi
    0x27e2fe5: mov    rbx,rdi
    0x27e2fe8: call   1f46910 <GameCore::Definitions::GetScoringCategoryDefinitions()@plt>
    0x27e2fed: mov    rdi,rax
    0x27e2ff0: mov    esi,ebp
    0x27e2ff2: call   1ee63d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::ScoringCategory>::At(unsigned int) const@plt>
    0x27e2ff7: mov    QWORD PTR [rsp],rax
    0x27e2ffb: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e3000: mov    esi,DWORD PTR [rbx]
    0x27e3002: mov    rdi,rax
    0x27e3005: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e300a: mov    ecx,eax
    0x27e300c: xor    eax,eax
    0x27e300e: test   cl,cl
    0x27e3010: je     27e3034
    0x27e3012: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e3017: mov    esi,DWORD PTR [rbx]
    0x27e3019: mov    rdi,rax
    0x27e301c: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e3021: mov    rdi,rax
    0x27e3024: call   1e9fc90 <GameCore::Player::Instance::GetScoring() const@plt>
    0x27e3029: mov    rsi,rsp
    0x27e302c: mov    rdi,rax
    0x27e302f: call   1e2dea0 <GameCore::Player::Scoring::GetCategoryScore(GameCore::Definition::ScoringCategory const* const&) const@plt>
    0x27e3034: add    rsp,0x8
    0x27e3038: pop    rbx
    0x27e3039: pop    rbp
    0x27e303a: ret
    */
    throw "TODO: reconstruct 0x27e2fe0";
}
// XP2 pending 0x27e3040
GameCore::FixedPoint c6::CachedTurn::GetCivilianLoyalty() const {
    /* XP2 assembly
    0x27e3040: push   r14
    0x27e3042: push   rbx
    0x27e3043: push   rax
    0x27e3044: mov    rbx,rsi
    0x27e3047: mov    r14,rdi
    0x27e304a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e304f: mov    esi,DWORD PTR [rbx]
    0x27e3051: mov    rdi,rax
    0x27e3054: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e3059: test   al,al
    0x27e305b: je     27e3081
    0x27e305d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e3062: mov    esi,DWORD PTR [rbx]
    0x27e3064: mov    rdi,rax
    0x27e3067: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e306c: mov    rdi,rax
    0x27e306f: call   1f29d10 <GameCore::Player::Instance::GetCulturalIdentity() const@plt>
    0x27e3074: mov    rdi,r14
    0x27e3077: mov    rsi,rax
    0x27e307a: call   1f35160 <GameCore::Player::CulturalIdentity::GetCivWideLoyaltyPerCivilian() const@plt>
    0x27e307f: jmp    27e308b
    0x27e3081: xor    esi,esi
    0x27e3083: mov    rdi,r14
    0x27e3086: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e308b: mov    rax,r14
    0x27e308e: add    rsp,0x8
    0x27e3092: pop    rbx
    0x27e3093: pop    r14
    0x27e3095: ret
    */
    throw "TODO: reconstruct 0x27e3040";
}
// XP2 pending 0x27e30a0
int c6::CachedTurn::GetFavor() const {
    /* XP2 assembly
    0x27e30a0: push   rbx
    0x27e30a1: mov    rbx,rdi
    0x27e30a4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e30a9: mov    esi,DWORD PTR [rbx]
    0x27e30ab: mov    rdi,rax
    0x27e30ae: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e30b3: test   al,al
    0x27e30b5: je     27e30c7
    0x27e30b7: mov    edi,DWORD PTR [rbx]
    0x27e30b9: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x27e30be: mov    rdi,rax
    0x27e30c1: pop    rbx
    0x27e30c2: jmp    1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x27e30c7: xor    eax,eax
    0x27e30c9: pop    rbx
    0x27e30ca: ret
    */
    throw "TODO: reconstruct 0x27e30a0";
}
// XP2 pending 0x27e30d0
GameCore::FixedPoint c6::CachedTurn::GetFavorPerTurn() const {
    /* XP2 assembly
    0x27e30d0: push   r14
    0x27e30d2: push   rbx
    0x27e30d3: sub    rsp,0x68
    0x27e30d7: mov    rbx,rsi
    0x27e30da: mov    r14,rdi
    0x27e30dd: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e30e2: mov    esi,DWORD PTR [rbx]
    0x27e30e4: mov    rdi,rax
    0x27e30e7: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e30ec: test   al,al
    0x27e30ee: je     27e3120
    0x27e30f0: mov    edi,DWORD PTR [rbx]
    0x27e30f2: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x27e30f7: lea    rbx,[rsp+0x8]
    0x27e30fc: xor    edx,edx
    0x27e30fe: mov    rdi,rbx
    0x27e3101: mov    rsi,rax
    0x27e3104: call   1e14ff0 <GameCore::Player::Congress::GetDiplomaticFavorPerTurn(bool) const@plt>
    0x27e3109: mov    rdi,r14
    0x27e310c: mov    rsi,rbx
    0x27e310f: call   1f54110 <GameAttribute::Value() const@plt>
    0x27e3114: lea    rdi,[rsp+0x8]
    0x27e3119: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e311e: jmp    27e312a
    0x27e3120: xor    esi,esi
    0x27e3122: mov    rdi,r14
    0x27e3125: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e312a: mov    rax,r14
    0x27e312d: add    rsp,0x68
    0x27e3131: pop    rbx
    0x27e3132: pop    r14
    0x27e3134: ret
    0x27e3135: mov    rbx,rax
    0x27e3138: lea    rdi,[rsp+0x8]
    0x27e313d: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e3142: mov    rdi,rbx
    0x27e3145: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e30d0";
}
// XP2 pending 0x27e3150
std::__1::string c6::CachedTurn::GetFavorPerTurnToolTip() const {
    /* XP2 assembly
    0x27e3150: push   r14
    0x27e3152: push   rbx
    0x27e3153: sub    rsp,0x68
    0x27e3157: mov    rbx,rsi
    0x27e315a: mov    r14,rdi
    0x27e315d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e3162: mov    esi,DWORD PTR [rbx]
    0x27e3164: mov    rdi,rax
    0x27e3167: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e316c: test   al,al
    0x27e316e: je     27e31a3
    0x27e3170: mov    edi,DWORD PTR [rbx]
    0x27e3172: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x27e3177: lea    rbx,[rsp+0x8]
    0x27e317c: mov    edx,0x1
    0x27e3181: mov    rdi,rbx
    0x27e3184: mov    rsi,rax
    0x27e3187: call   1e14ff0 <GameCore::Player::Congress::GetDiplomaticFavorPerTurn(bool) const@plt>
    0x27e318c: mov    rdi,r14
    0x27e318f: mov    rsi,rbx
    0x27e3192: call   1f16a20 <GameAttribute::GenerateToolTip() const@plt>
    0x27e3197: lea    rdi,[rsp+0x8]
    0x27e319c: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e31a1: jmp    27e31cf
    0x27e31a3: xorps  xmm0,xmm0
    0x27e31a6: movups XMMWORD PTR [r14],xmm0
    0x27e31aa: mov    QWORD PTR [r14+0x10],0x0
    0x27e31b2: lea    rbx,[rip+0x619b99]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x27e31b9: mov    rdi,rbx
    0x27e31bc: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x27e31c1: mov    rdi,r14
    0x27e31c4: mov    rsi,rbx
    0x27e31c7: mov    rdx,rax
    0x27e31ca: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x27e31cf: mov    rax,r14
    0x27e31d2: add    rsp,0x68
    0x27e31d6: pop    rbx
    0x27e31d7: pop    r14
    0x27e31d9: ret
    0x27e31da: mov    rbx,rax
    0x27e31dd: lea    rdi,[rsp+0x8]
    0x27e31e2: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x27e31e7: mov    rdi,rbx
    0x27e31ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27e3150";
}
// XP2 pending 0x27e31f0
int c6::CachedTurn::GetFavorEnteringCongress() const {
    /* XP2 assembly
    0x27e31f0: push   rbx
    0x27e31f1: mov    rbx,rdi
    0x27e31f4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e31f9: mov    esi,DWORD PTR [rbx]
    0x27e31fb: mov    rdi,rax
    0x27e31fe: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e3203: test   al,al
    0x27e3205: je     27e3217
    0x27e3207: mov    edi,DWORD PTR [rbx]
    0x27e3209: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x27e320e: mov    rdi,rax
    0x27e3211: pop    rbx
    0x27e3212: jmp    1f678d0 <GameCore::Player::Congress::GetDiplomaticFavorEnteringCongress() const@plt>
    0x27e3217: xor    eax,eax
    0x27e3219: pop    rbx
    0x27e321a: ret
    */
    throw "TODO: reconstruct 0x27e31f0";
}
// XP2 pending 0x279b960
GameCore::EraTypes c6::CachedTurn::GetEra() const {
    /* XP2 assembly
    0x279b960: mov    eax,DWORD PTR [rdi+0x18]
    0x279b963: ret
    */
    throw "TODO: reconstruct 0x279b960";
}
// XP2 pending 0x2c8d230
GameCore::CivilizationTypes c6::CachedTurn::GetCivilization() const {
    /* XP2 assembly
    0x2c8d230: mov    eax,DWORD PTR [rdi+0x8]
    0x2c8d233: ret
    */
    throw "TODO: reconstruct 0x2c8d230";
}
// XP2 pending 0x27e2f80
GameCore::FixedPoint c6::CachedTurn::GetYieldRate(GameCore::YieldTypes eYield) const {
    /* XP2 assembly
    0x27e2f80: push   rbp
    0x27e2f81: push   r14
    0x27e2f83: push   rbx
    0x27e2f84: mov    r14d,edx
    0x27e2f87: mov    rbp,rsi
    0x27e2f8a: mov    rbx,rdi
    0x27e2f8d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e2f92: mov    esi,DWORD PTR [rbp+0x0]
    0x27e2f95: mov    rdi,rax
    0x27e2f98: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x27e2f9d: test   al,al
    0x27e2f9f: je     27e2fc1
    0x27e2fa1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x27e2fa6: mov    esi,DWORD PTR [rbp+0x0]
    0x27e2fa9: mov    rdi,rax
    0x27e2fac: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x27e2fb1: mov    rdi,rbx
    0x27e2fb4: mov    rsi,rax
    0x27e2fb7: mov    edx,r14d
    0x27e2fba: call   1f16aa0 <GameCore::Player::Instance::GetYieldRate(GameCore::YieldTypes) const@plt>
    0x27e2fbf: jmp    27e2fcb
    0x27e2fc1: xor    esi,esi
    0x27e2fc3: mov    rdi,rbx
    0x27e2fc6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x27e2fcb: mov    rax,rbx
    0x27e2fce: pop    rbx
    0x27e2fcf: pop    r14
    0x27e2fd1: pop    rbp
    0x27e2fd2: ret
    */
    throw "TODO: reconstruct 0x27e2f80";
}
// XP2 pending 0x27e32a0
const GameCore::Cache::Player::Cities & c6::CachedTurn::GetCities() const {
    /* XP2 assembly
    0x27e32a0: mov    rax,QWORD PTR [rdi+0xb0]
    0x27e32a7: ret
    */
    throw "TODO: reconstruct 0x27e32a0";
}
// XP2 pending 0x27e32b0
const GameCore::Cache::Player::Districts & c6::CachedTurn::GetDistricts() const {
    /* XP2 assembly
    0x27e32b0: mov    rax,QWORD PTR [rdi+0xb0]
    0x27e32b7: add    rax,0x40
    0x27e32bb: ret
    */
    throw "TODO: reconstruct 0x27e32b0";
}
// XP2 pending 0x27e32c0
const GameCore::Cache::Player::Techs & c6::CachedTurn::GetTechs() const {
    /* XP2 assembly
    0x27e32c0: mov    eax,0x80
    0x27e32c5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e32cc: ret
    */
    throw "TODO: reconstruct 0x27e32c0";
}
// XP2 pending 0x27e32d0
const GameCore::Cache::Player::Resources & c6::CachedTurn::GetResources() const {
    /* XP2 assembly
    0x27e32d0: mov    eax,0x1128
    0x27e32d5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e32dc: ret
    */
    throw "TODO: reconstruct 0x27e32d0";
}
// XP2 pending 0x27e32e0
const GameCore::Cache::Player::Culture & c6::CachedTurn::GetCulture() const {
    /* XP2 assembly
    0x27e32e0: mov    eax,0x1d8
    0x27e32e5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e32ec: ret
    */
    throw "TODO: reconstruct 0x27e32e0";
}
// XP2 pending 0x27e32f0
const GameCore::Cache::Player::Diplomacy & c6::CachedTurn::GetDiplomacy() const {
    /* XP2 assembly
    0x27e32f0: mov    eax,0x338
    0x27e32f5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e32fc: ret
    */
    throw "TODO: reconstruct 0x27e32f0";
}
// XP2 pending 0x27e3300
const GameCore::Cache::AI::Diplomatic & c6::CachedTurn::GetDiplomaticAI() const {
    /* XP2 assembly
    0x27e3300: mov    eax,0x15c8
    0x27e3305: add    rax,QWORD PTR [rdi+0xb0]
    0x27e330c: ret
    */
    throw "TODO: reconstruct 0x27e3300";
}
// XP2 pending 0x27e3310
const GameCore::Cache::AI::GrandStrategic & c6::CachedTurn::GetGrandStrategicAI() const {
    /* XP2 assembly
    0x27e3310: mov    eax,0x19d0
    0x27e3315: add    rax,QWORD PTR [rdi+0xb0]
    0x27e331c: ret
    */
    throw "TODO: reconstruct 0x27e3310";
}
// XP2 pending 0x27e3320
const GameCore::Cache::Player::Religion & c6::CachedTurn::GetReligion() const {
    /* XP2 assembly
    0x27e3320: mov    eax,0x1090
    0x27e3325: add    rax,QWORD PTR [rdi+0xb0]
    0x27e332c: ret
    */
    throw "TODO: reconstruct 0x27e3320";
}
// XP2 pending 0x27e3330
const GameCore::Cache::Player::Trade & c6::CachedTurn::GetTrade() const {
    /* XP2 assembly
    0x27e3330: mov    eax,0x1220
    0x27e3335: add    rax,QWORD PTR [rdi+0xb0]
    0x27e333c: ret
    */
    throw "TODO: reconstruct 0x27e3330";
}
// XP2 pending 0x27e3340
const GameCore::Cache::Player::Treasury & c6::CachedTurn::GetTreasury() const {
    /* XP2 assembly
    0x27e3340: mov    eax,0x1260
    0x27e3345: add    rax,QWORD PTR [rdi+0xb0]
    0x27e334c: ret
    */
    throw "TODO: reconstruct 0x27e3340";
}
// XP2 pending 0x27e3350
const GameCore::Cache::Player::Units & c6::CachedTurn::GetUnits() const {
    /* XP2 assembly
    0x27e3350: mov    eax,0x198
    0x27e3355: add    rax,QWORD PTR [rdi+0xb0]
    0x27e335c: ret
    */
    throw "TODO: reconstruct 0x27e3350";
}
// XP2 pending 0x27e3360
const GameCore::Cache::Player::WMDs & c6::CachedTurn::GetWMDs() const {
    /* XP2 assembly
    0x27e3360: mov    eax,0x1340
    0x27e3365: add    rax,QWORD PTR [rdi+0xb0]
    0x27e336c: ret
    */
    throw "TODO: reconstruct 0x27e3360";
}
// XP2 pending 0x27e3370
const GameCore::Cache::Player::Improvements & c6::CachedTurn::GetImprovements() const {
    /* XP2 assembly
    0x27e3370: mov    eax,0x1360
    0x27e3375: add    rax,QWORD PTR [rdi+0xb0]
    0x27e337c: ret
    */
    throw "TODO: reconstruct 0x27e3370";
}
// XP2 pending 0x27e3380
const GameCore::Cache::Player::Stats & c6::CachedTurn::GetStats() const {
    /* XP2 assembly
    0x27e3380: mov    eax,0x1380
    0x27e3385: add    rax,QWORD PTR [rdi+0xb0]
    0x27e338c: ret
    */
    throw "TODO: reconstruct 0x27e3380";
}
// XP2 pending 0x27e3390
const GameCore::Cache::Player::GreatPeoplePoints & c6::CachedTurn::GetGreatPeoplePoints() const {
    /* XP2 assembly
    0x27e3390: mov    eax,0x1418
    0x27e3395: add    rax,QWORD PTR [rdi+0xb0]
    0x27e339c: ret
    */
    throw "TODO: reconstruct 0x27e3390";
}
// XP2 pending 0x27e33a0
const GameCore::Cache::Player::Influence & c6::CachedTurn::GetInfluence() const {
    /* XP2 assembly
    0x27e33a0: mov    eax,0x1450
    0x27e33a5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e33ac: ret
    */
    throw "TODO: reconstruct 0x27e33a0";
}
// XP2 pending 0x27e33b0
const GameCore::Cache::AI::InfluenceMap & c6::CachedTurn::GetInfluenceMap() const {
    /* XP2 assembly
    0x27e33b0: mov    eax,0x1a68
    0x27e33b5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e33bc: ret
    */
    throw "TODO: reconstruct 0x27e33b0";
}
// XP2 pending 0x27e33c0
const GameCore::Cache::Player::Governors & c6::CachedTurn::GetGovernors() const {
    /* XP2 assembly
    0x27e33c0: mov    eax,0x1a88
    0x27e33c5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e33cc: ret
    */
    throw "TODO: reconstruct 0x27e33c0";
}
// XP2 pending 0x27e28d0
GameCore::Cache::Player::Cities & c6::CachedTurn::EditCities() {
    /* XP2 assembly
    0x27e28d0: mov    rax,QWORD PTR [rdi+0xb0]
    0x27e28d7: ret
    */
    throw "TODO: reconstruct 0x27e28d0";
}
// XP2 pending 0x27e28e0
GameCore::Cache::Player::Districts & c6::CachedTurn::EditDistricts() {
    /* XP2 assembly
    0x27e28e0: mov    rax,QWORD PTR [rdi+0xb0]
    0x27e28e7: add    rax,0x40
    0x27e28eb: ret
    */
    throw "TODO: reconstruct 0x27e28e0";
}
// XP2 pending 0x27e2900
GameCore::Cache::Player::Techs & c6::CachedTurn::EditTechs() {
    /* XP2 assembly
    0x27e2900: mov    eax,0x80
    0x27e2905: add    rax,QWORD PTR [rdi+0xb0]
    0x27e290c: ret
    */
    throw "TODO: reconstruct 0x27e2900";
}
// XP2 pending 0x27e2960
GameCore::Cache::Player::Resources & c6::CachedTurn::EditResources() {
    /* XP2 assembly
    0x27e2960: mov    eax,0x1128
    0x27e2965: add    rax,QWORD PTR [rdi+0xb0]
    0x27e296c: ret
    */
    throw "TODO: reconstruct 0x27e2960";
}
// XP2 pending 0x27e2910
GameCore::Cache::Player::Culture & c6::CachedTurn::EditCulture() {
    /* XP2 assembly
    0x27e2910: mov    eax,0x1d8
    0x27e2915: add    rax,QWORD PTR [rdi+0xb0]
    0x27e291c: ret
    */
    throw "TODO: reconstruct 0x27e2910";
}
// XP2 pending 0x27e2920
GameCore::Cache::Player::Diplomacy & c6::CachedTurn::EditDiplomacy() {
    /* XP2 assembly
    0x27e2920: mov    eax,0x338
    0x27e2925: add    rax,QWORD PTR [rdi+0xb0]
    0x27e292c: ret
    */
    throw "TODO: reconstruct 0x27e2920";
}
// XP2 pending 0x27e2930
GameCore::Cache::AI::Diplomatic & c6::CachedTurn::EditDiplomaticAI() {
    /* XP2 assembly
    0x27e2930: mov    eax,0x15c8
    0x27e2935: add    rax,QWORD PTR [rdi+0xb0]
    0x27e293c: ret
    */
    throw "TODO: reconstruct 0x27e2930";
}
// XP2 pending 0x27e2940
GameCore::Cache::AI::GrandStrategic & c6::CachedTurn::EditGrandStrategicAI() {
    /* XP2 assembly
    0x27e2940: mov    eax,0x19d0
    0x27e2945: add    rax,QWORD PTR [rdi+0xb0]
    0x27e294c: ret
    */
    throw "TODO: reconstruct 0x27e2940";
}
// XP2 pending 0x27e2950
GameCore::Cache::Player::Religion & c6::CachedTurn::EditReligion() {
    /* XP2 assembly
    0x27e2950: mov    eax,0x1090
    0x27e2955: add    rax,QWORD PTR [rdi+0xb0]
    0x27e295c: ret
    */
    throw "TODO: reconstruct 0x27e2950";
}
// XP2 pending 0x27e2970
GameCore::Cache::Player::Trade & c6::CachedTurn::EditTrade() {
    /* XP2 assembly
    0x27e2970: mov    eax,0x1220
    0x27e2975: add    rax,QWORD PTR [rdi+0xb0]
    0x27e297c: ret
    */
    throw "TODO: reconstruct 0x27e2970";
}
// XP2 pending 0x27e2980
GameCore::Cache::Player::Treasury & c6::CachedTurn::EditTreasury() {
    /* XP2 assembly
    0x27e2980: mov    eax,0x1260
    0x27e2985: add    rax,QWORD PTR [rdi+0xb0]
    0x27e298c: ret
    */
    throw "TODO: reconstruct 0x27e2980";
}
// XP2 pending 0x27e28f0
GameCore::Cache::Player::Units & c6::CachedTurn::EditUnits() {
    /* XP2 assembly
    0x27e28f0: mov    eax,0x198
    0x27e28f5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e28fc: ret
    */
    throw "TODO: reconstruct 0x27e28f0";
}
// XP2 pending 0x27e2990
GameCore::Cache::Player::WMDs & c6::CachedTurn::EditWMDs() {
    /* XP2 assembly
    0x27e2990: mov    eax,0x1340
    0x27e2995: add    rax,QWORD PTR [rdi+0xb0]
    0x27e299c: ret
    */
    throw "TODO: reconstruct 0x27e2990";
}
// XP2 pending 0x27e29a0
GameCore::Cache::Player::Improvements & c6::CachedTurn::EditImprovements() {
    /* XP2 assembly
    0x27e29a0: mov    eax,0x1360
    0x27e29a5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e29ac: ret
    */
    throw "TODO: reconstruct 0x27e29a0";
}
// XP2 pending 0x27e29b0
GameCore::Cache::Player::Stats & c6::CachedTurn::EditStats() {
    /* XP2 assembly
    0x27e29b0: mov    eax,0x1380
    0x27e29b5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e29bc: ret
    */
    throw "TODO: reconstruct 0x27e29b0";
}
// XP2 pending 0x27e29c0
GameCore::Cache::Player::GreatPeoplePoints & c6::CachedTurn::EditGreatPeoplePoints() {
    /* XP2 assembly
    0x27e29c0: mov    eax,0x1418
    0x27e29c5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e29cc: ret
    */
    throw "TODO: reconstruct 0x27e29c0";
}
// XP2 pending 0x27e29d0
GameCore::Cache::Player::Influence & c6::CachedTurn::EditInfluence() {
    /* XP2 assembly
    0x27e29d0: mov    eax,0x1450
    0x27e29d5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e29dc: ret
    */
    throw "TODO: reconstruct 0x27e29d0";
}
// XP2 pending 0x27e29e0
GameCore::Cache::AI::InfluenceMap & c6::CachedTurn::EditInfluenceMap() {
    /* XP2 assembly
    0x27e29e0: mov    eax,0x1a68
    0x27e29e5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e29ec: ret
    */
    throw "TODO: reconstruct 0x27e29e0";
}
// XP2 pending 0x27e29f0
GameCore::Cache::Player::Governors & c6::CachedTurn::EditGovernors() {
    /* XP2 assembly
    0x27e29f0: mov    eax,0x1a88
    0x27e29f5: add    rax,QWORD PTR [rdi+0xb0]
    0x27e29fc: ret
    */
    throw "TODO: reconstruct 0x27e29f0";
}
// XP2 pending 0x279e630
const Data::TypedVariantMap & c6::CachedTurn::GetProperties() const {
    /* XP2 assembly
    0x279e630: lea    rax,[rdi+0x58]
    0x279e634: ret
    */
    throw "TODO: reconstruct 0x279e630";
}
// XP2 pending 0x279e580
const Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1, 0> > & c6::CachedTurn::GetAgendas() const {
    /* XP2 assembly
    0x279e580: lea    rax,[rdi+0x28]
    0x279e584: ret
    */
    throw "TODO: reconstruct 0x279e580";
}
// XP2 pending 0x28134a0
const Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1, 0> > & c6::CachedTurn::GetAgendaVisibilities() const {
    /* XP2 assembly
    0x28134a0: lea    rax,[rdi+0x40]
    0x28134a4: ret
    */
    throw "TODO: reconstruct 0x28134a0";
}
// XP2 pending 0x27e2750
void c6::CachedTurn::Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Constants1 * pkData) {
    /* XP2 assembly
    0x27e2750: push   r14
    0x27e2752: push   rbx
    0x27e2753: push   rax
    0x27e2754: mov    r14,rsi
    0x27e2757: mov    rbx,rdi
    0x27e275a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x27e275f: mov    DWORD PTR [r14],eax
    0x27e2762: mov    rdi,rbx
    0x27e2765: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x27e276a: mov    DWORD PTR [r14+0x4],eax
    0x27e276e: mov    rdi,rbx
    0x27e2771: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x27e2776: mov    DWORD PTR [r14+0x8],eax
    0x27e277a: mov    al,BYTE PTR [rbx+0x278]
    0x27e2780: mov    BYTE PTR [r14+0xc],al
    0x27e2784: add    rsp,0x8
    0x27e2788: pop    rbx
    0x27e2789: pop    r14
    0x27e278b: ret
    */
    throw "TODO: reconstruct 0x27e2750";
}
// XP2 pending 0x27e2790
void c6::CachedTurn::Fill(const GameCore::Player::Instance * pkPlayer, GameCore::Player::Reflection::Variants1 * pkData, bool bOnlyChanged) {
    /* XP2 assembly
    0x27e2790: push   rbp
    0x27e2791: push   r15
    0x27e2793: push   r14
    0x27e2795: push   r12
    0x27e2797: push   rbx
    0x27e2798: sub    rsp,0x10
    0x27e279c: mov    r15,rsi
    0x27e279f: mov    r14,rdi
    0x27e27a2: call   1e3d8c0 <GameCore::Player::Instance::GetScore() const@plt>
    0x27e27a7: mov    DWORD PTR [r15],eax
    0x27e27aa: mov    rdi,r14
    0x27e27ad: call   1e03540 <GameCore::Player::Instance::GetEras() const@plt>
    0x27e27b2: mov    rdi,rax
    0x27e27b5: call   1fb8d70 <GameCore::Player::Eras::GetEra() const@plt>
    0x27e27ba: mov    DWORD PTR [r15+0x8],eax
    0x27e27be: mov    al,BYTE PTR [r14+0x260]
    0x27e27c5: mov    BYTE PTR [r15+0xc],al
    0x27e27c9: mov    rdi,r14
    0x27e27cc: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x27e27d1: mov    BYTE PTR [r15+0xd],al
    0x27e27d5: mov    rdi,r14
    0x27e27d8: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x27e27dd: mov    BYTE PTR [r15+0xe],al
    0x27e27e1: mov    rdi,r14
    0x27e27e4: call   1f2c450 <GameCore::Player::Instance::IsFreeCities() const@plt>
    0x27e27e9: mov    BYTE PTR [r15+0xf],al
    0x27e27ed: mov    al,BYTE PTR [r14+0x290]
    0x27e27f4: mov    BYTE PTR [r15+0x10],al
    0x27e27f8: mov    rdi,r14
    0x27e27fb: call   1f86740 <GameCore::Player::Processor::NeedsTurnActivateUpdate(GameCore::Player::Instance const&)@plt>
    0x27e2800: mov    BYTE PTR [r15+0x11],al
    0x27e2804: mov    al,BYTE PTR [r14+0x2a8]
    0x27e280b: mov    BYTE PTR [r15+0x12],al
    0x27e280f: mov    rdi,r14
    0x27e2812: call   1e2b1a0 <GameCore::Player::Instance::IsSimultaneousTurns() const@plt>
    0x27e2817: mov    BYTE PTR [r15+0x13],al
    0x27e281b: mov    rdi,r14
    0x27e281e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x27e2823: mov    BYTE PTR [r15+0x14],al
    0x27e2827: mov    eax,DWORD PTR [r14+0x7a8]
    0x27e282e: mov    DWORD PTR [r15+0x4],eax
    0x27e2832: mov    rdi,r14
    0x27e2835: call   1edb750 <GameCore::Player::Instance::GetAgendas() const@plt>
    0x27e283a: lea    r12,[r15+0x18]
    0x27e283e: mov    rdi,r12
    0x27e2841: mov    rsi,rax
    0x27e2844: call   1e70870 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27e2849: add    r15,0x30
    0x27e284d: mov    rdi,r12
    0x27e2850: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27e2855: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x27e285d: lea    rdx,[rsp+0xc]
    0x27e2862: mov    rdi,r15
    0x27e2865: mov    esi,eax
    0x27e2867: call   1f30910 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::DiplomaticVisibilityTypes const&)@plt>
    0x27e286c: mov    rdi,r12
    0x27e286f: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27e2874: test   eax,eax
    0x27e2876: je     27e28b7
    0x27e2878: xor    ebx,ebx
    0x27e287a: nop    WORD PTR [rax+rax*1+0x0]
    0x27e2880: mov    rdi,r12
    0x27e2883: mov    rsi,rbx
    0x27e2886: call   1e12370 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27e288b: mov    esi,DWORD PTR [rax]
    0x27e288d: mov    rdi,r14
    0x27e2890: call   1f01f20 <GameCore::Player::Instance::GetVisibilityForAgenda(GameCore::AgendaTypes) const@plt>
    0x27e2895: mov    ebp,eax
    0x27e2897: mov    rdi,r15
    0x27e289a: mov    rsi,rbx
    0x27e289d: call   1fb4a00 <Types::Vector<GameCore::DiplomaticVisibilityTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27e28a2: mov    DWORD PTR [rax],ebp
    0x27e28a4: add    rbx,0x1
    0x27e28a8: mov    rdi,r12
    0x27e28ab: call   1fac4e0 <Types::Vector<GameCore::AgendaTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27e28b0: mov    eax,eax
    0x27e28b2: cmp    rbx,rax
    0x27e28b5: jb     27e2880
    0x27e28b7: add    rsp,0x10
    0x27e28bb: pop    rbx
    0x27e28bc: pop    r12
    0x27e28be: pop    r14
    0x27e28c0: pop    r15
    0x27e28c2: pop    rbp
    0x27e28c3: ret
    */
    throw "TODO: reconstruct 0x27e2790";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Exports::CityOperations
// XP2 pending 0x2c7be80
c6::city_operations::CityOperations::CityOperations() {
    /* XP2 assembly
    0x2c7be80: push   rbx
    0x2c7be81: mov    rbx,rdi
    0x2c7be84: call   1f61120 <GameCore::Interfaces::ICityOperations1::ICityOperations1()@plt>
    0x2c7be89: mov    rax,QWORD PTR [rip+0xe9c730]        # 3b185c0 <vtable for GameCore::Exports::CityOperations+0x2ce60>
    0x2c7be90: add    rax,0x10
    0x2c7be94: mov    QWORD PTR [rbx],rax
    0x2c7be97: mov    DWORD PTR [rbx+0x8],0x1
    0x2c7be9e: pop    rbx
    0x2c7be9f: ret
    */
    throw "TODO: reconstruct 0x2c7be80";
}
// XP2 pending 0x2c7bea0
c6::city_operations::CityOperations::~CityOperations() {
    /* XP2 assembly
    0x2c7bea0: ret
    */
    throw "TODO: reconstruct 0x2c7bea0";
}
// XP2 pending 0x2c7beb0
void * c6::city_operations::CityOperations::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c7beb0: push   r15
    0x2c7beb2: push   r14
    0x2c7beb4: push   rbx
    0x2c7beb5: mov    r15,rdx
    0x2c7beb8: mov    rbx,rsi
    0x2c7bebb: mov    r14,rdi
    0x2c7bebe: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c7bec3: mov    rcx,rdx
    0x2c7bec6: mov    rdi,rbx
    0x2c7bec9: mov    rsi,r15
    0x2c7becc: mov    rdx,rax
    0x2c7becf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7bed4: test   al,al
    0x2c7bed6: jne    2c7bef2
    0x2c7bed8: call   1fa3400 <GameCore::Interfaces::ICityOperations1::GetInterfaceId()@plt>
    0x2c7bedd: mov    rcx,rdx
    0x2c7bee0: mov    rdi,rbx
    0x2c7bee3: mov    rsi,r15
    0x2c7bee6: mov    rdx,rax
    0x2c7bee9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c7beee: test   al,al
    0x2c7bef0: je     2c7befc
    0x2c7bef2: mov    rdi,r14
    0x2c7bef5: call   1f73fd0 <GameCore::Exports::CityOperations::IncrementReference()@plt>
    0x2c7befa: jmp    2c7beff
    0x2c7befc: xor    r14d,r14d
    0x2c7beff: mov    rax,r14
    0x2c7bf02: pop    rbx
    0x2c7bf03: pop    r14
    0x2c7bf05: pop    r15
    0x2c7bf07: ret
    */
    throw "TODO: reconstruct 0x2c7beb0";
}
// XP2 pending 0x2c7bf10
void c6::city_operations::CityOperations::Destroy() {
    /* XP2 assembly
    0x2c7bf10: jmp    1f6c120 <GameCore::Exports::CityOperations::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c7bf10";
}
// XP2 pending 0x2c7c140
unsigned int c6::city_operations::CityOperations::IncrementReference() {
    /* XP2 assembly
    0x2c7c140: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7c143: add    eax,0x1
    0x2c7c146: mov    DWORD PTR [rdi+0x8],eax
    0x2c7c149: ret
    */
    throw "TODO: reconstruct 0x2c7c140";
}
// XP2 pending 0x2c7c150
unsigned int c6::city_operations::CityOperations::DecrementReference() {
    /* XP2 assembly
    0x2c7c150: mov    eax,DWORD PTR [rdi+0x8]
    0x2c7c153: cmp    eax,0x1
    0x2c7c156: jne    2c7c165
    0x2c7c158: push   rax
    0x2c7c159: call   1f27950 <GameCore::Exports::CityOperations::operator delete(void*)@plt>
    0x2c7c15e: xor    eax,eax
    0x2c7c160: add    rsp,0x8
    0x2c7c164: ret
    0x2c7c165: add    eax,0xffffffff
    0x2c7c168: mov    DWORD PTR [rdi+0x8],eax
    0x2c7c16b: ret
    */
    throw "TODO: reconstruct 0x2c7c150";
}
// XP2 pending 0x2c7be60
void c6::city_operations::CityOperations::operator delete(void * p) {
    /* XP2 assembly
    0x2c7be60: push   rax
    0x2c7be61: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c7be66: pop    rax
    0x2c7be67: ret
    0x2c7be68: mov    rdi,rax
    0x2c7be6b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c7be60";
}
// XP2 pending 0x2c7be70
void * c6::city_operations::CityOperations::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c7be70: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c7be70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Messages::CityOperation
// XP2 pending 0x271c970
c6::city_operations::Message::~Message() {
    /* XP2 assembly
    0x271c970: push   rbx
    0x271c971: mov    rbx,rdi
    0x271c974: mov    rax,QWORD PTR [rip+0x13f28ad]        # 3b0f228 <vtable for GameCore::Messages::CityOperation+0x1b338>
    0x271c97b: add    rax,0x10
    0x271c97f: mov    QWORD PTR [rbx],rax
    0x271c982: lea    rdi,[rbx+0x20]
    0x271c986: call   1e3d100 <GameCore::City::Operations::Operation::~Operation()@plt>
    0x271c98b: mov    rdi,rbx
    0x271c98e: pop    rbx
    0x271c98f: jmp    1edd6d0 <GameCore::Messages::BaseMessage::~BaseMessage()@plt>
    */
    throw "TODO: reconstruct 0x271c970";
}
// XP2 pending 0x2d21880
c6::city_operations::Message::~Message() {
    /* XP2 assembly
    0x2d21880: push   rbx
    0x2d21881: mov    rbx,rdi
    0x2d21884: call   1e102a0 <GameCore::Messages::CityOperation::~CityOperation()@plt>
    0x2d21889: mov    rdi,rbx
    0x2d2188c: pop    rbx
    0x2d2188d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d21880";
}
// XP2 pending 0x2d217b0
void c6::city_operations::Message::DebugPrintBody(char * szAddendum, size_t lenAddendum) const {
    /* XP2 assembly
    0x2d217b0: push   rbp
    0x2d217b1: push   r15
    0x2d217b3: push   r14
    0x2d217b5: push   r12
    0x2d217b7: push   rbx
    0x2d217b8: mov    r14,rdx
    0x2d217bb: mov    r15,rsi
    0x2d217be: mov    r12,rdi
    0x2d217c1: lea    rbx,[r12+0x18]
    0x2d217c6: mov    rdi,rbx
    0x2d217c9: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2d217ce: mov    ebp,eax
    0x2d217d0: mov    rdi,rbx
    0x2d217d3: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2d217d8: mov    ebx,eax
    0x2d217da: mov    r9d,DWORD PTR [r12+0x20]
    0x2d217df: lea    rdx,[rip+0x262f2a]        # 2f84710 <typeinfo name for GameCore::Messages::BaseMessage+0x30>
    0x2d217e6: xor    eax,eax
    0x2d217e8: mov    rdi,r15
    0x2d217eb: mov    rsi,r14
    0x2d217ee: mov    ecx,ebp
    0x2d217f0: mov    r8d,ebx
    0x2d217f3: pop    rbx
    0x2d217f4: pop    r12
    0x2d217f6: pop    r14
    0x2d217f8: pop    r15
    0x2d217fa: pop    rbp
    0x2d217fb: jmp    1f30160 <Platform::snprintf(char*, unsigned long, char const*, ...)@plt>
    */
    throw "TODO: reconstruct 0x2d217b0";
}
#endif // XP2 scaffold

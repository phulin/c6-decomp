#include "GameEffects/Instance.hpp"
#include "GameEffects/Serialization/Functions.hpp"
#include "Serialization/Stream.hpp"
#include "Serialization/StringStream.hpp"

#include <bit>
#include "Serialization/ObjectStream.hpp"
#include "GameCore/City/Founding.hpp"
#include "Serialization/PlayerID.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Serialization/Hash.hpp"
#include "GameEffects/Collections/Trade.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"
#include "GameEffects/Objects/Congress.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/Objects/Game.hpp"
#include "GameEffects/Objects/PotentialTradeRoute.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"

namespace Simulation::Modifiers::Events {
namespace {
using In = std::istream;
using Out = std::ostream;
using Initialization::ReadPlayerID;
using Initialization::WritePlayerID;
namespace wire = MessageStream;

template<class T = Id>
T take(In& in) {
    T value;
    wire::Read(in, value);
    return value;
}

// Linux XP2 RVA 0x2bf6bd0
Out& write_alliance(Out& out, Id type, const ObjectStream::Alliances& rows) {
    Serialization::WriteIndexToHash(out, type, rows);
    return out;
}

// Linux XP2 RVA 0x2bf6c00
In& read_alliance(In& in, Id& type, const ObjectStream::Alliances& rows) {
    type = Serialization::ReadHashToIndex(in, rows);
    return in;
}

Out& write_emergency(Out& out, Id type, const ObjectStream::Emergencies& rows) {
    Serialization::WriteIndexToHash(out, type, rows);
    return out;
}

In& read_emergency(In& in, Id& type, const ObjectStream::Emergencies& rows) {
    type = Serialization::ReadHashToIndex(in, rows);
    return in;
}

// Linux XP2 RVA 0x2d4f730
Out& write_religion(Out& out, Id type, const ObjectStream::Religions& rows) {
    Serialization::WriteIndexToHash(out, type, rows);
    return out;
}

// Linux XP2 RVA 0x2d4f760
In& read_religion(In& in, Id& type, const ObjectStream::Religions& rows) {
    type = Serialization::ReadHashToIndex(in, rows);
    return in;
}

struct Subtype {
    Id type = 0, value = 0;
};

Subtype read_subtype(In& in, Hash version) {
    if (version < 2) return {};
    return {take(in), take(in)};
}

struct ComponentRecord {
    Id player;
    Hash id;
    Subtype sub;
};

ComponentRecord read_component(In& in) {
    const auto version = take<Hash>(in);
    Id player;
    ReadPlayerID(in, player);
    return {player, take<Hash>(in), read_subtype(in, version)};
}
} // namespace

// Linux XP2 RVA 0x23e84c0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Alliance>& object, const Alliances& rows) const {
    wire::Write(out, 1u);
    const auto [first, second, type] = object->GetAlliance();
    WritePlayerID(out, int(first));
    WritePlayerID(out, int(second));
    return write_alliance(out, int(type), rows);
}

// Linux XP2 RVA 0x23e8520
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Alliance>& object, const Alliances& rows) const {
    take<Hash>(in);
    Collections::AllianceReference key;
    ReadPlayerID(in, key.first);
    ReadPlayerID(in, key.second);
    read_alliance(in, key.type, rows);
    object = std::static_pointer_cast<GameEffects::Objects::Alliance>(MakeObject(objects, key));
    return in;
}

// Linux XP2 RVA 0x23e8c00
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Belief>& object,
                         const Beliefs& beliefs, const Religions& religions) const {
    wire::Write(out, 1u);
    const auto belief = object->GetBelief();
    const auto [player, religion] = object->GetReligion();
    Serialization::WriteIndexToHash(out, int(std::get<0>(belief)), beliefs);
    WritePlayerID(out, int(player));
    return write_religion(out, int(religion), religions);
}

// Linux XP2 RVA 0x23e8c70
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Belief>& object,
                       const Beliefs& beliefs, const Religions& religions) const {
    take<Hash>(in);
    const auto belief = Serialization::ReadHashToIndex(in, beliefs);
    Id player, religion;
    ReadPlayerID(in, player);
    read_religion(in, religion, religions);
    object = std::static_pointer_cast<GameEffects::Objects::Belief>(objects.MakeObject(belief, player, religion));
    return in;
}

// Linux XP2 RVA 0x23eb4b0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Emergency>& object, const Emergencies& rows) const {
    wire::Write(out, 1u);
    const auto [target, type, start] = object->GetEmergency();
    WritePlayerID(out, int(target));
    write_emergency(out, int(type), rows);
    return wire::Write(out, start);
}

// Linux XP2 RVA 0x23eb510
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Emergency>& object, const Emergencies& rows,
                       const Congress::EmergencyStore& store, GameCore::City::CManager cities) const {
    take<Hash>(in);
    Id target, type;
    ReadPlayerID(in, target);
    read_emergency(in, type, rows);
    object = std::static_pointer_cast<GameEffects::Objects::Emergency>(MakeObject(objects, store, cities, {target, type, take(in)}));
    return in;
}

// Linux XP2 RVA 0x23e9d80
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Congress>&) const {
    return wire::Write(out, 1u);
}

// Linux XP2 RVA 0x23e9da0
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Congress>& object) const {
    take<Hash>(in);
    object = std::static_pointer_cast<GameEffects::Objects::Congress>(MakeCongressObject(objects));
    return in;
}

// Linux XP2 RVA 0x23eb990
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Game>& object) const {
    wire::Write(out, 2u);
    wire::Write(out, object->GetGameSubType());
    return wire::Write(out, object->GetGameSubValue());
}

// Linux XP2 RVA 0x23eb9e0
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Game>& object) const {
    const auto sub = read_subtype(in, take<Hash>(in));
    object = std::static_pointer_cast<GameEffects::Objects::Game>(MakeGameObject(objects, sub.type, sub.value));
    return in;
}

// Linux XP2 RVA 0x23efe00
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Team>& object) const {
    wire::Write(out, 1u);
    return wire::Write(out, object->GetTeam());
}

// Linux XP2 RVA 0x23efe40
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Team>& object) const {
    take<Hash>(in);
    const auto team = take(in);
    const auto& game = objects.world.grants.game;
    for (auto id : game.GetWasEverAlive()) {
        if (game.GetTeam(id) != team) continue;
        if (team != -1) {
            object = std::static_pointer_cast<GameEffects::Objects::Team>(MakeObject(objects, team));
            return in;
        }
        break;
    }
    object.reset();
    return in;
}

// Linux XP2 RVA 0x23edb70
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Player>& object) const {
    wire::Write(out, 2u);
    WritePlayerID(out, int(object->GetPlayerId()));
    wire::Write(out, object->GetPlayerSubType());
    return wire::Write(out, object->GetPlayerSubValue());
}

// Linux XP2 RVA 0x23edbf0
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Player>& object) const {
    const auto version = take<Hash>(in);
    Id id;
    ReadPlayerID(in, id);
    const auto sub = read_subtype(in, version);
    if (objects.FindPlayer(id)) {
        auto* player = objects.world.grants.game.GameGetPlayer(id);
        object = std::static_pointer_cast<GameEffects::Objects::Player>(objects.MakeObject(player, sub.type, sub.value));
    } else object.reset();
    return in;
}

// Linux XP2 RVA 0x23ea980
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::District>& object) const {
    const auto key = object->GetDistrictComponentId();
    object->GetDistrict();
    wire::Write(out, 2u);
    WritePlayerID(out, int(key.GetOwner()));
    wire::Write(out, key.GetID());
    wire::Write(out, object->GetDistrictSubType());
    return wire::Write(out, object->GetDistrictSubValue());
}

// Linux XP2 RVA 0x23eaa30
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::District>& object) const {
    const auto [player, id, sub] = read_component(in);
    const auto* district = objects.FindPlayer(player) && objects.district
        ? objects.district({GameCore::PlayerTypes(player), id, GameCore::Player::ComponentID::DISTRICT}) : nullptr;
    if (district) object = std::static_pointer_cast<GameEffects::Objects::District>(objects.MakeObject(district, sub.type, sub.value));
    else object.reset();
    return in;
}

// Linux XP2 RVA 0x23f1570
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Unit>& object) const {
    const auto* unit = object->GetUnit();
    wire::Write(out, 2u);
    WritePlayerID(out, unit ? unit->GetOwner() : -1);
    wire::Write(out, unit ? unit->GetID() : UINT32_MAX);
    wire::Write(out, object->GetUnitSubType());
    return wire::Write(out, object->GetUnitSubValue());
}

// Linux XP2 RVA 0x23f1620
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Unit>& object) const {
    const auto [player, id, sub] = read_component(in);
    const Unit* unit = nullptr;
    if (objects.FindPlayer(player)) {
        auto& players = objects.world.grants.players;
        const auto it = players.find(player);
        if (it != players.end()) unit = it->second.FindByID(id);
    }
    if (unit) object = std::static_pointer_cast<GameEffects::Objects::Unit>(objects.MakeObject(unit, sub.type, sub.value));
    else object.reset();
    return in;
}

namespace {
// Linux XP2 RVA 0x2c9ad10
Out& write_city(Out& out, const GameCore::Player::CityID& city) {
    return wire::Write(out, city);
}

// Linux XP2 RVA 0x2c9ad70
In& read_city(In& in, GameCore::Player::CityID& city) {
    const auto owner = take<std::int16_t>(in);
    const auto type = take<std::int16_t>(in);
    city.Set(GameCore::PlayerTypes(owner), take<Hash>(in), GameCore::Player::ComponentID::Type(type));
    return in;
}

Out& write_route(Out& out, const GameEffects::ITradeRouteInterface& route) {
    wire::Write(out, 1u);
    write_city(out, route.GetOriginCity());
    write_city(out, route.GetDestinationCity());
    return out;
}

Object read_route(In& in, const Collections::TradeRoster& routes, bool preview) {
    take<Hash>(in);
    GameCore::Player::CityID origin, destination;
    read_city(in, origin);
    read_city(in, destination);
    const Trade::CityID from{int(origin.GetOwner()), origin.GetID()}, to{int(destination.GetOwner()), destination.GetID()};
    const auto* route = preview ? routes.game.GetTempRoute(from, to) : routes.game.GetRoute(from, to);
    return route ? routes.MakeObject(*route) : Object{};
}
} // namespace

// Linux XP2 RVA 0x23eefb0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::PotentialTradeRoute>& object) const {
    return write_route(out, *object);
}

// Linux XP2 RVA 0x23ef010
In& ObjectStream::ReadPotentialTradeRoute(In& in, Object& object, const Collections::TradeRoster& routes) const {
    // XP2 resolves a preview but calls the same TradeRoute factory as the active reader.
    object = read_route(in, routes, true);
    return in;
}

// Linux XP2 RVA 0x23f09e0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::TradeRoute>& object) const {
    return write_route(out, *object);
}

// Linux XP2 RVA 0x23f0a40
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::TradeRoute>& object, const Collections::TradeRoster& routes) const {
    object = std::static_pointer_cast<GameEffects::Objects::TradeRoute>(read_route(in, routes, false));
    return in;
}

// Linux XP2 RVA 0x23ed1f0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::Improvement>& object,
                         const UnitOperations::Improvements& rows) const {
    const auto* plot = object->GeometryPlot();
    const auto type = object->GetImprovement();
    wire::Write(out, 3u);
    wire::Write(out, plot ? plot->GetIndex(objects.plots.map) : -1);
    WriteImprovement(out, rows, type);
    wire::Write(out, object->GetCityComponentId());
    return WritePlayerID(out, int(object->GetPlayerId()));
}

// Linux XP2 RVA 0x23ed290
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::Improvement>& object,
                       const UnitOperations::Improvements& rows) const {
    const auto version = take<Hash>(in);
    if (version < 2) throw std::runtime_error("unsupported improvement object version");
    const auto index = take(in);
    const auto type = ReadImprovement(in, rows);
    GameCore::Player::CityID city;
    read_city(in, city);
    const auto* plot = objects.plots.map.GetPlot(index);
    Id owner = -1;
    if (version > 2) ReadPlayerID(in, owner);
    else if (plot) owner = objects.world.plots.at(index).GetImprovementOwner();
    if (plot) {
        const GameEffects::ImprovementReference key(city, plot, type, owner);
        object = std::static_pointer_cast<GameEffects::Objects::Improvement>(MakeObject(objects, key));
    } else object.reset();
    return in;
}

// Linux XP2 RVA 0x2372a20
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::ArtifactExtraction>& object) const {
    wire::Write(out, 1u);
    wire::Write(out, object->location);
    return wire::Write(out, object->turn);
}

// Linux XP2 RVA 0x2372a70
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::ArtifactExtraction>& object) const {
    take<Hash>(in);
    // The native reader takes turn first, despite the writer's coordinate-first layout.
    const auto turn = take(in);
    const auto location = take<PlotCoord>(in);
    object = std::static_pointer_cast<GameEffects::Objects::ArtifactExtraction>(MakeObject(objects, location, turn));
    return in;
}

// Linux XP2 RVA 0x23739b0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameEffects::Objects::UnitDeath>& object,
                         Units units, Districts districts) const {
    wire::Write(out, 1u);
    wire::Write(out, object->unique_id);
    Serialization::WriteIndexToHash(out, object->victim_unit, units);
    WritePlayerID(out, object->victim_player);
    WritePlayerID(out, object->killer_player);
    Serialization::WriteIndexToHash(out, object->killer_unit, units);
    Serialization::WriteIndexToHash(out, object->killer_district, districts);
    wire::Write(out, object->location);
    return wire::Write(out, object->turn);
}

// Linux XP2 RVA 0x2373a60
In& ObjectStream::Read(In& in, std::shared_ptr<GameEffects::Objects::UnitDeath>& object,
                       Units units, Districts districts) const {
    take<Hash>(in);
    // The factory publishes the pooled identity before the snapshot is filled.
    object = std::static_pointer_cast<GameEffects::Objects::UnitDeath>(MakeObject(objects, nullptr, take(in)));
    object->victim_unit = Serialization::ReadHashToIndex(in, units);
    ReadPlayerID(in, object->victim_player);
    ReadPlayerID(in, object->killer_player);
    object->killer_unit = Serialization::ReadHashToIndex(in, units);
    object->killer_district = Serialization::ReadHashToIndex(in, districts);
    wire::Read(in, object->location);
    return wire::Read(in, object->turn);
}
} // namespace Simulation::Modifiers::Events

namespace Serialization {
namespace {
namespace wire = Simulation::MessageStream;
namespace types = GameEffects::Objects;
namespace tags = GameEffects::Serialization;
using GameEffects::ModifierObjectReference;
using GameEffects::ModifierObjectReferenceList;
using Simulation::Modifiers::ObjectTypeId;

template<class T>
const T& required(const T* value) {
    if (!value) throw std::logic_error("unbound GameEffects object stream dependency");
    return *value;
}

template<class Visit>
void dispatchObject(const ObjectTypeId& type, Visit visit) {
    auto matches = [&](std::uint64_t lo, std::uint64_t hi) {
        return type == std::bit_cast<ObjectTypeId>(std::array{lo, hi});
    };
    if (matches(0x4bd97c56691227abULL, 0x9d66752b9d720ab1ULL)) return visit.template operator()<types::Alliance>();
    if (matches(0x4be91ded3cdd3a5cULL, 0xbb221a995c3eb5bfULL)) return visit.template operator()<types::ArtifactExtraction>();
    if (matches(0x4345c3b50983574eULL, 0x97665b84749f5abfULL)) return visit.template operator()<types::Belief>();
    if (matches(0x4d5f3ad18f769784ULL, 0x601797ef21c756a5ULL)) return visit.template operator()<types::City>();
    if (matches(0x44146d4f8e47cb11ULL, 0xc2d31d316f46c2abULL)) return visit.template operator()<types::District>();
    if (matches(0x45187211a832001bULL, 0x45d5b4a0d8bd9389ULL)) return visit.template operator()<types::Emergency>();
    if (matches(0x443a48e2c7d95be2ULL, 0xedce29f9916d4987ULL)) return visit.template operator()<types::Game>();
    if (matches(0x489a04f81946c807ULL, 0x23339b1b7e8ae689ULL)) return visit.template operator()<types::Governor>();
    if (matches(0x451ad7781fac5e3aULL, 0x190e6e0cea11a2a7ULL)) return visit.template operator()<types::Improvement>();
    if (matches(0x423a26ae6b60bc36ULL, 0x4d0d7b8c8a2240bcULL)) return visit.template operator()<types::Player>();
    if (matches(0x41931abcce553169ULL, 0xea8d5479e1001297ULL)) return visit.template operator()<types::Team>();
    if (matches(0x4d1cf52e47106d84ULL, 0xd6f8a74e1fb9e8a8ULL)) return visit.template operator()<types::TradeRoute>();
    if (matches(0x4c46d4cc46211e2aULL, 0xbc83b3e4ffd129b9ULL)) return visit.template operator()<types::PotentialTradeRoute>();
    if (matches(0x4735e437a06020a3ULL, 0x67ad3324b6431193ULL)) return visit.template operator()<types::Unit>();
    if (matches(0x4dc038f94692ad40ULL, 0x43d82fc6fcbda890ULL)) return visit.template operator()<types::UnitDeath>();
    if (matches(0x41ea25c94cc798deULL, 0xf7dc5fc25faaad8aULL)) return visit.template operator()<types::Congress>();
    throw std::runtime_error("unknown GameEffects object GUID");
}

template<class T, class Codec, class Call>
void withCatalogs(const Codec& codec, Call call) {
    if constexpr (std::is_same_v<T, types::Alliance>) call(required(codec.alliances));
    else if constexpr (std::is_same_v<T, types::Belief>) call(required(codec.beliefs), required(codec.religions));
    else if constexpr (std::is_same_v<T, types::Improvement>) call(required(codec.improvements));
    else if constexpr (std::is_same_v<T, types::UnitDeath>) call(codec.units, codec.districts);
    else call();
}

GameEffects::ObjectPool& checkedPool(const Simulation::Modifiers::Events::ObjectStream* codec,
                                     GameEffects::Instance& effects) {
    if (&required(codec).objects.pool != &effects.pool())
        throw std::logic_error("GameEffects stream uses a different object pool");
    return effects.pool();
}
}

// Linux XP2 RVA 0x23f4d70
OStream& operator<<(OStream& out, const ModifierObjectReference& object) {
    const auto owner = std::dynamic_pointer_cast<types::ModifierObject>(object);
    if (object && !owner) throw std::logic_error("invalid GameEffects object");
    const bool present = owner && !owner->temporary;
    wire::Write(out.bytes, present);
    if (!present) return out;
    wire::Write(out.bytes, std::uint8_t{1});
    const auto type = object->GetTypeId();
    for (auto byte : object->GetTypeId().bytes) wire::Write(out.bytes, byte);
    const auto& codec = required(out.objects);
    dispatchObject(type, [&]<class T>() {
        if constexpr (std::is_same_v<T, types::City>) tags::Save(out, object, tags::CityObject_t{});
        else if constexpr (std::is_same_v<T, types::Governor>) tags::Save(out, object, tags::GovernorObject_t{});
        else {
            const auto owner = std::static_pointer_cast<T>(object);
            if constexpr (std::is_same_v<T, types::Emergency>)
                codec.Write(out.bytes, owner, required(codec.emergencies));
            else withCatalogs<T>(codec, [&](const auto&... tables) { codec.Write(out.bytes, owner, tables...); });
        }
    });
    return out;
}

// Linux XP2 RVA 0x23f61d0
IStream& operator>>(IStream& in, ModifierObjectReference& object) {
    /* XP2 assembly
    0x23f61d0: push   r15
    0x23f61d2: push   r14
    0x23f61d4: push   rbx
    0x23f61d5: sub    rsp,0x60
    0x23f61d9: mov    rbx,rsi
    0x23f61dc: mov    r14,rdi
    0x23f61df: mov    BYTE PTR [rsp+0x47],0x0
    0x23f61e4: lea    rsi,[rsp+0x47]
    0x23f61e9: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x23f61ee: cmp    BYTE PTR [rsp+0x47],0x0
    0x23f61f3: je     23f6daa
    0x23f61f9: mov    BYTE PTR [rsp+0x5b],0x0
    0x23f61fe: lea    rsi,[rsp+0x5b]
    0x23f6203: mov    rdi,r14
    0x23f6206: call   1f28600 <Serialization::IStream& Serialization::IStream::operator>><unsigned char>(unsigned char&)@plt>
    0x23f620b: lea    rsi,[rsp+0x48]
    0x23f6210: mov    rdi,r14
    0x23f6213: call   1f29f10 <Serialization::operator>>(Serialization::IStream&, Types::guid_t&)@plt>
    0x23f6218: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f621d: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6222: movabs rdx,0x4bd97c56691227ab
    0x23f622c: movabs rcx,0x9d66752b9d720ab1
    0x23f6236: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f623b: test   al,al
    0x23f623d: je     23f62bd
    0x23f623f: xorps  xmm0,xmm0
    0x23f6242: movaps XMMWORD PTR [rsp],xmm0
    0x23f6246: mov    rsi,rsp
    0x23f6249: mov    rdi,r14
    0x23f624c: call   1f53120 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Alliance>&)@plt>
    0x23f6251: mov    rax,QWORD PTR [rsp]
    0x23f6255: mov    QWORD PTR [rsp+0x20],rax
    0x23f625a: mov    rax,QWORD PTR [rsp+0x8]
    0x23f625f: mov    QWORD PTR [rsp+0x28],rax
    0x23f6264: test   rax,rax
    0x23f6267: je     23f6272
    0x23f6269: lock add QWORD PTR [rax+0x8],0x1
    0x23f6272: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6277: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f627c: xorps  xmm0,xmm0
    0x23f627f: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6284: mov    rdx,QWORD PTR [rbx]
    0x23f6287: mov    QWORD PTR [rsp+0x10],rdx
    0x23f628c: mov    QWORD PTR [rbx],rax
    0x23f628f: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6293: mov    QWORD PTR [rsp+0x18],rax
    0x23f6298: mov    QWORD PTR [rbx+0x8],rcx
    0x23f629c: lea    rdi,[rsp+0x10]
    0x23f62a1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f62a6: lea    rdi,[rsp+0x20]
    0x23f62ab: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f62b0: mov    rdi,rsp
    0x23f62b3: call   1e32150 <std::__1::shared_ptr<GameEffects::Objects::Alliance>::~shared_ptr()@plt>
    0x23f62b8: jmp    23f6dde
    0x23f62bd: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f62c2: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f62c7: movabs rdx,0x4be91ded3cdd3a5c
    0x23f62d1: movabs rcx,0xbb221a995c3eb5bf
    0x23f62db: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f62e0: test   al,al
    0x23f62e2: je     23f6362
    0x23f62e4: xorps  xmm0,xmm0
    0x23f62e7: movaps XMMWORD PTR [rsp],xmm0
    0x23f62eb: mov    rsi,rsp
    0x23f62ee: mov    rdi,r14
    0x23f62f1: call   1e015f0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::ArtifactExtraction>&)@plt>
    0x23f62f6: mov    rax,QWORD PTR [rsp]
    0x23f62fa: mov    QWORD PTR [rsp+0x20],rax
    0x23f62ff: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6304: mov    QWORD PTR [rsp+0x28],rax
    0x23f6309: test   rax,rax
    0x23f630c: je     23f6317
    0x23f630e: lock add QWORD PTR [rax+0x8],0x1
    0x23f6317: mov    rax,QWORD PTR [rsp+0x20]
    0x23f631c: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6321: xorps  xmm0,xmm0
    0x23f6324: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6329: mov    rdx,QWORD PTR [rbx]
    0x23f632c: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6331: mov    QWORD PTR [rbx],rax
    0x23f6334: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6338: mov    QWORD PTR [rsp+0x18],rax
    0x23f633d: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6341: lea    rdi,[rsp+0x10]
    0x23f6346: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f634b: lea    rdi,[rsp+0x20]
    0x23f6350: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6355: mov    rdi,rsp
    0x23f6358: call   1f5baa0 <std::__1::shared_ptr<GameEffects::Objects::ArtifactExtraction>::~shared_ptr()@plt>
    0x23f635d: jmp    23f6dde
    0x23f6362: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6367: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f636c: movabs rdx,0x4d5f3ad18f769784
    0x23f6376: movabs rcx,0x601797ef21c756a5
    0x23f6380: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6385: test   al,al
    0x23f6387: je     23f6399
    0x23f6389: mov    rdi,r14
    0x23f638c: mov    rsi,rbx
    0x23f638f: call   1eb3910 <GameEffects::Serialization::Load(Serialization::IStream&, std::__1::shared_ptr<GameEffects::IModifierObject>&, GameEffects::Serialization::CityObject_t)@plt>
    0x23f6394: jmp    23f6dde
    0x23f6399: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f639e: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f63a3: movabs rdx,0x4c43871eb814801d
    0x23f63ad: movabs rcx,0xf0f1f9cec1cf0384
    0x23f63b7: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f63bc: test   al,al
    0x23f63be: je     23f646a
    0x23f63c4: mov    DWORD PTR [rsp+0x20],0x0
    0x23f63cc: lea    rsi,[rsp+0x20]
    0x23f63d1: mov    rdi,r14
    0x23f63d4: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f63d9: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x23f63e1: mov    DWORD PTR [rsp+0x3c],0xffffffff
    0x23f63e9: lea    rsi,[rsp+0x40]
    0x23f63ee: mov    rdi,r14
    0x23f63f1: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23f63f6: lea    rsi,[rsp+0x3c]
    0x23f63fb: mov    rdi,r14
    0x23f63fe: call   1f904b0 <Serialization::operator>>(Serialization::IStream&, GameCore::CivicTypes&)@plt>
    0x23f6403: mov    edi,DWORD PTR [rsp+0x40]
    0x23f6407: cmp    edi,0xffffffff
    0x23f640a: je     23f6daa
    0x23f6410: cmp    edi,0x41
    0x23f6413: jge    23f6daa
    0x23f6419: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23f641e: mov    edx,DWORD PTR [rsp+0x3c]
    0x23f6422: mov    r15,rsp
    0x23f6425: mov    rdi,r15
    0x23f6428: mov    rsi,rax
    0x23f642b: call   1e53390 <GameEffects::MakeObject(GameCore::Player::Instance const*, GameCore::CivicTypes)@plt>
    0x23f6430: mov    rax,QWORD PTR [rsp]
    0x23f6434: mov    rcx,QWORD PTR [rsp+0x8]
    0x23f6439: xorps  xmm0,xmm0
    0x23f643c: movaps XMMWORD PTR [rsp],xmm0
    0x23f6440: mov    rdx,QWORD PTR [rbx]
    0x23f6443: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6448: mov    QWORD PTR [rbx],rax
    0x23f644b: mov    rax,QWORD PTR [rbx+0x8]
    0x23f644f: mov    QWORD PTR [rsp+0x18],rax
    0x23f6454: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6458: lea    rdi,[rsp+0x10]
    0x23f645d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6462: mov    rdi,r15
    0x23f6465: jmp    23f6dd9
    0x23f646a: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f646f: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6474: movabs rdx,0x44146d4f8e47cb11
    0x23f647e: movabs rcx,0xc2d31d316f46c2ab
    0x23f6488: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f648d: test   al,al
    0x23f648f: je     23f650f
    0x23f6491: xorps  xmm0,xmm0
    0x23f6494: movaps XMMWORD PTR [rsp],xmm0
    0x23f6498: mov    rsi,rsp
    0x23f649b: mov    rdi,r14
    0x23f649e: call   1e42b30 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::District>&)@plt>
    0x23f64a3: mov    rax,QWORD PTR [rsp]
    0x23f64a7: mov    QWORD PTR [rsp+0x20],rax
    0x23f64ac: mov    rax,QWORD PTR [rsp+0x8]
    0x23f64b1: mov    QWORD PTR [rsp+0x28],rax
    0x23f64b6: test   rax,rax
    0x23f64b9: je     23f64c4
    0x23f64bb: lock add QWORD PTR [rax+0x8],0x1
    0x23f64c4: mov    rax,QWORD PTR [rsp+0x20]
    0x23f64c9: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f64ce: xorps  xmm0,xmm0
    0x23f64d1: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f64d6: mov    rdx,QWORD PTR [rbx]
    0x23f64d9: mov    QWORD PTR [rsp+0x10],rdx
    0x23f64de: mov    QWORD PTR [rbx],rax
    0x23f64e1: mov    rax,QWORD PTR [rbx+0x8]
    0x23f64e5: mov    QWORD PTR [rsp+0x18],rax
    0x23f64ea: mov    QWORD PTR [rbx+0x8],rcx
    0x23f64ee: lea    rdi,[rsp+0x10]
    0x23f64f3: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f64f8: lea    rdi,[rsp+0x20]
    0x23f64fd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6502: mov    rdi,rsp
    0x23f6505: call   1eb1850 <std::__1::shared_ptr<GameEffects::Objects::District>::~shared_ptr()@plt>
    0x23f650a: jmp    23f6dde
    0x23f650f: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6514: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6519: movabs rdx,0x45187211a832001b
    0x23f6523: movabs rcx,0x45d5b4a0d8bd9389
    0x23f652d: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6532: test   al,al
    0x23f6534: je     23f65b4
    0x23f6536: xorps  xmm0,xmm0
    0x23f6539: movaps XMMWORD PTR [rsp],xmm0
    0x23f653d: mov    rsi,rsp
    0x23f6540: mov    rdi,r14
    0x23f6543: call   1fa92a0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Emergency>&)@plt>
    0x23f6548: mov    rax,QWORD PTR [rsp]
    0x23f654c: mov    QWORD PTR [rsp+0x20],rax
    0x23f6551: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6556: mov    QWORD PTR [rsp+0x28],rax
    0x23f655b: test   rax,rax
    0x23f655e: je     23f6569
    0x23f6560: lock add QWORD PTR [rax+0x8],0x1
    0x23f6569: mov    rax,QWORD PTR [rsp+0x20]
    0x23f656e: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6573: xorps  xmm0,xmm0
    0x23f6576: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f657b: mov    rdx,QWORD PTR [rbx]
    0x23f657e: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6583: mov    QWORD PTR [rbx],rax
    0x23f6586: mov    rax,QWORD PTR [rbx+0x8]
    0x23f658a: mov    QWORD PTR [rsp+0x18],rax
    0x23f658f: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6593: lea    rdi,[rsp+0x10]
    0x23f6598: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f659d: lea    rdi,[rsp+0x20]
    0x23f65a2: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f65a7: mov    rdi,rsp
    0x23f65aa: call   1e37cc0 <std::__1::shared_ptr<GameEffects::Objects::Emergency>::~shared_ptr()@plt>
    0x23f65af: jmp    23f6dde
    0x23f65b4: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f65b9: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f65be: movabs rdx,0x443a48e2c7d95be2
    0x23f65c8: movabs rcx,0xedce29f9916d4987
    0x23f65d2: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f65d7: test   al,al
    0x23f65d9: je     23f6659
    0x23f65db: xorps  xmm0,xmm0
    0x23f65de: movaps XMMWORD PTR [rsp],xmm0
    0x23f65e2: mov    rsi,rsp
    0x23f65e5: mov    rdi,r14
    0x23f65e8: call   1ef12a0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Game>&)@plt>
    0x23f65ed: mov    rax,QWORD PTR [rsp]
    0x23f65f1: mov    QWORD PTR [rsp+0x20],rax
    0x23f65f6: mov    rax,QWORD PTR [rsp+0x8]
    0x23f65fb: mov    QWORD PTR [rsp+0x28],rax
    0x23f6600: test   rax,rax
    0x23f6603: je     23f660e
    0x23f6605: lock add QWORD PTR [rax+0x8],0x1
    0x23f660e: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6613: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6618: xorps  xmm0,xmm0
    0x23f661b: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6620: mov    rdx,QWORD PTR [rbx]
    0x23f6623: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6628: mov    QWORD PTR [rbx],rax
    0x23f662b: mov    rax,QWORD PTR [rbx+0x8]
    0x23f662f: mov    QWORD PTR [rsp+0x18],rax
    0x23f6634: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6638: lea    rdi,[rsp+0x10]
    0x23f663d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6642: lea    rdi,[rsp+0x20]
    0x23f6647: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f664c: mov    rdi,rsp
    0x23f664f: call   1eb27b0 <std::__1::shared_ptr<GameEffects::Objects::Game>::~shared_ptr()@plt>
    0x23f6654: jmp    23f6dde
    0x23f6659: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f665e: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6663: movabs rdx,0x48fd2c5c7dbd33e7
    0x23f666d: movabs rcx,0x4415235462b81eb2
    0x23f6677: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f667c: test   al,al
    0x23f667e: je     23f66f1
    0x23f6680: mov    DWORD PTR [rsp+0x20],0x0
    0x23f6688: lea    rsi,[rsp+0x20]
    0x23f668d: mov    rdi,r14
    0x23f6690: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f6695: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x23f669d: mov    DWORD PTR [rsp+0x3c],0xffffffff
    0x23f66a5: lea    rsi,[rsp+0x40]
    0x23f66aa: mov    rdi,r14
    0x23f66ad: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23f66b2: lea    rsi,[rsp+0x3c]
    0x23f66b7: mov    rdi,r14
    0x23f66ba: call   1efd830 <Serialization::operator>>(Serialization::IStream&, GameCore::GovernmentTypes&)@plt>
    0x23f66bf: mov    edi,DWORD PTR [rsp+0x40]
    0x23f66c3: cmp    edi,0xffffffff
    0x23f66c6: je     23f6daa
    0x23f66cc: cmp    edi,0x41
    0x23f66cf: jge    23f6daa
    0x23f66d5: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23f66da: mov    edx,DWORD PTR [rsp+0x3c]
    0x23f66de: mov    r15,rsp
    0x23f66e1: mov    rdi,r15
    0x23f66e4: mov    rsi,rax
    0x23f66e7: call   1f59100 <GameEffects::MakeObject(GameCore::Player::Instance const*, GameCore::GovernmentTypes)@plt>
    0x23f66ec: jmp    23f6430
    0x23f66f1: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f66f6: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f66fb: movabs rdx,0x489a04f81946c807
    0x23f6705: movabs rcx,0x23339b1b7e8ae689
    0x23f670f: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6714: test   al,al
    0x23f6716: je     23f6728
    0x23f6718: mov    rdi,r14
    0x23f671b: mov    rsi,rbx
    0x23f671e: call   1e45510 <GameEffects::Serialization::Load(Serialization::IStream&, std::__1::shared_ptr<GameEffects::IModifierObject>&, GameEffects::Serialization::GovernorObject_t)@plt>
    0x23f6723: jmp    23f6dde
    0x23f6728: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f672d: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6732: movabs rdx,0x451ad7781fac5e3a
    0x23f673c: movabs rcx,0x190e6e0cea11a2a7
    0x23f6746: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f674b: test   al,al
    0x23f674d: je     23f67cd
    0x23f674f: xorps  xmm0,xmm0
    0x23f6752: movaps XMMWORD PTR [rsp],xmm0
    0x23f6756: mov    rsi,rsp
    0x23f6759: mov    rdi,r14
    0x23f675c: call   1f07ff0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Improvement>&)@plt>
    0x23f6761: mov    rax,QWORD PTR [rsp]
    0x23f6765: mov    QWORD PTR [rsp+0x20],rax
    0x23f676a: mov    rax,QWORD PTR [rsp+0x8]
    0x23f676f: mov    QWORD PTR [rsp+0x28],rax
    0x23f6774: test   rax,rax
    0x23f6777: je     23f6782
    0x23f6779: lock add QWORD PTR [rax+0x8],0x1
    0x23f6782: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6787: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f678c: xorps  xmm0,xmm0
    0x23f678f: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6794: mov    rdx,QWORD PTR [rbx]
    0x23f6797: mov    QWORD PTR [rsp+0x10],rdx
    0x23f679c: mov    QWORD PTR [rbx],rax
    0x23f679f: mov    rax,QWORD PTR [rbx+0x8]
    0x23f67a3: mov    QWORD PTR [rsp+0x18],rax
    0x23f67a8: mov    QWORD PTR [rbx+0x8],rcx
    0x23f67ac: lea    rdi,[rsp+0x10]
    0x23f67b1: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f67b6: lea    rdi,[rsp+0x20]
    0x23f67bb: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f67c0: mov    rdi,rsp
    0x23f67c3: call   1e17b40 <std::__1::shared_ptr<GameEffects::Objects::Improvement>::~shared_ptr()@plt>
    0x23f67c8: jmp    23f6dde
    0x23f67cd: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f67d2: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f67d7: movabs rdx,0x423a26ae6b60bc36
    0x23f67e1: movabs rcx,0x4d0d7b8c8a2240bc
    0x23f67eb: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f67f0: test   al,al
    0x23f67f2: je     23f6872
    0x23f67f4: xorps  xmm0,xmm0
    0x23f67f7: movaps XMMWORD PTR [rsp],xmm0
    0x23f67fb: mov    rsi,rsp
    0x23f67fe: mov    rdi,r14
    0x23f6801: call   1ee6990 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Player>&)@plt>
    0x23f6806: mov    rax,QWORD PTR [rsp]
    0x23f680a: mov    QWORD PTR [rsp+0x20],rax
    0x23f680f: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6814: mov    QWORD PTR [rsp+0x28],rax
    0x23f6819: test   rax,rax
    0x23f681c: je     23f6827
    0x23f681e: lock add QWORD PTR [rax+0x8],0x1
    0x23f6827: mov    rax,QWORD PTR [rsp+0x20]
    0x23f682c: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6831: xorps  xmm0,xmm0
    0x23f6834: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6839: mov    rdx,QWORD PTR [rbx]
    0x23f683c: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6841: mov    QWORD PTR [rbx],rax
    0x23f6844: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6848: mov    QWORD PTR [rsp+0x18],rax
    0x23f684d: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6851: lea    rdi,[rsp+0x10]
    0x23f6856: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f685b: lea    rdi,[rsp+0x20]
    0x23f6860: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6865: mov    rdi,rsp
    0x23f6868: call   1e337a0 <std::__1::shared_ptr<GameEffects::Objects::Player>::~shared_ptr()@plt>
    0x23f686d: jmp    23f6dde
    0x23f6872: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6877: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f687c: movabs rdx,0x46291c1b6442c1d8
    0x23f6886: movabs rcx,0x4c948b6d5b5fafaf
    0x23f6890: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6895: test   al,al
    0x23f6897: je     23f690a
    0x23f6899: mov    DWORD PTR [rsp+0x20],0x0
    0x23f68a1: lea    rsi,[rsp+0x20]
    0x23f68a6: mov    rdi,r14
    0x23f68a9: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f68ae: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x23f68b6: mov    DWORD PTR [rsp+0x3c],0xffffffff
    0x23f68be: lea    rsi,[rsp+0x40]
    0x23f68c3: mov    rdi,r14
    0x23f68c6: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23f68cb: lea    rsi,[rsp+0x3c]
    0x23f68d0: mov    rdi,r14
    0x23f68d3: call   1f58af0 <Serialization::operator>>(Serialization::IStream&, GameCore::PolicyTypes&)@plt>
    0x23f68d8: mov    edi,DWORD PTR [rsp+0x40]
    0x23f68dc: cmp    edi,0xffffffff
    0x23f68df: je     23f6daa
    0x23f68e5: cmp    edi,0x41
    0x23f68e8: jge    23f6daa
    0x23f68ee: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23f68f3: mov    edx,DWORD PTR [rsp+0x3c]
    0x23f68f7: mov    r15,rsp
    0x23f68fa: mov    rdi,r15
    0x23f68fd: mov    rsi,rax
    0x23f6900: call   1e65450 <GameEffects::MakeObject(GameCore::Player::Instance const*, GameCore::PolicyTypes)@plt>
    0x23f6905: jmp    23f6430
    0x23f690a: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f690f: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6914: movabs rdx,0x4b724d95b017aa0a
    0x23f691e: movabs rcx,0x1f2739f7dcfa7387
    0x23f6928: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f692d: test   al,al
    0x23f692f: je     23f69a2
    0x23f6931: mov    DWORD PTR [rsp+0x20],0x0
    0x23f6939: lea    rsi,[rsp+0x20]
    0x23f693e: mov    rdi,r14
    0x23f6941: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f6946: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x23f694e: mov    DWORD PTR [rsp+0x3c],0xffffffff
    0x23f6956: lea    rsi,[rsp+0x40]
    0x23f695b: mov    rdi,r14
    0x23f695e: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23f6963: lea    rsi,[rsp+0x3c]
    0x23f6968: mov    rdi,r14
    0x23f696b: call   1f29a10 <Serialization::operator>>(Serialization::IStream&, GameCore::TechTypes&)@plt>
    0x23f6970: mov    edi,DWORD PTR [rsp+0x40]
    0x23f6974: cmp    edi,0xffffffff
    0x23f6977: je     23f6daa
    0x23f697d: cmp    edi,0x41
    0x23f6980: jge    23f6daa
    0x23f6986: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23f698b: mov    edx,DWORD PTR [rsp+0x3c]
    0x23f698f: mov    r15,rsp
    0x23f6992: mov    rdi,r15
    0x23f6995: mov    rsi,rax
    0x23f6998: call   1ef73a0 <GameEffects::MakeObject(GameCore::Player::Instance const*, GameCore::TechTypes)@plt>
    0x23f699d: jmp    23f6430
    0x23f69a2: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f69a7: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f69ac: movabs rdx,0x41931abcce553169
    0x23f69b6: movabs rcx,0xea8d5479e1001297
    0x23f69c0: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f69c5: test   al,al
    0x23f69c7: je     23f6a47
    0x23f69c9: xorps  xmm0,xmm0
    0x23f69cc: movaps XMMWORD PTR [rsp],xmm0
    0x23f69d0: mov    rsi,rsp
    0x23f69d3: mov    rdi,r14
    0x23f69d6: call   1e76be0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Team>&)@plt>
    0x23f69db: mov    rax,QWORD PTR [rsp]
    0x23f69df: mov    QWORD PTR [rsp+0x20],rax
    0x23f69e4: mov    rax,QWORD PTR [rsp+0x8]
    0x23f69e9: mov    QWORD PTR [rsp+0x28],rax
    0x23f69ee: test   rax,rax
    0x23f69f1: je     23f69fc
    0x23f69f3: lock add QWORD PTR [rax+0x8],0x1
    0x23f69fc: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6a01: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6a06: xorps  xmm0,xmm0
    0x23f6a09: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6a0e: mov    rdx,QWORD PTR [rbx]
    0x23f6a11: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6a16: mov    QWORD PTR [rbx],rax
    0x23f6a19: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6a1d: mov    QWORD PTR [rsp+0x18],rax
    0x23f6a22: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6a26: lea    rdi,[rsp+0x10]
    0x23f6a2b: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6a30: lea    rdi,[rsp+0x20]
    0x23f6a35: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6a3a: mov    rdi,rsp
    0x23f6a3d: call   1e8abb0 <std::__1::shared_ptr<GameEffects::Objects::Team>::~shared_ptr()@plt>
    0x23f6a42: jmp    23f6dde
    0x23f6a47: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6a4c: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6a51: movabs rdx,0x4d1cf52e47106d84
    0x23f6a5b: movabs rcx,0xd6f8a74e1fb9e8a8
    0x23f6a65: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6a6a: test   al,al
    0x23f6a6c: je     23f6aec
    0x23f6a6e: xorps  xmm0,xmm0
    0x23f6a71: movaps XMMWORD PTR [rsp],xmm0
    0x23f6a75: mov    rsi,rsp
    0x23f6a78: mov    rdi,r14
    0x23f6a7b: call   1f550d0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::TradeRoute>&)@plt>
    0x23f6a80: mov    rax,QWORD PTR [rsp]
    0x23f6a84: mov    QWORD PTR [rsp+0x20],rax
    0x23f6a89: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6a8e: mov    QWORD PTR [rsp+0x28],rax
    0x23f6a93: test   rax,rax
    0x23f6a96: je     23f6aa1
    0x23f6a98: lock add QWORD PTR [rax+0x8],0x1
    0x23f6aa1: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6aa6: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6aab: xorps  xmm0,xmm0
    0x23f6aae: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6ab3: mov    rdx,QWORD PTR [rbx]
    0x23f6ab6: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6abb: mov    QWORD PTR [rbx],rax
    0x23f6abe: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6ac2: mov    QWORD PTR [rsp+0x18],rax
    0x23f6ac7: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6acb: lea    rdi,[rsp+0x10]
    0x23f6ad0: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6ad5: lea    rdi,[rsp+0x20]
    0x23f6ada: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6adf: mov    rdi,rsp
    0x23f6ae2: call   1e6dd60 <std::__1::shared_ptr<GameEffects::Objects::TradeRoute>::~shared_ptr()@plt>
    0x23f6ae7: jmp    23f6dde
    0x23f6aec: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6af1: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6af6: movabs rdx,0x4735e437a06020a3
    0x23f6b00: movabs rcx,0x67ad3324b6431193
    0x23f6b0a: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6b0f: test   al,al
    0x23f6b11: je     23f6b91
    0x23f6b13: xorps  xmm0,xmm0
    0x23f6b16: movaps XMMWORD PTR [rsp],xmm0
    0x23f6b1a: mov    rsi,rsp
    0x23f6b1d: mov    rdi,r14
    0x23f6b20: call   1e3e980 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Unit>&)@plt>
    0x23f6b25: mov    rax,QWORD PTR [rsp]
    0x23f6b29: mov    QWORD PTR [rsp+0x20],rax
    0x23f6b2e: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6b33: mov    QWORD PTR [rsp+0x28],rax
    0x23f6b38: test   rax,rax
    0x23f6b3b: je     23f6b46
    0x23f6b3d: lock add QWORD PTR [rax+0x8],0x1
    0x23f6b46: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6b4b: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6b50: xorps  xmm0,xmm0
    0x23f6b53: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6b58: mov    rdx,QWORD PTR [rbx]
    0x23f6b5b: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6b60: mov    QWORD PTR [rbx],rax
    0x23f6b63: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6b67: mov    QWORD PTR [rsp+0x18],rax
    0x23f6b6c: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6b70: lea    rdi,[rsp+0x10]
    0x23f6b75: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6b7a: lea    rdi,[rsp+0x20]
    0x23f6b7f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6b84: mov    rdi,rsp
    0x23f6b87: call   1f23bd0 <std::__1::shared_ptr<GameEffects::Objects::Unit>::~shared_ptr()@plt>
    0x23f6b8c: jmp    23f6dde
    0x23f6b91: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6b96: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6b9b: movabs rdx,0x4b605a7ec7defcd7
    0x23f6ba5: movabs rcx,0x23e44c19c0179f9c
    0x23f6baf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6bb4: test   al,al
    0x23f6bb6: je     23f6c4d
    0x23f6bbc: mov    DWORD PTR [rsp+0x20],0x0
    0x23f6bc4: lea    rsi,[rsp+0x20]
    0x23f6bc9: mov    rdi,r14
    0x23f6bcc: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f6bd1: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x23f6bd9: mov    DWORD PTR [rsp+0x3c],0x0
    0x23f6be1: mov    DWORD PTR [rsp+0x5c],0xffffffff
    0x23f6be9: lea    rsi,[rsp+0x40]
    0x23f6bee: mov    rdi,r14
    0x23f6bf1: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23f6bf6: lea    rsi,[rsp+0x3c]
    0x23f6bfb: mov    rdi,r14
    0x23f6bfe: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f6c03: lea    rsi,[rsp+0x5c]
    0x23f6c08: mov    rdi,r14
    0x23f6c0b: call   1e13460 <Serialization::operator>>(Serialization::IStream&, GameCore::UnitAbilityTypes&)@plt>
    0x23f6c10: mov    edi,DWORD PTR [rsp+0x40]
    0x23f6c14: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23f6c19: mov    rdi,rax
    0x23f6c1c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23f6c21: mov    esi,DWORD PTR [rsp+0x3c]
    0x23f6c25: mov    rdi,rax
    0x23f6c28: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x23f6c2d: test   rax,rax
    0x23f6c30: je     23f6daa
    0x23f6c36: mov    edx,DWORD PTR [rsp+0x5c]
    0x23f6c3a: mov    r15,rsp
    0x23f6c3d: mov    rdi,r15
    0x23f6c40: mov    rsi,rax
    0x23f6c43: call   1e89190 <GameEffects::MakeObject(GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes)@plt>
    0x23f6c48: jmp    23f6430
    0x23f6c4d: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6c52: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6c57: movabs rdx,0x4dc038f94692ad40
    0x23f6c61: movabs rcx,0x43d82fc6fcbda890
    0x23f6c6b: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6c70: test   al,al
    0x23f6c72: je     23f6cf2
    0x23f6c74: xorps  xmm0,xmm0
    0x23f6c77: movaps XMMWORD PTR [rsp],xmm0
    0x23f6c7b: mov    rsi,rsp
    0x23f6c7e: mov    rdi,r14
    0x23f6c81: call   1f625c0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::UnitDeath>&)@plt>
    0x23f6c86: mov    rax,QWORD PTR [rsp]
    0x23f6c8a: mov    QWORD PTR [rsp+0x20],rax
    0x23f6c8f: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6c94: mov    QWORD PTR [rsp+0x28],rax
    0x23f6c99: test   rax,rax
    0x23f6c9c: je     23f6ca7
    0x23f6c9e: lock add QWORD PTR [rax+0x8],0x1
    0x23f6ca7: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6cac: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6cb1: xorps  xmm0,xmm0
    0x23f6cb4: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6cb9: mov    rdx,QWORD PTR [rbx]
    0x23f6cbc: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6cc1: mov    QWORD PTR [rbx],rax
    0x23f6cc4: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6cc8: mov    QWORD PTR [rsp+0x18],rax
    0x23f6ccd: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6cd1: lea    rdi,[rsp+0x10]
    0x23f6cd6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6cdb: lea    rdi,[rsp+0x20]
    0x23f6ce0: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6ce5: mov    rdi,rsp
    0x23f6ce8: call   1f2a440 <std::__1::shared_ptr<GameEffects::Objects::UnitDeath>::~shared_ptr()@plt>
    0x23f6ced: jmp    23f6dde
    0x23f6cf2: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6cf7: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6cfc: movabs rdx,0x49bd01aaa287748a
    0x23f6d06: movabs rcx,0x2586154546ae2aa2
    0x23f6d10: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6d15: test   al,al
    0x23f6d17: je     23f6deb
    0x23f6d1d: mov    DWORD PTR [rsp+0x20],0x0
    0x23f6d25: lea    rsi,[rsp+0x20]
    0x23f6d2a: mov    rdi,r14
    0x23f6d2d: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f6d32: mov    DWORD PTR [rsp+0x40],0xffffffff
    0x23f6d3a: mov    DWORD PTR [rsp+0x3c],0x0
    0x23f6d42: mov    DWORD PTR [rsp+0x5c],0xffffffff
    0x23f6d4a: lea    rsi,[rsp+0x40]
    0x23f6d4f: mov    rdi,r14
    0x23f6d52: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x23f6d57: lea    rsi,[rsp+0x3c]
    0x23f6d5c: mov    rdi,r14
    0x23f6d5f: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f6d64: lea    rsi,[rsp+0x5c]
    0x23f6d69: mov    rdi,r14
    0x23f6d6c: call   1f0a1d0 <Serialization::operator>>(Serialization::IStream&, GameCore::UnitPromotionTypes&)@plt>
    0x23f6d71: mov    edi,DWORD PTR [rsp+0x40]
    0x23f6d75: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x23f6d7a: mov    rdi,rax
    0x23f6d7d: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x23f6d82: mov    esi,DWORD PTR [rsp+0x3c]
    0x23f6d86: mov    rdi,rax
    0x23f6d89: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x23f6d8e: test   rax,rax
    0x23f6d91: je     23f6daa
    0x23f6d93: mov    edx,DWORD PTR [rsp+0x5c]
    0x23f6d97: mov    r15,rsp
    0x23f6d9a: mov    rdi,r15
    0x23f6d9d: mov    rsi,rax
    0x23f6da0: call   1f29010 <GameEffects::MakeObject(GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)@plt>
    0x23f6da5: jmp    23f6430
    0x23f6daa: xorps  xmm0,xmm0
    0x23f6dad: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x23f6db2: mov    rax,QWORD PTR [rsp+0x10]
    0x23f6db7: mov    rcx,QWORD PTR [rbx]
    0x23f6dba: mov    QWORD PTR [rsp+0x10],rcx
    0x23f6dbf: mov    QWORD PTR [rbx],rax
    0x23f6dc2: mov    rax,QWORD PTR [rsp+0x18]
    0x23f6dc7: mov    rcx,QWORD PTR [rbx+0x8]
    0x23f6dcb: mov    QWORD PTR [rsp+0x18],rcx
    0x23f6dd0: mov    QWORD PTR [rbx+0x8],rax
    0x23f6dd4: lea    rdi,[rsp+0x10]
    0x23f6dd9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6dde: mov    rax,r14
    0x23f6de1: add    rsp,0x60
    0x23f6de5: pop    rbx
    0x23f6de6: pop    r14
    0x23f6de8: pop    r15
    0x23f6dea: ret
    0x23f6deb: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6df0: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6df5: movabs rdx,0x4345c3b50983574e
    0x23f6dff: movabs rcx,0x97665b84749f5abf
    0x23f6e09: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6e0e: test   al,al
    0x23f6e10: je     23f6e90
    0x23f6e12: xorps  xmm0,xmm0
    0x23f6e15: movaps XMMWORD PTR [rsp],xmm0
    0x23f6e19: mov    rsi,rsp
    0x23f6e1c: mov    rdi,r14
    0x23f6e1f: call   1f8c820 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Belief>&)@plt>
    0x23f6e24: mov    rax,QWORD PTR [rsp]
    0x23f6e28: mov    QWORD PTR [rsp+0x20],rax
    0x23f6e2d: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6e32: mov    QWORD PTR [rsp+0x28],rax
    0x23f6e37: test   rax,rax
    0x23f6e3a: je     23f6e45
    0x23f6e3c: lock add QWORD PTR [rax+0x8],0x1
    0x23f6e45: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6e4a: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6e4f: xorps  xmm0,xmm0
    0x23f6e52: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6e57: mov    rdx,QWORD PTR [rbx]
    0x23f6e5a: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6e5f: mov    QWORD PTR [rbx],rax
    0x23f6e62: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6e66: mov    QWORD PTR [rsp+0x18],rax
    0x23f6e6b: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6e6f: lea    rdi,[rsp+0x10]
    0x23f6e74: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6e79: lea    rdi,[rsp+0x20]
    0x23f6e7e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6e83: mov    rdi,rsp
    0x23f6e86: call   1faa070 <std::__1::shared_ptr<GameEffects::Objects::Belief>::~shared_ptr()@plt>
    0x23f6e8b: jmp    23f6dde
    0x23f6e90: mov    rdi,QWORD PTR [rsp+0x48]
    0x23f6e95: mov    rsi,QWORD PTR [rsp+0x50]
    0x23f6e9a: movabs rdx,0x41ea25c94cc798de
    0x23f6ea4: movabs rcx,0xf7dc5fc25faaad8a
    0x23f6eae: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x23f6eb3: test   al,al
    0x23f6eb5: je     23f6dde
    0x23f6ebb: xorps  xmm0,xmm0
    0x23f6ebe: movaps XMMWORD PTR [rsp],xmm0
    0x23f6ec2: mov    rsi,rsp
    0x23f6ec5: mov    rdi,r14
    0x23f6ec8: call   1f66bb0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::Objects::Congress>&)@plt>
    0x23f6ecd: mov    rax,QWORD PTR [rsp]
    0x23f6ed1: mov    QWORD PTR [rsp+0x20],rax
    0x23f6ed6: mov    rax,QWORD PTR [rsp+0x8]
    0x23f6edb: mov    QWORD PTR [rsp+0x28],rax
    0x23f6ee0: test   rax,rax
    0x23f6ee3: je     23f6eee
    0x23f6ee5: lock add QWORD PTR [rax+0x8],0x1
    0x23f6eee: mov    rax,QWORD PTR [rsp+0x20]
    0x23f6ef3: mov    rcx,QWORD PTR [rsp+0x28]
    0x23f6ef8: xorps  xmm0,xmm0
    0x23f6efb: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f6f00: mov    rdx,QWORD PTR [rbx]
    0x23f6f03: mov    QWORD PTR [rsp+0x10],rdx
    0x23f6f08: mov    QWORD PTR [rbx],rax
    0x23f6f0b: mov    rax,QWORD PTR [rbx+0x8]
    0x23f6f0f: mov    QWORD PTR [rsp+0x18],rax
    0x23f6f14: mov    QWORD PTR [rbx+0x8],rcx
    0x23f6f18: lea    rdi,[rsp+0x10]
    0x23f6f1d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6f22: lea    rdi,[rsp+0x20]
    0x23f6f27: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6f2c: mov    rdi,rsp
    0x23f6f2f: call   1f17a60 <std::__1::shared_ptr<GameEffects::Objects::Congress>::~shared_ptr()@plt>
    0x23f6f34: jmp    23f6dde
    0x23f6f39: mov    rbx,rax
    0x23f6f3c: mov    rdi,rsp
    0x23f6f3f: call   1f17a60 <std::__1::shared_ptr<GameEffects::Objects::Congress>::~shared_ptr()@plt>
    0x23f6f44: mov    rdi,rbx
    0x23f6f47: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6f4c: mov    rbx,rax
    0x23f6f4f: mov    rdi,rsp
    0x23f6f52: call   1faa070 <std::__1::shared_ptr<GameEffects::Objects::Belief>::~shared_ptr()@plt>
    0x23f6f57: mov    rdi,rbx
    0x23f6f5a: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6f5f: mov    rbx,rax
    0x23f6f62: mov    rdi,rsp
    0x23f6f65: call   1f2a440 <std::__1::shared_ptr<GameEffects::Objects::UnitDeath>::~shared_ptr()@plt>
    0x23f6f6a: mov    rdi,rbx
    0x23f6f6d: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6f72: mov    rbx,rax
    0x23f6f75: mov    rdi,rsp
    0x23f6f78: call   1f23bd0 <std::__1::shared_ptr<GameEffects::Objects::Unit>::~shared_ptr()@plt>
    0x23f6f7d: mov    rdi,rbx
    0x23f6f80: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6f85: mov    rbx,rax
    0x23f6f88: mov    rdi,rsp
    0x23f6f8b: call   1e6dd60 <std::__1::shared_ptr<GameEffects::Objects::TradeRoute>::~shared_ptr()@plt>
    0x23f6f90: mov    rdi,rbx
    0x23f6f93: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6f98: mov    rbx,rax
    0x23f6f9b: mov    rdi,rsp
    0x23f6f9e: call   1e8abb0 <std::__1::shared_ptr<GameEffects::Objects::Team>::~shared_ptr()@plt>
    0x23f6fa3: mov    rdi,rbx
    0x23f6fa6: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6fab: mov    rbx,rax
    0x23f6fae: mov    rdi,rsp
    0x23f6fb1: call   1e337a0 <std::__1::shared_ptr<GameEffects::Objects::Player>::~shared_ptr()@plt>
    0x23f6fb6: mov    rdi,rbx
    0x23f6fb9: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6fbe: mov    rbx,rax
    0x23f6fc1: mov    rdi,rsp
    0x23f6fc4: call   1e17b40 <std::__1::shared_ptr<GameEffects::Objects::Improvement>::~shared_ptr()@plt>
    0x23f6fc9: mov    rdi,rbx
    0x23f6fcc: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6fd1: mov    rbx,rax
    0x23f6fd4: mov    rdi,rsp
    0x23f6fd7: call   1eb27b0 <std::__1::shared_ptr<GameEffects::Objects::Game>::~shared_ptr()@plt>
    0x23f6fdc: mov    rdi,rbx
    0x23f6fdf: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6fe4: mov    rbx,rax
    0x23f6fe7: mov    rdi,rsp
    0x23f6fea: call   1e37cc0 <std::__1::shared_ptr<GameEffects::Objects::Emergency>::~shared_ptr()@plt>
    0x23f6fef: mov    rdi,rbx
    0x23f6ff2: call   1f76d40 <_Unwind_Resume@plt>
    0x23f6ff7: mov    rbx,rax
    0x23f6ffa: mov    rdi,rsp
    0x23f6ffd: call   1eb1850 <std::__1::shared_ptr<GameEffects::Objects::District>::~shared_ptr()@plt>
    0x23f7002: mov    rdi,rbx
    0x23f7005: call   1f76d40 <_Unwind_Resume@plt>
    0x23f700a: mov    rbx,rax
    0x23f700d: mov    rdi,rsp
    0x23f7010: call   1f5baa0 <std::__1::shared_ptr<GameEffects::Objects::ArtifactExtraction>::~shared_ptr()@plt>
    0x23f7015: mov    rdi,rbx
    0x23f7018: call   1f76d40 <_Unwind_Resume@plt>
    0x23f701d: mov    rbx,rax
    0x23f7020: mov    rdi,rsp
    0x23f7023: call   1e32150 <std::__1::shared_ptr<GameEffects::Objects::Alliance>::~shared_ptr()@plt>
    0x23f7028: mov    rdi,rbx
    0x23f702b: call   1f76d40 <_Unwind_Resume@plt>
    */
    bool present;
    wire::Read(in.bytes, present);
    if (!present) {
        object.reset();
        return in;
    }
    std::uint8_t version;
    wire::Read(in.bytes, version);
    if (version != 1) throw std::runtime_error("unexpected GameEffects object version");
    ObjectTypeId type;
    for (auto& byte : type.bytes) wire::Read(in.bytes, byte);
    const auto& codec = required(in.objects);
    dispatchObject(type, [&]<class T>() {
        if constexpr (std::is_same_v<T, types::City>) tags::Load(in, object, tags::CityObject_t{});
        else if constexpr (std::is_same_v<T, types::Governor>) tags::Load(in, object, tags::GovernorObject_t{});
        else if constexpr (std::is_same_v<T, types::PotentialTradeRoute>) {
            Simulation::Modifiers::Object owner;
            codec.ReadPotentialTradeRoute(in.bytes, owner, required(codec.routes));
            object = std::move(owner);
        } else {
            std::shared_ptr<T> owner;
            if constexpr (std::is_same_v<T, types::Emergency>)
                codec.Read(in.bytes, owner, required(codec.emergencies), required(codec.emergency_store), required(codec.cities));
            else if constexpr (std::is_same_v<T, types::TradeRoute>)
                codec.Read(in.bytes, owner, required(codec.routes));
            else withCatalogs<T>(codec, [&](const auto&... tables) { codec.Read(in.bytes, owner, tables...); });
            object = std::move(owner);
        }
    });
    return in;
}

// Linux XP2 RVA 0x23f4b20
ModifierObjectReferenceList WriteObjectPool(OStream& out, GameEffects::Instance& effects) {
    /* XP2 assembly
    0x23f4b20: push   rbp
    0x23f4b21: push   r15
    0x23f4b23: push   r14
    0x23f4b25: push   r13
    0x23f4b27: push   r12
    0x23f4b29: push   rbx
    0x23f4b2a: sub    rsp,0x58
    0x23f4b2e: mov    r14,rsi
    0x23f4b31: mov    r12,rdi
    0x23f4b34: xorps  xmm0,xmm0
    0x23f4b37: movaps XMMWORD PTR [rsp+0x30],xmm0
    0x23f4b3c: mov    QWORD PTR [rsp+0x40],0x0
    0x23f4b45: lea    rbx,[rip+0xab0c70]        # 2ea57bc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1008c>
    0x23f4b4c: mov    rdi,rbx
    0x23f4b4f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f4b54: lea    rbp,[rsp+0x30]
    0x23f4b59: mov    rdi,rbp
    0x23f4b5c: mov    rsi,rbx
    0x23f4b5f: mov    rdx,rax
    0x23f4b62: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f4b67: mov    rdi,r12
    0x23f4b6a: mov    rsi,rbp
    0x23f4b6d: call   1f103b0 <Serialization::operator<<(Serialization::OStream&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23f4b72: lea    rsi,[rip+0x180b12b]        # 3bffca4 <Instance_CurrentVersion>
    0x23f4b79: mov    rdi,r12
    0x23f4b7c: call   1eb2080 <Serialization::OStream& Serialization::OStream::operator<< <unsigned char>(unsigned char const&)@plt>
    0x23f4b81: lea    rdi,[rip+0x180c950]        # 3c014d8 <s_ObjectPool>
    0x23f4b88: call   1f36790 <GameEffects::ObjectPool::Trim()@plt>
    0x23f4b8d: lea    rdi,[rip+0x180c944]        # 3c014d8 <s_ObjectPool>
    0x23f4b94: call   1e874b0 <GameEffects::ObjectPool::GetObjects()@plt>
    0x23f4b99: mov    rbp,rax
    0x23f4b9c: lea    r15,[rsp+0x10]
    0x23f4ba1: xorps  xmm0,xmm0
    0x23f4ba4: movaps XMMWORD PTR [rsp],xmm0
    0x23f4ba8: mov    QWORD PTR [rsp+0x10],0x0
    0x23f4bb1: mov    rdi,r15
    0x23f4bb4: call   1e61ac0 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::Allocator()@plt>
    0x23f4bb9: mov    rax,QWORD PTR [rbp+0x8]
    0x23f4bbd: sub    rax,QWORD PTR [rbp+0x0]
    0x23f4bc1: sar    rax,0x3
    0x23f4bc5: movabs rsi,0xaaaaaaaaaaaaaaab
    0x23f4bcf: imul   rsi,rax
    0x23f4bd3: mov    rdi,rsp
    0x23f4bd6: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x23f4bdb: mov    QWORD PTR [rsp+0x50],r14
    0x23f4be0: mov    rbx,QWORD PTR [rbp+0x0]
    0x23f4be4: mov    r14,QWORD PTR [rbp+0x8]
    0x23f4be8: cmp    rbx,r14
    0x23f4beb: je     23f4c62
    0x23f4bed: sub    r14,rbx
    0x23f4bf0: add    rbx,0x8
    0x23f4bf4: lea    r13,[rsp+0x20]
    0x23f4bf9: mov    rbp,rsp
    0x23f4bfc: nop    DWORD PTR [rax+0x0]
    0x23f4c00: mov    rdi,r13
    0x23f4c03: mov    rsi,rbx
    0x23f4c06: call   1f75bb0 <std::__1::weak_ptr<GameEffects::IModifierObject>::lock() const@plt>
    0x23f4c0b: mov    rdi,QWORD PTR [rsp+0x20]
    0x23f4c10: test   rdi,rdi
    0x23f4c13: je     23f4c50
    0x23f4c15: mov    rax,QWORD PTR [rdi]
    0x23f4c18: call   QWORD PTR [rax+0x50]
    0x23f4c1b: test   al,al
    0x23f4c1d: jne    23f4c50
    0x23f4c1f: mov    rsi,QWORD PTR [rsp+0x8]
    0x23f4c24: cmp    rsi,QWORD PTR [rsp+0x10]
    0x23f4c29: jae    23f4c3e
    0x23f4c2b: mov    rdi,r15
    0x23f4c2e: mov    rdx,r13
    0x23f4c31: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23f4c36: add    QWORD PTR [rsp+0x8],0x10
    0x23f4c3c: jmp    23f4c50
    0x23f4c3e: mov    rdi,rbp
    0x23f4c41: mov    rsi,r13
    0x23f4c44: call   1ebc810 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23f4c49: nop    DWORD PTR [rax+0x0]
    0x23f4c50: mov    rdi,r13
    0x23f4c53: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f4c58: add    rbx,0x18
    0x23f4c5c: add    r14,0xffffffffffffffe8
    0x23f4c60: jne    23f4c00
    0x23f4c62: mov    rax,QWORD PTR [rsp+0x8]
    0x23f4c67: sub    rax,QWORD PTR [rsp]
    0x23f4c6b: shr    rax,0x4
    0x23f4c6f: mov    DWORD PTR [rsp+0x20],eax
    0x23f4c73: lea    rsi,[rsp+0x20]
    0x23f4c78: mov    rdi,r12
    0x23f4c7b: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x23f4c80: mov    rbx,QWORD PTR [rsp]
    0x23f4c84: mov    rbp,QWORD PTR [rsp+0x8]
    0x23f4c89: cmp    rbx,rbp
    0x23f4c8c: je     23f4ccc
    0x23f4c8e: lea    r14,[rsp+0x20]
    0x23f4c93: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23f4ca0: mov    rdi,QWORD PTR [rbx]
    0x23f4ca3: mov    rax,QWORD PTR [rdi]
    0x23f4ca6: call   QWORD PTR [rax+0x28]
    0x23f4ca9: mov    DWORD PTR [rsp+0x20],eax
    0x23f4cad: mov    rdi,r12
    0x23f4cb0: mov    rsi,r14
    0x23f4cb3: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x23f4cb8: mov    rdi,r12
    0x23f4cbb: mov    rsi,rbx
    0x23f4cbe: call   1e280a0 <Serialization::operator<<(Serialization::OStream&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x23f4cc3: add    rbx,0x10
    0x23f4cc7: cmp    rbp,rbx
    0x23f4cca: jne    23f4ca0
    0x23f4ccc: mov    rbx,QWORD PTR [rsp+0x50]
    0x23f4cd1: mov    rdi,rbx
    0x23f4cd4: call   1ec0dd0 <GameEffects::Instance::GetRequirementSystem() const@plt>
    0x23f4cd9: mov    rdi,r12
    0x23f4cdc: mov    rsi,rax
    0x23f4cdf: call   1f830d0 <Serialization::operator<<(Serialization::OStream&, GameEffects::RequirementSystem const&)@plt>
    0x23f4ce4: mov    rdi,rbx
    0x23f4ce7: call   1ecfd10 <GameEffects::Instance::GetModifierSystem() const@plt>
    0x23f4cec: mov    rdi,r12
    0x23f4cef: mov    rsi,rax
    0x23f4cf2: call   1faaee0 <Serialization::operator<<(Serialization::OStream&, GameEffects::ModifierSystem const&)@plt>
    0x23f4cf7: lea    rsi,[rsp+0x30]
    0x23f4cfc: mov    rdi,r12
    0x23f4cff: call   1f103b0 <Serialization::operator<<(Serialization::OStream&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x23f4d04: mov    rdi,rsp
    0x23f4d07: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23f4d0c: lea    rdi,[rsp+0x30]
    0x23f4d11: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f4d16: mov    rax,r12
    0x23f4d19: add    rsp,0x58
    0x23f4d1d: pop    rbx
    0x23f4d1e: pop    r12
    0x23f4d20: pop    r13
    0x23f4d22: pop    r14
    0x23f4d24: pop    r15
    0x23f4d26: pop    rbp
    0x23f4d27: ret
    0x23f4d28: jmp    23f4d38
    0x23f4d2a: mov    rbx,rax
    0x23f4d2d: jmp    23f4d52
    0x23f4d2f: mov    rbx,rax
    0x23f4d32: jmp    23f4d52
    0x23f4d34: jmp    23f4d38
    0x23f4d36: jmp    23f4d38
    0x23f4d38: mov    rbx,rax
    0x23f4d3b: jmp    23f4d4a
    0x23f4d3d: mov    rbx,rax
    0x23f4d40: lea    rdi,[rsp+0x20]
    0x23f4d45: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f4d4a: mov    rdi,rsp
    0x23f4d4d: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23f4d52: lea    rdi,[rsp+0x30]
    0x23f4d57: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f4d5c: mov    rdi,rbx
    0x23f4d5f: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto& pool = checkedPool(out.objects, effects);
    wire::WriteString(out.bytes, "GAME_EFFECTS");
    wire::Write(out.bytes, std::uint8_t{4});
    pool.Trim();
    ModifierObjectReferenceList refs;
    refs.reserve(pool.GetObjects().size());
    for (const auto& [id, weak] : pool.GetObjects())
        if (auto object = weak.lock(); object && !object->temporary) refs.push_back(object);
    wire::Write(out.bytes, static_cast<std::uint32_t>(refs.size()));
    for (const auto& object : refs) {
        wire::Write(out.bytes, object->GetInstanceId());
        out << object;
    }
    return refs;
}

// Linux XP2 RVA 0x23f5e70
ModifierObjectReferenceList ReadObjectPool(IStream& in, GameEffects::Instance& effects) {
    /* XP2 assembly
    0x23f5e70: push   rbp
    0x23f5e71: push   r15
    0x23f5e73: push   r14
    0x23f5e75: push   r13
    0x23f5e77: push   r12
    0x23f5e79: push   rbx
    0x23f5e7a: sub    rsp,0xe8
    0x23f5e81: mov    r14,rsi
    0x23f5e84: mov    r15,rdi
    0x23f5e87: mov    DWORD PTR [rsp],0x1
    0x23f5e8e: lea    rsi,[rip+0xaaf891]        # 2ea5726 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xfff6>
    0x23f5e95: lea    rdi,[rsp+0x98]
    0x23f5e9d: xor    edx,edx
    0x23f5e9f: xor    ecx,ecx
    0x23f5ea1: xor    r8d,r8d
    0x23f5ea4: xor    r9d,r9d
    0x23f5ea7: call   1fa4a60 <GameCore::Stopwatch::Stopwatch(char const*, unsigned int, wchar_t const*, unsigned int, bool, bool)@plt>
    0x23f5eac: xorps  xmm0,xmm0
    0x23f5eaf: movaps XMMWORD PTR [rsp+0x80],xmm0
    0x23f5eb7: mov    QWORD PTR [rsp+0x90],0x0
    0x23f5ec3: lea    rbx,[rip+0xaaf8f2]        # 2ea57bc <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1008c>
    0x23f5eca: mov    rdi,rbx
    0x23f5ecd: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x23f5ed2: lea    rdi,[rsp+0x80]
    0x23f5eda: mov    rsi,rbx
    0x23f5edd: mov    rdx,rax
    0x23f5ee0: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x23f5ee5: xorps  xmm0,xmm0
    0x23f5ee8: movaps XMMWORD PTR [rsp+0x60],xmm0
    0x23f5eed: mov    QWORD PTR [rsp+0x70],0x0
    0x23f5ef6: lea    rsi,[rsp+0x60]
    0x23f5efb: mov    rdi,r15
    0x23f5efe: call   1e828d0 <Serialization::operator>>(Serialization::IStream&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&)@plt>
    0x23f5f03: mov    BYTE PTR [rsp+0x17],0x0
    0x23f5f08: lea    rsi,[rsp+0x17]
    0x23f5f0d: mov    rdi,r15
    0x23f5f10: call   1f28600 <Serialization::IStream& Serialization::IStream::operator>><unsigned char>(unsigned char&)@plt>
    0x23f5f15: lea    r13,[rsp+0x30]
    0x23f5f1a: xorps  xmm0,xmm0
    0x23f5f1d: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x23f5f22: mov    QWORD PTR [rsp+0x30],0x0
    0x23f5f2b: mov    rdi,r13
    0x23f5f2e: call   1e61ac0 <GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::Allocator()@plt>
    0x23f5f33: mov    al,BYTE PTR [rsp+0x17]
    0x23f5f37: cmp    al,0x4
    0x23f5f39: jb     23f6029
    0x23f5f3f: lea    rdi,[rip+0x180b592]        # 3c014d8 <s_ObjectPool>
    0x23f5f46: call   1f36790 <GameEffects::ObjectPool::Trim()@plt>
    0x23f5f4b: mov    QWORD PTR [rsp+0x58],r14
    0x23f5f50: mov    DWORD PTR [rsp+0x18],0x0
    0x23f5f58: lea    rsi,[rsp+0x18]
    0x23f5f5d: mov    rdi,r15
    0x23f5f60: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x23f5f65: mov    esi,DWORD PTR [rsp+0x18]
    0x23f5f69: lea    rdi,[rsp+0x20]
    0x23f5f6e: call   1e334c0 <std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::reserve(unsigned long)@plt>
    0x23f5f73: cmp    DWORD PTR [rsp+0x18],0x0
    0x23f5f78: je     23f6020
    0x23f5f7e: xor    r14d,r14d
    0x23f5f81: lea    r12,[rsp+0x1c]
    0x23f5f86: lea    rbx,[rip+0x180b54b]        # 3c014d8 <s_ObjectPool>
    0x23f5f8d: lea    rbp,[rsp+0x40]
    0x23f5f92: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23f5fa0: mov    DWORD PTR [rsp+0x1c],0x0
    0x23f5fa8: mov    rdi,r15
    0x23f5fab: mov    rsi,r12
    0x23f5fae: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x23f5fb3: mov    esi,DWORD PTR [rsp+0x1c]
    0x23f5fb7: mov    rdi,rbx
    0x23f5fba: call   1f18cb0 <GameEffects::ObjectPool::SetNextInstanceId(int)@plt>
    0x23f5fbf: xorps  xmm0,xmm0
    0x23f5fc2: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23f5fc7: mov    rdi,r15
    0x23f5fca: mov    rsi,rbp
    0x23f5fcd: call   1eb9fb0 <Serialization::operator>>(Serialization::IStream&, std::__1::shared_ptr<GameEffects::IModifierObject>&)@plt>
    0x23f5fd2: cmp    QWORD PTR [rsp+0x40],0x0
    0x23f5fd8: je     23f600d
    0x23f5fda: mov    rsi,QWORD PTR [rsp+0x28]
    0x23f5fdf: cmp    rsi,QWORD PTR [rsp+0x30]
    0x23f5fe4: jae    23f6000
    0x23f5fe6: mov    rdi,r13
    0x23f5fe9: mov    rdx,rbp
    0x23f5fec: call   1e618d0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::construct<std::__1::shared_ptr<GameEffects::IModifierObject>, std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*, std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23f5ff1: add    QWORD PTR [rsp+0x28],0x10
    0x23f5ff7: jmp    23f600d
    0x23f5ff9: nop    DWORD PTR [rax+0x0]
    0x23f6000: lea    rdi,[rsp+0x20]
    0x23f6005: mov    rsi,rbp
    0x23f6008: call   1ebc810 <void std::__1::vector<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::__push_back_slow_path<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>&&)@plt>
    0x23f600d: mov    rdi,rbp
    0x23f6010: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6015: add    r14d,0x1
    0x23f6019: cmp    r14d,DWORD PTR [rsp+0x18]
    0x23f601e: jb     23f5fa0
    0x23f6020: mov    al,BYTE PTR [rsp+0x17]
    0x23f6024: mov    r14,QWORD PTR [rsp+0x58]
    0x23f6029: mov    rdi,r14
    0x23f602c: cmp    al,0x2
    0x23f602e: ja     23f605c
    0x23f6030: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23f6035: mov    rdi,r15
    0x23f6038: mov    rsi,rax
    0x23f603b: call   1e0b890 <Serialization::operator>>(Serialization::IStream&, GameEffects::ModifierSystem&)@plt>
    0x23f6040: cmp    BYTE PTR [rsp+0x17],0x2
    0x23f6045: jb     23f608a
    0x23f6047: mov    rdi,r14
    0x23f604a: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x23f604f: mov    rdi,r15
    0x23f6052: mov    rsi,rax
    0x23f6055: call   1f2e400 <Serialization::operator>>(Serialization::IStream&, GameEffects::RequirementSystem&)@plt>
    0x23f605a: jmp    23f608a
    0x23f605c: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x23f6061: mov    rbp,rax
    0x23f6064: mov    rdi,r15
    0x23f6067: mov    rsi,rbp
    0x23f606a: call   1f2e400 <Serialization::operator>>(Serialization::IStream&, GameEffects::RequirementSystem&)@plt>
    0x23f606f: mov    rdi,r14
    0x23f6072: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x23f6077: mov    rdi,r15
    0x23f607a: mov    rsi,rax
    0x23f607d: call   1e0b890 <Serialization::operator>>(Serialization::IStream&, GameEffects::ModifierSystem&)@plt>
    0x23f6082: mov    rdi,rbp
    0x23f6085: call   1f8b3a0 <GameEffects::RequirementSystem::ReleaseTemporaryRequirements()@plt>
    0x23f608a: mov    r14,QWORD PTR [rsp+0x20]
    0x23f608f: mov    rbp,QWORD PTR [rsp+0x28]
    0x23f6094: cmp    rbp,r14
    0x23f6097: je     23f60c5
    0x23f6099: mov    rbx,r14
    0x23f609c: sub    rbx,rbp
    0x23f609f: add    rbp,0xfffffffffffffff0
    0x23f60a3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x23f60b0: mov    rdi,r13
    0x23f60b3: mov    rsi,rbp
    0x23f60b6: call   1e91fd0 <void GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> >::destroy<std::__1::shared_ptr<GameEffects::IModifierObject> >(std::__1::shared_ptr<GameEffects::IModifierObject>*)@plt>
    0x23f60bb: add    rbp,0xfffffffffffffff0
    0x23f60bf: add    rbx,0x10
    0x23f60c3: jne    23f60b0
    0x23f60c5: mov    QWORD PTR [rsp+0x28],r14
    0x23f60ca: lea    rdi,[rip+0x180b407]        # 3c014d8 <s_ObjectPool>
    0x23f60d1: call   1f36790 <GameEffects::ObjectPool::Trim()@plt>
    0x23f60d6: xorps  xmm0,xmm0
    0x23f60d9: movaps XMMWORD PTR [rsp+0x40],xmm0
    0x23f60de: mov    QWORD PTR [rsp+0x50],0x0
    0x23f60e7: lea    rsi,[rsp+0x40]
    0x23f60ec: mov    rdi,r15
    0x23f60ef: call   1e828d0 <Serialization::operator>>(Serialization::IStream&, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >&)@plt>
    0x23f60f4: lea    rdi,[rsp+0x40]
    0x23f60f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f60fe: lea    rdi,[rsp+0x20]
    0x23f6103: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23f6108: lea    rdi,[rsp+0x60]
    0x23f610d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f6112: lea    rdi,[rsp+0x80]
    0x23f611a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f611f: lea    rdi,[rsp+0x98]
    0x23f6127: call   1ecf050 <GameCore::Stopwatch::~Stopwatch()@plt>
    0x23f612c: mov    rax,r15
    0x23f612f: add    rsp,0xe8
    0x23f6136: pop    rbx
    0x23f6137: pop    r12
    0x23f6139: pop    r13
    0x23f613b: pop    r14
    0x23f613d: pop    r15
    0x23f613f: pop    rbp
    0x23f6140: ret
    0x23f6141: mov    rbx,rax
    0x23f6144: jmp    23f6194
    0x23f6146: mov    rbx,rax
    0x23f6149: jmp    23f6194
    0x23f614b: mov    rbx,rax
    0x23f614e: jmp    23f6194
    0x23f6150: mov    rbx,rax
    0x23f6153: jmp    23f6194
    0x23f6155: mov    rbx,rax
    0x23f6158: jmp    23f6194
    0x23f615a: mov    rbx,rax
    0x23f615d: lea    rdi,[rsp+0x40]
    0x23f6162: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f6167: jmp    23f6194
    0x23f6169: mov    rbx,rax
    0x23f616c: jmp    23f6194
    0x23f616e: mov    rbx,rax
    0x23f6171: jmp    23f6194
    0x23f6173: mov    rbx,rax
    0x23f6176: jmp    23f619e
    0x23f6178: mov    rbx,rax
    0x23f617b: jmp    23f619e
    0x23f617d: mov    rbx,rax
    0x23f6180: jmp    23f61b5
    0x23f6182: mov    rbx,rax
    0x23f6185: jmp    23f6194
    0x23f6187: mov    rbx,rax
    0x23f618a: lea    rdi,[rsp+0x40]
    0x23f618f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23f6194: lea    rdi,[rsp+0x20]
    0x23f6199: call   1f708c0 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierObject> > >::~__vector_base()@plt>
    0x23f619e: lea    rdi,[rsp+0x60]
    0x23f61a3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f61a8: lea    rdi,[rsp+0x80]
    0x23f61b0: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23f61b5: lea    rdi,[rsp+0x98]
    0x23f61bd: call   1ecf050 <GameCore::Stopwatch::~Stopwatch()@plt>
    0x23f61c2: mov    rdi,rbx
    0x23f61c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    auto& pool = checkedPool(in.objects, effects);
    std::string marker;
    wire::ReadString(in.bytes, marker);
    std::uint8_t version;
    wire::Read(in.bytes, version);
    if (marker != "GAME_EFFECTS" || version != 4) throw std::runtime_error("unexpected GameEffects header");
    pool.Trim();
    std::uint32_t count;
    wire::Read(in.bytes, count);
    ModifierObjectReferenceList refs;
    refs.reserve(count);
    for (std::uint32_t i = 0; i < count; ++i) {
        int id;
        wire::Read(in.bytes, id);
        pool.SetNextInstanceId(id);
        ModifierObjectReference object;
        in >> object;
        if (object) refs.push_back(std::move(object));
    }
    return refs;
}
} // namespace Serialization

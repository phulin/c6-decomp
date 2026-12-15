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

// Linux XP2 RVA 0x2bf6c40
Out& write_emergency(Out& out, Id type, const ObjectStream::Emergencies& rows) {
    Serialization::WriteIndexToHash(out, type, rows);
    return out;
}

// Linux XP2 RVA 0x2bf6c70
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

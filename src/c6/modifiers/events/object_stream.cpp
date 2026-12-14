#include "c6/modifiers/events/object_stream.hpp"

#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"
#include "GameCore/Definition/religion.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Serialization/hash.hpp"
#include "c6/modifiers/collections/trade.hpp"
#include "c6/modifiers/events/objects/alliance.hpp"
#include "c6/modifiers/events/objects/artifact_extraction.hpp"
#include "c6/modifiers/events/objects/congress.hpp"
#include "c6/modifiers/events/objects/emergency.hpp"
#include "c6/modifiers/events/objects/game.hpp"
#include "c6/modifiers/events/objects/potential_trade_route.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"

namespace c6::modifiers::events {
namespace {
using In = std::istream;
using Out = std::ostream;
using initialization::ReadPlayerID;
using initialization::WritePlayerID;
namespace wire = message_stream;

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
Out& ObjectStream::Write(Out& out, const std::shared_ptr<AllianceObject>& object, const Alliances& rows) const {
    wire::Write(out, 1u);
    const auto key = object->GetAlliance();
    WritePlayerID(out, key.first);
    WritePlayerID(out, key.second);
    return write_alliance(out, key.type, rows);
}

// Linux XP2 RVA 0x23e8520
In& ObjectStream::Read(In& in, std::shared_ptr<AllianceObject>& object, const Alliances& rows) const {
    take<Hash>(in);
    collections::AllianceReference key;
    ReadPlayerID(in, key.first);
    ReadPlayerID(in, key.second);
    read_alliance(in, key.type, rows);
    object = std::static_pointer_cast<AllianceObject>(MakeObject(objects, key));
    return in;
}

// Linux XP2 RVA 0x23e8c00
Out& ObjectStream::Write(Out& out, const std::shared_ptr<BeliefObject>& object,
                         const Beliefs& beliefs, const Religions& religions) const {
    wire::Write(out, 1u);
    const auto belief = object->GetBelief();
    const auto [player, religion] = object->GetReligion();
    Serialization::WriteIndexToHash(out, belief.first, beliefs);
    WritePlayerID(out, player);
    return write_religion(out, religion, religions);
}

// Linux XP2 RVA 0x23e8c70
In& ObjectStream::Read(In& in, std::shared_ptr<BeliefObject>& object,
                       const Beliefs& beliefs, const Religions& religions) const {
    take<Hash>(in);
    const auto belief = Serialization::ReadHashToIndex(in, beliefs);
    Id player, religion;
    ReadPlayerID(in, player);
    read_religion(in, religion, religions);
    object = std::static_pointer_cast<BeliefObject>(objects.MakeObject(belief, player, religion));
    return in;
}

// Linux XP2 RVA 0x23eb4b0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<EmergencyObject>& object, const Emergencies& rows) const {
    wire::Write(out, 1u);
    const auto [target, type, start] = object->GetEmergency();
    WritePlayerID(out, target);
    write_emergency(out, type, rows);
    return wire::Write(out, start);
}

// Linux XP2 RVA 0x23eb510
In& ObjectStream::Read(In& in, std::shared_ptr<EmergencyObject>& object, const Emergencies& rows,
                       const congress::EmergencyStore& store, map::CityManager cities) const {
    take<Hash>(in);
    Id target, type;
    ReadPlayerID(in, target);
    read_emergency(in, type, rows);
    object = std::static_pointer_cast<EmergencyObject>(MakeObject(objects, store, cities, {target, type, take(in)}));
    return in;
}

// Linux XP2 RVA 0x23e9d80
Out& ObjectStream::Write(Out& out, const std::shared_ptr<CongressObject>&) const {
    return wire::Write(out, 1u);
}

// Linux XP2 RVA 0x23e9da0
In& ObjectStream::Read(In& in, std::shared_ptr<CongressObject>& object) const {
    take<Hash>(in);
    object = std::static_pointer_cast<CongressObject>(MakeCongressObject(objects));
    return in;
}

// Linux XP2 RVA 0x23eb990
Out& ObjectStream::Write(Out& out, const std::shared_ptr<GameObject>& object) const {
    wire::Write(out, 2u);
    wire::Write(out, object->GetGameSubType());
    return wire::Write(out, object->GetGameSubValue());
}

// Linux XP2 RVA 0x23eb9e0
In& ObjectStream::Read(In& in, std::shared_ptr<GameObject>& object) const {
    const auto sub = read_subtype(in, take<Hash>(in));
    object = std::static_pointer_cast<GameObject>(MakeGameObject(objects, sub.type, sub.value));
    return in;
}

// Linux XP2 RVA 0x23efe00
Out& ObjectStream::Write(Out& out, const std::shared_ptr<TeamObject>& object) const {
    wire::Write(out, 1u);
    return wire::Write(out, object->GetTeam());
}

// Linux XP2 RVA 0x23efe40
In& ObjectStream::Read(In& in, std::shared_ptr<TeamObject>& object) const {
    take<Hash>(in);
    const auto team = take(in);
    const auto& game = objects.world.grants.game;
    for (auto id : game.GetWasEverAlive()) {
        if (game.GetTeam(id) != team) continue;
        if (team != -1) {
            object = std::static_pointer_cast<TeamObject>(MakeObject(objects, team));
            return in;
        }
        break;
    }
    object.reset();
    return in;
}

// Linux XP2 RVA 0x23edb70
Out& ObjectStream::Write(Out& out, const std::shared_ptr<PlayerObject>& object) const {
    wire::Write(out, 2u);
    WritePlayerID(out, object->GetPlayerId());
    wire::Write(out, object->GetPlayerSubType());
    return wire::Write(out, object->GetPlayerSubValue());
}

// Linux XP2 RVA 0x23edbf0
In& ObjectStream::Read(In& in, std::shared_ptr<PlayerObject>& object) const {
    const auto version = take<Hash>(in);
    Id id;
    ReadPlayerID(in, id);
    const auto sub = read_subtype(in, version);
    if (objects.FindPlayer(id)) {
        auto* player = objects.world.grants.game.GameGetPlayer(id);
        object = std::static_pointer_cast<PlayerObject>(objects.MakeObject(player, sub.type, sub.value));
    } else object.reset();
    return in;
}

// Linux XP2 RVA 0x23ea980
Out& ObjectStream::Write(Out& out, const std::shared_ptr<DistrictObject>& object) const {
    const auto key = object->GetDistrictComponentId();
    object->GetDistrict();
    wire::Write(out, 2u);
    WritePlayerID(out, key.GetOwner());
    wire::Write(out, key.GetID());
    wire::Write(out, object->GetDistrictSubType());
    return wire::Write(out, object->GetDistrictSubValue());
}

// Linux XP2 RVA 0x23eaa30
In& ObjectStream::Read(In& in, std::shared_ptr<DistrictObject>& object) const {
    const auto [player, id, sub] = read_component(in);
    const auto* district = objects.FindPlayer(player) && objects.district
        ? objects.district({std::int16_t(player), 3, id}) : nullptr;
    if (district) object = std::static_pointer_cast<DistrictObject>(objects.MakeObject(district, sub.type, sub.value));
    else object.reset();
    return in;
}

// Linux XP2 RVA 0x23f1570
Out& ObjectStream::Write(Out& out, const std::shared_ptr<UnitObject>& object) const {
    const auto* unit = object->GetUnit();
    wire::Write(out, 2u);
    WritePlayerID(out, unit ? unit->GetOwner() : -1);
    wire::Write(out, unit ? unit->GetID() : UINT32_MAX);
    wire::Write(out, object->GetUnitSubType());
    return wire::Write(out, object->GetUnitSubValue());
}

// Linux XP2 RVA 0x23f1620
In& ObjectStream::Read(In& in, std::shared_ptr<UnitObject>& object) const {
    const auto [player, id, sub] = read_component(in);
    const Unit* unit = nullptr;
    if (objects.FindPlayer(player)) {
        auto& players = objects.world.grants.players;
        const auto it = players.find(player);
        if (it != players.end()) unit = it->second.FindByID(id);
    }
    if (unit) object = std::static_pointer_cast<UnitObject>(objects.MakeObject(unit, sub.type, sub.value));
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
    city.Set(owner, take<Hash>(in), type);
    return in;
}

void write_endpoint(Out& out, trade::CityID endpoint) {
    GameCore::Player::CityID city;
    city.Set(endpoint.owner, endpoint.id);
    write_city(out, city);
}

Out& write_route(Out& out, const TradeRouteInterface& route) {
    wire::Write(out, 1u);
    write_endpoint(out, route.GetOriginCity());
    write_endpoint(out, route.GetDestinationCity());
    return out;
}

Object read_route(In& in, const collections::TradeRoster& routes, bool preview) {
    take<Hash>(in);
    GameCore::Player::CityID origin, destination;
    read_city(in, origin);
    read_city(in, destination);
    const trade::CityID from{origin.GetOwner(), origin.GetID()}, to{destination.GetOwner(), destination.GetID()};
    const auto* route = preview ? routes.game.GetTempRoute(from, to) : routes.game.GetRoute(from, to);
    return route ? routes.MakeObject(*route) : Object{};
}
} // namespace

// Linux XP2 RVA 0x23eefb0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<PotentialTradeRouteObject>& object) const {
    return write_route(out, *object);
}

// Linux XP2 RVA 0x23ef010
In& ObjectStream::ReadPotentialTradeRoute(In& in, Object& object, const collections::TradeRoster& routes) const {
    // XP2 resolves a preview but calls the same TradeRoute factory as the active reader.
    object = read_route(in, routes, true);
    return in;
}

// Linux XP2 RVA 0x23f09e0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<TradeRouteObject>& object) const {
    return write_route(out, *object);
}

// Linux XP2 RVA 0x23f0a40
In& ObjectStream::Read(In& in, std::shared_ptr<TradeRouteObject>& object, const collections::TradeRoster& routes) const {
    object = std::static_pointer_cast<TradeRouteObject>(read_route(in, routes, false));
    return in;
}

// Linux XP2 RVA 0x23ed1f0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<ImprovementObject>& object,
                         const unit_operations::Improvements& rows) const {
    const auto* plot = object->GetPlot();
    const auto type = object->GetImprovement();
    wire::Write(out, 3u);
    wire::Write(out, plot ? plot->GetIndex(objects.plots.map) : -1);
    WriteImprovement(out, rows, type);
    wire::Write(out, object->GetCityComponentId());
    return WritePlayerID(out, object->GetPlayerId());
}

// Linux XP2 RVA 0x23ed290
In& ObjectStream::Read(In& in, std::shared_ptr<ImprovementObject>& object,
                       const unit_operations::Improvements& rows) const {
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
        const ImprovementReference key(city, plot, type, owner);
        object = std::static_pointer_cast<ImprovementObject>(MakeObject(objects, key));
    } else object.reset();
    return in;
}

// Linux XP2 RVA 0x2372a20
Out& ObjectStream::Write(Out& out, const std::shared_ptr<ArtifactExtractionObject>& object) const {
    wire::Write(out, 1u);
    wire::Write(out, object->location);
    return wire::Write(out, object->turn);
}

// Linux XP2 RVA 0x2372a70
In& ObjectStream::Read(In& in, std::shared_ptr<ArtifactExtractionObject>& object) const {
    take<Hash>(in);
    // The native reader takes turn first, despite the writer's coordinate-first layout.
    const auto turn = take(in);
    const auto location = take<PlotCoord>(in);
    object = std::static_pointer_cast<ArtifactExtractionObject>(MakeObject(objects, location, turn));
    return in;
}

// Linux XP2 RVA 0x23739b0
Out& ObjectStream::Write(Out& out, const std::shared_ptr<UnitDeathObject>& object,
                         Units units, Districts districts) const {
    wire::Write(out, 1u);
    wire::Write(out, object->unique_id);
    units.Write(out, object->victim_unit);
    WritePlayerID(out, object->victim_player);
    WritePlayerID(out, object->killer_player);
    units.Write(out, object->killer_unit);
    districts.Write(out, object->killer_district);
    wire::Write(out, object->location);
    return wire::Write(out, object->turn);
}

// Linux XP2 RVA 0x2373a60
In& ObjectStream::Read(In& in, std::shared_ptr<UnitDeathObject>& object,
                       Units units, Districts districts) const {
    take<Hash>(in);
    // The factory publishes the pooled identity before the snapshot is filled.
    object = std::static_pointer_cast<UnitDeathObject>(MakeObject(objects, nullptr, take(in)));
    object->victim_unit = units.Read(in);
    ReadPlayerID(in, object->victim_player);
    ReadPlayerID(in, object->killer_player);
    object->killer_unit = units.Read(in);
    object->killer_district = districts.Read(in);
    wire::Read(in, object->location);
    return wire::Read(in, object->turn);
}
} // namespace c6::modifiers::events

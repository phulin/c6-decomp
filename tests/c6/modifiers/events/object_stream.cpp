#include "c6/modifiers/events/object_stream.hpp"

#include "GameCore/Definition/alliance.hpp"
#include "GameCore/Definition/belief.hpp"
#include "GameCore/Definition/collections.hpp"
#include "GameCore/Definition/emergency_alliance.hpp"
#include "GameCore/Definition/religion.hpp"
#include "c6/diplomacy/relations.hpp"
#include "c6/modifiers/collections/trade.hpp"
#include "c6/modifiers/events/objects/alliance.hpp"
#include "c6/modifiers/events/objects/artifact_extraction.hpp"
#include "c6/modifiers/events/objects/congress.hpp"
#include "c6/modifiers/events/objects/emergency.hpp"
#include "c6/modifiers/events/objects/game.hpp"
#include "c6/modifiers/events/objects/potential_trade_route.hpp"
#include "c6/modifiers/events/objects/unit_death.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "effect_owner_fixture.hpp"

#include <sstream>

namespace {
namespace col = modifiers::collections;
using Stream = ev::ObjectStream;

std::string words(std::initializer_list<std::uint32_t> values) {
    std::string bytes;
    for (auto value : values)
        for (int i = 0; i < 4; ++i) bytes += char(value >> (8 * i));
    return bytes;
}

struct Streams : OwnerFixture {
    Stream codec{objects};

    template<class T, class... Args>
    void write(const std::shared_ptr<T>& object, const std::string& bytes, const Args&... args) {
        std::ostringstream out;
        check(&codec.Write(out, object, args...) == &out && out.str() == bytes, "object wire bytes");
    }

    template<class T, class... Args>
    void read(std::shared_ptr<T>& object, const std::string& bytes, const Args&... args) {
        std::istringstream in(bytes + "!");
        check(&codec.Read(in, object, args...) == &in && in.get() == '!', "object read boundary");
    }
};

void component_streams() {
    Streams f;
    f.game.player_to_index[0] = 0;
    f.config.slots[0].team = 4;
    std::shared_ptr<ev::CongressObject> congress;
    f.read(congress, words({1}));
    check(congress == ev::MakeCongressObject(f.objects), "congress pool");
    f.write(congress, words({1}));
    std::shared_ptr<ev::GameObject> game;
    f.read(game, words({2, 9, 0xfffffff0}));
    check(game == ev::MakeGameObject(f.objects, 9, -16), "game subtype");
    f.write(game, words({2, 9, 0xfffffff0}));
    std::shared_ptr<ev::TeamObject> team;
    f.game.lists.alive.clear();
    f.read(team, words({1, 4}));
    check(team == ev::MakeObject(f.objects, 4), "ever alive team");
    f.write(team, words({1, 4}));
    f.read(team, words({1, 3}));
    check(!team, "unknown team clears destination");

    std::shared_ptr<ev::PlayerObject> player;
    std::shared_ptr<ev::UnitObject> unit;
    std::shared_ptr<ev::DistrictObject> district;
    constexpr unsigned hash = 0x87654321;
    f.read(player, words({2, 0, 3, hash}));
    f.read(unit, words({2, 0, 42, 5, hash}));
    f.read(district, words({2, 0, 77, 7, hash}));
    check(player == f.objects.MakeObject(&f.game.players[0], 3, hash) &&
          unit == f.objects.MakeObject(&f.unit, 5, hash) &&
          district == f.objects.MakeObject(&f.district, 7, hash), "component identity and subvalues");
    f.write(player, words({2, 0, 3, hash}));
    f.write(unit, words({2, 0, 42, 5, hash}));
    f.write(district, words({2, 0, 77, 7, hash}));
    f.game.player_to_index[0] = -1;
    f.write(unit, words({2, UINT32_MAX, UINT32_MAX, 5, hash}));
    f.write(district, words({2, 0, 77, 7, hash}));
    f.read(player, words({2, 0, 3, hash}));
    f.read(unit, words({2, 0, 42, 5, hash}));
    f.read(district, words({2, 0, 77, 7, hash}));
    check(!player && !unit && !district, "unmapped player clears all references");
    f.game.player_to_index[0] = 0;
    f.read(unit, words({2, 0, 43, 5, hash}));
    f.read(district, words({2, 0, 78, 7, hash}));
    check(!unit && !district, "missing components");
}

void catalogs() {
    Streams f;
    using namespace GameCore::Definition;
    Stream::Alliances alliances;
    Stream::Emergencies emergencies;
    Stream::Beliefs beliefs;
    Stream::Religions religions;
    auto a = std::make_unique<Alliance>();
    auto e = std::make_unique<EmergencyAlliance>();
    auto b = std::make_unique<Belief>();
    auto r = std::make_unique<Religion>();
    a->m_AllianceTypeHash = 0xa1234567;
    e->m_EmergencyTypeHash = 0xb1234567;
    b->m_BeliefTypeHash = 0xc1234567;
    r->m_ReligionTypeHash = 0xd1234567;
    alliances.push_back(std::move(a));
    emergencies.push_back(std::move(e));
    beliefs.push_back(std::move(b));
    religions.push_back(std::move(r));

    std::shared_ptr<ev::AllianceObject> alliance;
    f.read(alliance, words({1, 8, 1, 0xa1234567}), alliances);
    check(alliance->GetAlliance() == col::AllianceReference{1, 8, 0}, "normalized alliance");
    f.write(alliance, words({1, 1, 8, 0xa1234567}), alliances);
    f.read(alliance, words({1, 1, 8, 0xb1234567}), alliances);
    check(alliance->GetAlliance().type == -1, "unknown alliance");
    f.write(alliance, words({1, 1, 8, UINT32_MAX}), alliances);

    std::shared_ptr<ev::BeliefObject> belief;
    const auto faith = words({1, 0xc1234567, 2, 0xd1234567});
    f.read(belief, faith, beliefs, religions);
    check(belief->GetBelief() == ev::BeliefReference{0, {2, 0}}, "belief and founder");
    f.write(belief, faith, beliefs, religions);

    map::Instance world(f.map, f.b);
    congress::EmergencyStore store;
    std::shared_ptr<ev::EmergencyObject> emergency;
    const auto event = words({1, 9, 0xb1234567, 85});
    f.read(emergency, event, emergencies, store, map::CityManager{world});
    check(emergency->GetEmergency() == congress::EmergencyStore::Key{9, 0, 85}, "emergency without live event");
    f.write(emergency, event, emergencies);
}

void snapshots() {
    Streams f;
    f.gameplay.Reset(412);
    auto expected = f.gameplay;
    const auto roll = expected.Get(100);
    std::shared_ptr<ev::ArtifactExtractionObject> extraction;
    f.read(extraction, words({1, 31, 5, 6}));
    check(extraction->GetPlotLocation() == PlotCoord{5, 6} && extraction->GetRandomValue(0) == roll &&
          f.gameplay == expected, "turn before plot, one roll");
    f.write(extraction, words({1, 5, 6, 31}));
    auto first = extraction;
    expected.Get(100);
    f.read(extraction, words({1, 31, 5, 6}));
    check(extraction == first && f.gameplay == expected, "roll precedes interning");

    const std::uint32_t types[]{0xaabbccdd, 0x98989898}, sites[]{0xfedcba98};
    Stream::Units units{types};
    Stream::Districts districts{sites};
    std::shared_ptr<ev::UnitDeathObject> death;
    const auto bytes = words({1, 1234, types[1], 4, 9, types[0], sites[0], 5, 6, 31});
    f.read(death, bytes, units, districts);
    check(death == ev::MakeObject(f.objects, nullptr, 1234) && death->GetVictimUnitType() == 1 &&
          death->GetVictimPlayerType() == 4 && death->GetKillerPlayerType() == 9 &&
          death->GetKillerUnitType() == 0 && death->GetKillerDistrictType() == 0 &&
          death->GetPlotLocation() == PlotCoord{5, 6} && death->GetTurnOfDeath() == 31 &&
          death->GetRandomValue(0) == 100 && f.gameplay == expected, "death snapshot without rolls");
    f.write(death, bytes, units, districts);
    std::istringstream partial(words({1, 1235, types[0], 7}));
    try {
        f.codec.Read(partial, death, units, districts);
    } catch (const std::runtime_error&) {
        check(death == ev::MakeObject(f.objects, nullptr, 1235) && death->GetVictimPlayerType() == 7 &&
              death->GetKillerPlayerType() == -1, "identity published before truncated snapshot");
        return;
    }
    throw std::runtime_error("accepted truncated unit death");
}

void improvement() {
    Streams f;
    unit_operations::Improvements rows{f.build};
    f.defs.improvements.resize(1);
    f.defs.improvements[0].hash = 0xf0123456;
    std::shared_ptr<ev::ImprovementObject> object;
    const auto bytes = words({3, unsigned(f.p.index), 0xf0123456, 0x00020007, 0x88776655, 8});
    f.read(object, bytes, rows);
    const ev::ImprovementReference key({7, 2, 0x88776655}, &f.p, 0, 8);
    check(object->reference == key && key.plot == f.p.index && key.owner == 8, "explicit city and owner");
    f.write(object, bytes, rows);
    f.read(object, words({3, UINT32_MAX, 0xf0123456, 0x00020007, 0x88776655, 8}), rows);
    check(!object, "missing plot consumes owner and clears");
    const ev::ImprovementReference missing({-1, 2, UINT32_MAX}, nullptr, 0, 4);
    f.write(std::make_shared<ev::ImprovementObject>(f.objects, missing),
            words({3, UINT32_MAX, 0xf0123456, 0x0002ffff, UINT32_MAX, 4}), rows);
}

void route_streams() {
    Streams f;
    trade::Manager manager(f.map);
    col::Roster roster;
    congress::EmergencyStore store;
    diplomacy::DiplomaticRelations diplomacy{4};
    col::DiplomaticRoster groups{roster, store, diplomacy};
    col::TradeRoster routes{groups, manager};
    ev::BindRouteObjects(f.objects, routes, manager);
    const trade::CityID from{1, 0x10001}, to{2, 0x20003};
    const auto bytes = words({1, 0x20001, from.id, 0x20002, to.id});
    auto preview = std::static_pointer_cast<ev::PotentialTradeRouteObject>(routes.MakePotentialTradeRouteObject(from, to));
    f.write(preview, bytes);
    manager.CreateTempRoute(from, to, -1);
    std::shared_ptr<ev::TradeRouteObject> active;
    f.read(active, bytes, routes);
    check(!active, "preview absent from active store");
    modifiers::Object restored;
    std::istringstream in(bytes + "!");
    f.codec.ReadPotentialTradeRoute(in, restored, routes);
    check(restored && restored == routes.MakeTradeRouteObject(from, to) && restored != preview && in.get() == '!',
          "preview lookup uses active factory");
    trade::Route route;
    route.Initialize(4, 12, {}, from, to, 6);
    manager.graph.AddPath(from, to, {0, 1});
    manager.graph.AddRoute(from, to, route);
    f.read(active, bytes, routes);
    check(active == restored, "active lookup reuses endpoints");
    f.write(active, bytes);
    std::istringstream reversed(words({1, 0x20002, to.id, 0x20001, from.id}));
    f.codec.ReadPotentialTradeRoute(reversed, restored, routes);
    check(!restored, "missing reverse route clears");
}
} // namespace

int main() {
    component_streams();
    catalogs();
    snapshots();
    improvement();
    route_streams();
}

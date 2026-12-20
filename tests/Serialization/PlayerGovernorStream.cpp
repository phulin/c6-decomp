#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Serialization/PlayerGovernorStream.hpp"

#include "GameCore/City/Transfer.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"
#include "GovernorEffectFixture.hpp"

#include <iostream>
#include <sstream>

using GameCore::Player::ComponentID;
using GameCore::PlayerTypes;

namespace {
using namespace Simulation;
namespace init = Simulation::Initialization;
using init::Id;
using init::Hash;
using init::PlayerGovernorStream;
using MessageStream::Read;
using MessageStream::Write;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

template<class Error = std::runtime_error>
void reject(auto fn) {
    try { fn(); }
    catch (const Error&) { return; }
    throw std::runtime_error("unexpected governor stream acceptance");
}

std::string fields(auto... values) {
    std::ostringstream out;
    (Write(out, values), ...);
    return out.str();
}

constexpr Hash governor = 0xf0020103u, title = 0x80101112u;
struct Fixture {
    GameCore::Player::CulturalIdentity player{0};
    Identity::Context world{};
    Governors::Rules rules{};
    GameCore::Player::Governors state{player, world, rules};
    PlayerGovernorStream codec{state};
    GameCore::Random rng;
    Fixture() {
        rules.governors.resize(2);
        rules.governors[0].hash = 100;
        rules.governors[1].hash = governor;
        rules.promotions.resize(2);
        rules.promotions[0].hash = title;
        rules.promotions[1].hash = 200;
        state.Initialize();
        rng.Initialize(456);
        state.events.report = [&](auto...) { rng.Get(10); };
        state.events.signal = [&](auto...) { rng.Get(10); };
        state.events.notify = [&](auto...) { rng.Get(10); };
        state.events.change_favor = [&](auto...) { rng.Get(10); };
        world.signal = [&](auto&) { rng.Get(10); };
    }
    void unchanged() const {
        check(rng.seed == 456 && rng.calls == 0 && rng.resets == 0, "unexpected gameplay RNG");
    }
};

void identity_versions() {
    Fixture f;
    auto& p = f.player;
    p.ChangeExtraCapitalPressureRadius(-1);
    p.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(-257));
    p.ChangeMartialLawModifier(3);
    p.ChangePostCombatForeignLoyalty(4);
    p.ChangePostCombatLocalLoyalty(-5);
    p.ChangeAdditionalGoldenAgePostCombatLoyalty(6);
    p.ChangePostPillageForeignLoyalty(-7);
    p.ChangePostPillageLocalLoyalty(8);
    p.ChangeGetSkipFreeCityStep(9);
    p.ChangeForeignIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(INT32_MIN));
    p.ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(GameCore::FixedPoint::FromRaw(INT32_MAX));
    p.ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(513));
    p.ChangeDomesticIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(-511));
    p.ChangeAlwaysLoyalCoastalHomeContinentCount(14);
    p.m_syncArchive.SetID(29);
    std::ostringstream out;
    f.codec.WriteIdentity(out);
    check(out.str() == fields(10, -1, -257, 3, 4, -5, 6, -7, 8, 9, INT32_MIN, INT32_MAX, 513, -511, 14),
          "identity order and raw Q8");
    for (Id v = 10; v >= 1; --v) {
        auto bytes = fields(v, -1);
        if (v >= 2) bytes += fields(-257);
        if (v >= 3) bytes += fields(3);
        if (v >= 4) bytes += fields(4, -5);
        if (v >= 10) bytes += fields(6);
        if (v >= 5) bytes += fields(-7, 8);
        if (v >= 6) bytes += fields(9);
        if (v >= 7) bytes += fields(INT32_MIN, INT32_MAX);
        if (v >= 9) bytes += fields(513, -511);
        if (v >= 8) bytes += fields(14);
        std::istringstream in(bytes + "!");
        f.codec.ReadIdentity(in);
        check(in.get() == '!' && p.m_syncArchive.GetID() == 29 && p.ExtraCapitalPressureRadius() == -1 &&
              p.GetIdentityPerTurnForDomesticTradeRouteOrigin().raw == (v >= 2 ? -257 : 0) &&
              p.GetMartialLawModifier() == (v >= 3 ? 3 : 0) && p.GetPostCombatForeignLoyalty() == (v >= 4 ? 4 : 0) &&
              p.GetPostCombatLocalLoyalty() == (v >= 4 ? -5 : 0) && p.GetAdditionalGoldenAgePostCombatLoyalty() == (v >= 10 ? 6 : 0) &&
              p.GetPostPillageForeignLoyalty() == (v >= 5 ? -7 : 0) && p.GetPostPillageLocalLoyalty() == (v >= 5 ? 8 : 0) &&
              p.SkipFreeCityCount() == (v >= 6 ? 9 : 0) && p.GetForeignIdentityPerTurnFromNearbyGreatWorks().raw == (v >= 7 ? INT32_MIN : 0) &&
              p.GetDomesticIdentityPerTurnFromNearbyGreatWorks().raw == (v >= 7 ? INT32_MAX : 0) && p.GetForeignIdentityPerTurnFromNearbyWonders().raw == (v >= 9 ? 513 : 0) &&
              p.GetDomesticIdentityPerTurnFromNearbyWonders().raw == (v >= 9 ? -511 : 0) && p.AlwaysLoyalCoastalHomeContinentCount() == (v >= 8 ? 14 : 0),
              "identity thresholds, defaults or framing");
    }
    for (std::size_t i = 0; i < out.str().size(); ++i) {
        std::istringstream in(out.str().substr(0, i));
        reject([&] { f.codec.ReadIdentity(in); });
    }
    out.setstate(std::ios::badbit);
    reject([&] { f.codec.WriteIdentity(out); });
    f.unchanged();
}

void definitions() {
    Fixture f;
    auto& c = f.codec;
    check(c.GovernorHash(1) == governor && c.GovernorHash(governor) == governor &&
          c.GovernorHash(999) == UINT32_MAX && c.GovernorIndex(0) == 0 &&
          c.GovernorIndex(governor) == 1 && c.GovernorIndex(999) == -1, "governor references");
    std::stringstream wire;
    c.WriteIndexToHash(wire, 1);
    c.WriteType(wire, -1);
    c.WriteType(wire, 0);
    check(wire.str() == fields(governor, UINT32_MAX, 100), "governor hashes");
    Id type;
    c.ReadType(wire, type);
    check(type == 1, "governor index");
    c.ReadType(wire, type);
    check(type == -1, "missing governor");
    std::istringstream legacy(fields(2, governor, 999, 0) + "!");
    c.SkipTypes(legacy);
    c.SkipTypes(legacy);
    check(legacy.get() == '!', "skip both legacy arrays");
    check(c.PromotionIndex(title) == 0 && c.PromotionIndex(1) == 1 &&
          c.PromotionIndex(999) == -1, "promotion references");
    GameCore::Governor::Instance g(f.rules);
    g.SetPromotion(1);
    std::ostringstream out;
    check(c.WritePromotions(out, g) && out.str() == fields(2, title, false, 200, true), "promotion order");
    std::istringstream in(fields(4, 999, false, 200, true, 1, false, title, true) + "!");
    check(c.ReadPromotions(in, g) && g.HasPromotion(0) && !g.HasPromotion(1) &&
          in.peek() == '!', "unknown and repeated promotion keys");
    check(c.ReadVersionedPromotions(in, g, 3, 4, true) && g.GetNumTitles() == 2 &&
          in.get() == '!', "promotion fallback");
    std::istringstream overlay(fields(1, title, false));
    check(c.ReadVersionedPromotions(overlay, g, 4, 4, false) && !g.HasPromotion(0) && g.HasPromotion(1),
          "promotion overlay");
    g.promotions.clear();
    reject<std::invalid_argument>([&] { c.WritePromotions(out, g); });
    reject<std::invalid_argument>([&] { c.ReadPromotions(in, g); });
    reject<std::invalid_argument>([&] { c.ReadVersionedPromotions(in, g, 3, 4, true); });
    std::istringstream short_types(fields(1));
    reject([&] { c.SkipTypes(short_types); });
    reject([&] { c.ReadType(short_types, type); });
    out.setstate(std::ios::badbit);
    reject([&] { c.WriteIndexToHash(out, 0); });
    reject([&] { c.WriteType(out, 0); });
    f.unchanged();
}

void grievances() {
    Fixture f;
    auto& c = f.codec;
    PlayerGovernorStream::Grievance pair{};
    std::vector<PlayerGovernorStream::Grievance> values{{-7, 12}, {18, -5}};
    std::stringstream wire;
    c.WriteGrievance(wire, values[0]);
    c.WriteGrievances(wire, values);
    check(wire.str() == fields(1, -7, 12, 2, 1, -7, 12, 1, 18, -5), "ordered grievance records");
    c.ReadGrievance(wire, pair);
    check(pair == values[0], "signed grievance pair");
    auto loaded = values;
    loaded.push_back(pair);
    c.LoadGrievances(wire, loaded);
    check(loaded == values && wire.peek() == EOF, "replace grievance list");
    std::istringstream broken(fields(1, 9, 42));
    reject([&] { c.LoadGrievances(broken, loaded); });
    check(loaded.size() == 1 && loaded[0].first == 42, "grievance append precedes pair load");
    reject([&] { c.ReadGrievance(broken, pair); });
    wire.setstate(std::ios::badbit);
    reject([&] { c.WriteGrievance(wire, pair); });
    reject([&] { c.WriteGrievances(wire, loaded); });
    f.unchanged();
}

std::string instance_bytes(Id version) {
    auto wire = fields(version, 0x30003u, governor, 3) + std::string("a\0b", 3) +
                fields(ComponentID{PlayerTypes(0), 42, ComponentID::CITY}, 0, 91, 8);
    if (version >= 5) wire += fields(-2, 3);
    if (version >= 16) wire += fields(-4, 5);
    if (version >= 2) wire += fields(true);
    if (version >= 6) wire += fields(6);
    if (version >= 15) wire += fields(15);
    if (version >= 7) wire += fields(7);
    if (version >= 9) wire += fields(9, -9);
    if (version >= 10) wire += fields(10);
    if (version >= 11) wire += fields(11);
    if (version >= 8) wire += fields(true);
    if (version >= 12) wire += fields(12);
    if (version >= 13) wire += fields(13);
    if (version >= 14) wire += fields(14);
    if (version >= 3)
        wire += fields(2, ComponentID{PlayerTypes(4), 35, ComponentID::CITY}, -8, ComponentID{PlayerTypes(0), 42, ComponentID::CITY}, 5);
    if (version >= 4) wire += fields(2, title, true, 200, false, true);
    if (version >= 9) wire += fields(1, 1, -7, 12);
    return wire;
}

void effect_roundtrip() {
    Fixture f;
    auto& g = *f.state.Add();
    g.owner = f.state.player.id;
    g.type = 1;
    Test::GovernorEffectFixture live(f.state, g);
    auto protect = live.CreateWith<GameEffects::Effects::AdjustPreventStructuralDamage>({{"Prevent", "true"}});
    auto score = live.CreateWith<GameEffects::Effects::AdjustGovernorGrievenceScore>({{"Score", "-3"}, {"Turns", "2"}});
    check(protect->Apply(live.subject, 1) && score->Apply(live.subject, 2), "apply before governor save");
    std::stringstream wire;
    f.codec.WriteInstance(wire, g);
    g.prevent_structural_damage = 0;
    g.grievances.clear();
    f.codec.ReadInstance(wire, g);
    check(g.GetPreventStructuralDamage() && g.GetModifiedGrievancePointsCalculated(4) == -3 &&
          protect->Remove(live.subject, 1) && score->Remove(live.subject, 2) &&
          !g.GetPreventStructuralDamage() && g.grievances.empty(), "remove from restored governor");
    f.unchanged();
}

void instances() {
    Fixture f;
    GameCore::Governor::Instance g(f.rules);
    for (Id v = 16; v >= 1; --v) {
        std::istringstream in(instance_bytes(v) + "!");
        f.codec.ReadInstance(in, g);
        check(in.get() == '!' && g.GetID() == 0x30003 && g.type == 1 && g.name == std::string("a\0b", 3) &&
              g.assigned == WorkerCityID{0, 42} && g.owner == 0 && g.turns_on_site == 91 && g.pressure == 8 &&
              g.domestic == (v >= 5 ? -2 : 0) && g.foreign == (v >= 5 ? 3 : 0) &&
              g.domestic_once == (v >= 16 ? -4 : 0) && g.foreign_once == (v >= 16 ? 5 : 0) &&
              g.established == (v >= 2) && g.neutralized == (v >= 6 ? 6 : 0) &&
              g.neutralized_indefinitely == (v >= 15 ? 15 : 0) && g.per_title == (v >= 7 ? 7 : 0) &&
              g.alliance_points == (v >= 9 ? 9 : 0) && g.ignore_pressure == (v >= 9 ? -9 : 0) &&
              g.feature_no_improvement_appeal == (v >= 10 ? 10 : 0) &&
              g.prevent_structural_damage == (v >= 11 ? 11 : 0) && g.foreign_major == (v >= 8) &&
              g.resource_power_change == (v >= 12 ? 12 : 0) && g.faith_purchase_districts == (v >= 13 ? 13 : 0) &&
              g.extra_heal == (v >= 14 ? 14 : 0) && g.GetTurnsOnSite({0, 42}) == 5 &&
              g.turns.at({4, 35}) == -8 && g.HasPromotion(0) == (v >= 4) && !g.HasPromotion(1) &&
              g.city_state == (v >= 4) && g.grievances.size() == 1 && g.grievances.front().first == -7,
              "instance defaults, retained map and grievances");
        if (v == 16) {
            std::ostringstream out;
            f.codec.WriteInstance(out, g);
            check(out.str() == instance_bytes(16), "instance layout");
        }
    }
    auto repeated = instance_bytes(3);
    repeated.replace(repeated.size() - 12, 12, fields(ComponentID{PlayerTypes(4), 35, ComponentID::CITY}, 31));
    std::istringstream overlay(repeated);
    f.codec.ReadInstance(overlay, g);
    check(g.turns.at({4, 35}) == 31 && g.turns.at({0, 42}) == 5, "map assignment preserves absent keys");
    auto bytes = instance_bytes(16);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        std::istringstream broken(bytes.substr(0, i));
        reject([&] { f.codec.ReadInstance(broken, g); });
    }
    std::ostringstream broken;
    broken.setstate(std::ios::badbit);
    reject([&] { f.codec.WriteInstance(broken, g); });
    f.unchanged();
}

std::string container_bytes() {
    return fields(65537, 16, 8, 1, 3) + instance_bytes(16) +
           fields(0x30000, 7, 6, 0, 6, 1, 2, 4, 5, 7, 0);
}

void slots() {
    Fixture f;
    auto& s = f.state;
    auto& c = f.codec;
    s.instances.Clear();
    check(!s.instances.Capacity() && s.instances.FreeIndices().empty(), "clear empty");
    s.instances.Reserve(9);
    s.instances.Reserve(1);
    check(s.instances.Capacity() == 16 && s.instances.FreeIndices().size() == 16, "reserve rounds up without shrinking");
    reject<std::length_error>([&] { s.instances.Reserve(65537); });
    auto* g = s.AddAt(0x20003);
    g->pressure = 42;
    check(s.AddAt(3) == g && g->pressure == 42 && g->promotion_count == 2 && s.generation == 0,
          "existing slot and generation");
    s.AddAt(15);
    s.AddAt(0);
    const auto unlinked = s.instances.FreeIndices();
    check(unlinked.front() == 1 && unlinked.back() == 14 && unlinked[2] == 4 &&
          &*s.instances.begin() == s.instances.Find(0) && s.instances.Find(15), "unlink head, tail and middle");
    s.generation = 0x70000;
    s.instances.Clear();
    check(s.instances.empty() && !s.generation && s.instances.Capacity() == 16 && s.instances.FreeIndices().back() == 15,
          "clear restores ascending free chain");
    for (Hash i = 0; i < 8; ++i) s.AddAt(i);
    s.instances.Destroy();
    check(!s.instances.Capacity() && s.instances.FreeIndices().empty() && s.instances.empty(), "destroy releases blocks");
    s.AddAt(9);
    std::stringstream in(container_bytes() + "!");
    c.ReadContainer(in);
    const auto restored = s.instances.FreeIndices();
    check(in.get() == '!' && s.instances.Capacity() == 8 && s.instances.size() == 1 && s.GetGovernorByID(0x30003) &&
          restored.size() == 7 && restored[0] == 6 && restored.back() == 0, "replace capacity");
    std::ostringstream out;
    c.WriteContainer(out);
    check(out.str() == container_bytes(), "reproduce slot chain");
    std::istringstream again(out.str());
    g = s.EditGovernorByID(0x30003);
    g->turns[{9, 28}] = 17;
    g->attached = {2};
    auto changed = out.str();
    changed.replace(24, 4, fields(0x70003));
    std::istringstream rekey(changed);
    c.ReadContainer(rekey);
    check(g == s.GetGovernorByID(0x70003) && !s.GetGovernorByID(0x30003) &&
          g->turns.at({9, 28}) == 17 && g->attached.size() == 1 &&
          s.player.governors.size() == 1 && s.player.governors.front().domestic == -2,
          "reused governor retains unsaved bindings and refreshes the identity view");
    c.ReadContainer(again);
    check(g == s.EditGovernorByID(0x30003) && s.Add()->id == 0x40006, "retained address and next recycled ID");
    std::istringstream overlap(out.str());
    reject<std::invalid_argument>([&] { c.ReadContainer(overlap); });
    std::istringstream empty(fields(65537, 16, 0, 0, 0x80000, 0, -1, -1) + "!");
    c.ReadContainer(empty);
    check(empty.get() == '!' && !s.instances.Capacity() && s.instances.empty() && s.player.governors.empty() &&
          s.generation == 0x80000, "empty container clears borrowed governor views");
    for (auto offset : {24ul, changed.size() - 44, changed.size() - 36, changed.size() - 32}) {
        auto bytes = changed;
        bytes[offset] ^= 1;
        std::istringstream bad(bytes);
        reject<std::invalid_argument>([&] { c.ReadContainer(bad); });
    }
    s.instances.Destroy();
    std::istringstream old(fields(1, 3) + instance_bytes(1) + "!");
    c.ReadContainer(old);
    check(old.get() == '!' && !s.generation && s.instances.Capacity() == 8 && s.instances.FreeIndices().size() == 7,
          "count-only legacy container");
    std::istringstream versioned(fields(65536, 16, 0, 0x90000) + "!");
    c.ReadContainer(versioned);
    check(versioned.get() == '!' && s.generation == 0x90000 && s.instances.size() == 1,
          "legacy generation without free list");
    for (auto bytes : {fields(65538), fields(65537, 17), fields(65537, 16, 7),
                       fields(65537, 16, 0, 1), fields(65537, 16, 8, 1, 9),
                       fields(65537, 16, 8, 0, 0, 8, 0, 7, 1),
                       fields(65537, 16, 8, 0, 0, 8, 0, 7, 0, 0)}) {
        std::istringstream bad(bytes);
        reject<std::invalid_argument>([&] { c.ReadContainer(bad); });
    }
    auto invalid = s.instances.FreeIndices();
    invalid.back() = invalid.front();
    reject<std::invalid_argument>([&] { s.instances.RestoreFreeIndices(invalid); });
    s.instances.Destroy();
    s.AddAt(0);
    invalid.clear();
    reject<std::invalid_argument>([&] { s.instances.RestoreFreeIndices(invalid); });
    f.unchanged();
}

void manager_versions() {
    Fixture f;
    auto& s = f.state;
    auto& c = f.codec;
    s.maximum = 88;
    for (Id v = 6; v >= 1; --v) {
        std::string data = fields(v, v == 1 ? -42 : 22);
        if (v == 1) data += fields(1, governor);
        data += container_bytes();
        if (v == 1) data += fields(2, 100, 999);
        if (v >= 6) data += fields(-3);
        if (v >= 4) data += fields(true);
        if (v >= 5) data += fields(governor, -41);
        std::istringstream in(data + "!");
        c.ReadGovernors(in);
        check(in.get() == '!' && s.points == 22 && s.maximum == 88 && s.indefinite == (v >= 6 ? -3 : 0) &&
              s.considered == (v >= 4) && s.GetTargetGovernor() == (v >= 5 ? 1 : -1) && s.favor == (v >= 5 ? -41 : 0) &&
              s.player.governors.size() == 1 && s.player.governors[0].domestic == -2,
              "governor version gates or v1 discarded value");
        if (v == 6) {
            std::ostringstream out;
            c.WriteGovernors(out);
            check(out.str() == data, "current manager layout");
        }
    }
    std::istringstream broken(fields(6, 99, 65537));
    reject([&] { c.ReadGovernors(broken); });
    check(s.points == 99 && s.instances.size() == 1, "partial read order");
    std::istringstream short_target(fields(6, 77) + container_bytes() + fields(4, true));
    s.SetTargetGovernor(1);
    reject([&] { c.ReadGovernors(short_target); });
    check(s.indefinite == 4 && s.considered && s.GetTargetGovernor() == 1, "retain unread target");
    const auto current = fields(6, 77) + container_bytes() + fields(4, true, governor, 2);
    for (std::size_t i = 0; i < current.size(); ++i) {
        std::istringstream cut(current.substr(0, i));
        reject([&] { c.ReadGovernors(cut); });
    }
    std::istringstream bad(fields(6, 77, 65537, 16, 7));
    reject<std::invalid_argument>([&] { c.ReadGovernors(bad); });
    check(s.points == 77, "manager reads points before invalid capacity");
    f.unchanged();
}

void player_body() {
    Test::ConstructionFixture game;
    game.game.InitializePlayerManager();
    auto& p = *game.game.AllocateInstance(0);
    p.game = &game.game;
    game.gameplay.Initialize(181);
    auto& owner = game.grants.State(0);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{game.techs, owner.techs, owner.treasury, game.culture, owner.culture, influence, resources};
    Fixture f;
    f.player.Initialize(&p);
    Governors::Site site{42, game.city.identity};
    f.state.cities = {&site, 1};
    upkeep.governors = &f.state;
    CityTransfer::World transfer{game.cities};
    transfer.pressure.alive = {&f.player, 1};
    transfer.city_rules[0].governors = &f.state;
    CityTransfer::Player active{transfer, 0};
    CityTransfer::Roster roster(active);
    roster.manager.upkeep = &upkeep;
    game.city.identity.outgoing_destinations = {0, 1, 0};
    init::PlayerStream stream{game.config};
    auto& formations = owner.movement.formations;
    GameCore::Player::Bonuses bonuses{p};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{formations, goodies, bonuses};
    records.governor_stream = &f.codec;
    using Part = init::PlayerPart;
    const auto writer = [](Part part, auto& out, const auto&) {
        check(part != Part::governors && part != Part::cultural_identity, "unexpected delegation");
        Write(out, part);
        return true;
    };
    std::istringstream data(container_bytes());
    f.codec.ReadContainer(data);
    f.state.points = 18;
    f.player.ChangeForeignIdentityPerTurnFromNearbyWonders(GameCore::FixedPoint::FromRaw(-513));
    f.player.ChangeIdentityPerTurnForTradeRouteOrigin(GameCore::FixedPoint::FromRaw(257));
    std::stringstream wire;
    stream.WritePlayer(wire, p, records, writer);
    f.state.Reset();
    f.player.Reset();
    check(!game.city.identity.assigned_governor_pressure, "reset city view");
    stream.ReadPlayer(wire, p, records, [&](Part part, auto& in, auto& player) {
        Part marker;
        Read(in, marker);
        if (part == Part::improvements)
            check(f.state.instances.empty() && !f.player.GetForeignIdentityPerTurnFromNearbyWonders().raw, "loaded too early");
        if (part == Part::heroes)
            check(player.active_upkeep()->governors->GetGovernorPoints() == 18 &&
                  player.GetCulturalIdentity()->GetForeignIdentityPerTurnFromNearbyWonders().raw == -513 &&
                  game.city.identity.GetIdentityPerTurnFromTradeRoutes(transfer.pressure) == 514 &&
                  game.city.identity.GetIdentityPerTurnFromGovernor() == 15 * 256 &&
                  f.player.governors.front().assigned == &game.city.identity, "loaded too late or stale views");
        return marker == part && part != Part::governors && part != Part::cultural_identity;
    });
    check(wire.peek() == EOF && f.player.m_pkPlayer.get() == &p && game.gameplay.seed == 181 &&
          !game.gameplay.calls && !game.gameplay.resets, "player framing, owner and RNG");
    Fixture other;
    upkeep.governors = &other.state;
    std::stringstream mismatch;
    reject<std::invalid_argument>([&] { stream.WritePlayer(mismatch, p, records, writer); });
    check(mismatch.str().empty(), "reject mismatched governor manager before prefix");
    upkeep.governors = &f.state;
    transfer.city_rules[0].governors = &other.state;
    reject<std::invalid_argument>([&] { stream.WritePlayer(mismatch, p, records, writer); });
    transfer.city_rules[0].governors = &f.state;
    transfer.pressure.alive = {&other.player, 1};
    reject<std::invalid_argument>([&] { stream.WritePlayer(mismatch, p, records, writer); });
    transfer.pressure.alive = {&f.player, 1};
    f.player.id = 1;
    std::istringstream bad("!");
    reject<std::invalid_argument>([&] { stream.ReadPlayer(bad, p, records, {}); });
    check(bad.peek() == '!', "reject foreign identity before reading");
    f.player.id = 0;
    f.unchanged();
    f.state.events = {};
    upkeep.governors->DoTurn();
    check(f.state.GetGovernor(1)->neutralized == 5 && !f.state.GetGovernor(1)->turns.contains({4, 35}),
          "activation advances restored governor");
}

void archived() {
    Governors::Rules rules;
    Hash n;
    Read(std::cin, n);
    rules.governors.resize(n);
    for (auto& g : rules.governors) Read(std::cin, g.hash);
    Read(std::cin, n);
    rules.promotions.resize(n);
    for (auto& p : rules.promotions) Read(std::cin, p.hash);
    Identity::Context world{};
    Id owner = 0;
    while (std::cin.peek() != EOF) {
        GameCore::Player::CulturalIdentity player{owner++};
        GameCore::Player::Governors state{player, world, rules};
        PlayerGovernorStream stream{state};
        stream.ReadGovernors(std::cin);
        stream.ReadIdentity(std::cin);
        if (!player.id)
            check(state.points == 15 && state.GetNumGovernors() == 7 && state.GetGovernorByID(65536) &&
                  state.GetGovernorByID(65536)->GetTurnsOnSite({19, 65536}) == 5, "archived governor state");
        if (player.id == 3) check(player.GetSkipFreeCityStep(), "archived free city step");
        stream.WriteGovernors(std::cout);
        stream.WriteIdentity(std::cout);
    }
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archived();
        return 0;
    }
    identity_versions();
    definitions();
    grievances();
    effect_roundtrip();
    instances();
    slots();
    manager_versions();
    player_body();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}

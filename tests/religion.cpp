#include "c6/religion.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

namespace {

using namespace c6::religion;
constexpr Q8 unit = 256;
constexpr ReligionData religions[] = {
    {1, 4, {2, 2}, true}, {2, 5, {9, 9}}, {0, 6, {7, 7}}
};

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Recorder : Effects {
    std::string events;
    Id sender = none, recipient = none, previous = none, current = none;
    Id responsible = none, owner = none;
    bool before = false, after = false;
    int turns_on_report = 0;
    bool alliance = false;
    Q8 outgoing = 0, reverse = 0;
    mutable std::string queries;
    mutable Id first = none, second = none;

    void GiveFreeTokenToPlayer(Id from, Id to) override {
        events += 'E';
        sender = from;
        recipient = to;
    }
    void CityChangedReligion(CityReligion& city, Id old, Id type) override {
        events += 'C';
        previous = old;
        current = type;
        before = city.HasBeenInitiated(type);
        check(city.majority == type, "majority written before signal");
    }
    void ReportReligion(const CityReligion& city, Id type) override {
        events += 'R';
        after = city.HasBeenInitiated(type);
        check(type == current, "report carries new majority");
    }
    void PlayerSignal(Id actor, Id player, Id type) override {
        events += 'P';
        responsible = actor;
        owner = player;
        check(type == current, "player signal carries new majority");
    }
    void SetHasCityConvertedBy(Id player, Id actor, const CityReligion&) override {
        events += 'D';
        check(player == owner && actor == responsible, "conversion direction");
    }
    void ReportFollowers(const CityReligion& city) override {
        events += 'F';
        turns_on_report = city.turns;
    }
    bool ReligiousAlliance(Id a, Id b) const override {
        queries += 'A';
        first = a;
        second = b;
        return alliance;
    }
    Q8 TradePressure(const CityReligion& source, const CityReligion&, Id type, bool back) const override {
        check(source.majority == type, "only matching religion can travel via trade");
        queries += back ? 'B' : 'O';
        return back ? reverse : outgoing;
    }
};

struct Fixture {
    c6::Map map{44, 26, true, false};
    Recorder record;
    PlayerReligion owner{5};
    c6::City city{3, 0};
    CityView view{city, owner, {3, 2}};
    CityReligion state{&view};
    CityReligion* cities[1]{&state};
    GameReligion game{map, record, {}, religions, cities, cities};
};

void lookup_and_state() {
    Fixture f;
    auto& s = f.state;
    check(f.game.GetReligion(1) == religions && !f.game.GetReligion(none), "religion by type");
    check(f.game.GetReligionCreatedByPlayer(5) == religions + 1 &&
          !f.game.GetReligionCreatedByPlayer(3), "religion by founder");
    check(f.owner.HasCreatedReligion(f.game) && f.owner.GetReligionTypeCreated(f.game) == 2,
          "founder");
    f.owner.id = 6;
    check(!f.owner.HasCreatedReligion(f.game) && f.owner.GetReligionTypeCreated(f.game) == 0,
          "type zero has a record but does not qualify");
    f.owner.id = 7;
    check(!f.owner.HasCreatedReligion(f.game) && f.owner.GetReligionTypeCreated(f.game) == none,
          "no record");

    s.entries = {{1, 3, 99}};
    s.SetMajorityReligion(1);
    s.SetMajorityReligion(none);
    check(s.GetMajorityReligion() == none && s.previous_majority == 1, "save previous majority");
    s.SetMajorityReligion(2);
    check(s.GetMajorityReligion() == 2 && s.previous_majority == 1, "retain previous nonempty");
    s.SetMajorityReligion(2);
    check(s.previous_majority == 2, "same value still updates previous majority");
    const CityView replacement{f.city, f.owner, {0, 0}};
    s.Initialize(replacement);
    check(s.entries.empty() && s.parent == &replacement && s.majority == 2, "clear rows on init");
    s.entries = {{1, 2, 4}, {1, 7, 9}};
    check(s.GetNumFollowers(1) == 2 && !s.GetNumFollowers(3), "first match");
    s.SetInitiated(1, true);
    s.SetInitiated(4, true);
    check(s.HasBeenInitiated(1) && !s.HasBeenInitiated(4) && !s.entries[1].initiated &&
          s.entries.size() == 2, "initiation first match and absent");
    s.SetInitiated(1, false);
    check(!s.HasBeenInitiated(1), "clear initiation");
}

void granary_and_population() {
    Fixture f;
    auto& s = f.state;
    // Archived Granary game, player 0 city, from before-player-0-0.bin.
    f.owner.id = 0;
    f.game.religions = {};
    f.city.population = 1;
    s.entries = {{none, 1, 12800, 0, true}};
    s.DoPopulationChange(0, f.game);
    check(f.record.events.empty() && !s.turns && s.entries[0].pressure == 12800, "no delta");
    f.city.population = 2;
    s.DoPopulationChange(1, f.game);
    check(s.entries == List{{none, 2, 25600, 0, true}} && s.majority == none &&
          s.previous_majority == none && s.next == none && s.turns == -1, "Granary round one");
    check(f.record.events == "CRPF" && f.record.before && f.record.responsible == none &&
          f.record.turns_on_report == -1, "count change without conversion");
    s.RecomputeNextReligion(f.game);
    check(s.next == none && s.turns == 0 && s.entries[0].pressure == 25600, "Granary round two");

    s.majority = 2;
    s.entries = {{2, 2, 25600}};
    f.city.population = 4;
    s.DoPopulationChange(2, f.game);
    check(s.entries == List{{2, 4, 51200, 0, true}}, "growth adds to existing majority");
    f.city.population = 1;
    s.DoPopulationChange(-3, f.game);
    check(s.entries == List{{2, 1, 51200, 0, true}}, "loss preserves pressure");
}

void allocation() {
    Fixture f;
    auto& s = f.state;
    f.city.population = 5;
    List list{{1, 0, 512}, {2, 0, 512}, {3, 0, 512}};
    s.RecomputeFollowersForList(list);
    check(list == List{{1, 1, 512, 205}, {2, 2, 512}, {3, 2, 512}},
          "307 Q8 quota, later remainders win ties and reset");
    s.entries = list;
    s.RecomputeFollowers(none, none, f.game);
    check(s.entries == list && s.majority == none && f.record.events.empty(), "no majority change");
    f.city.population = 3;
    list = {{1, 0, 5}};
    s.RecomputeFollowersForList(list);
    check(list[0].followers == 5, "truncated quota can overallocate");
    list = {{1, 1, -1}, {2, 1, 1}};
    const auto copy = list;
    s.RecomputeFollowersForList(list);
    check(list == copy, "nonpositive preview preserves rows");
    s.entries = copy;
    s.RecomputeFollowers(1, none, f.game);
    check(s.entries == List{{none, 3, 12800, 2, true}}, "live fallback is one pressure allotment");
    f.city.population = 0;
    s.entries = {{1, 7, 200}};
    s.RecomputeFollowers(1, none, f.game);
    s.RecomputeFollowersForList(s.entries);
    check(s.entries == List{{1, 7, 200}}, "empty population stops both paths");
    f.city.population = 201;
    try {
        s.RecomputeFollowersForList(s.entries);
        check(false, "zero quota must fail");
    } catch (const std::domain_error&) {}
}

void majority_and_conquest() {
    Fixture f;
    auto& s = f.state;
    check(s.ComputeReligiousMajority(f.game) == none, "empty");
    s.entries = {{1, 2, 900}, {2, 2, 900}};
    check(s.ComputeReligiousMajority(f.game) == 2, "equal half and pressure chooses last");
    List list{{1, 1, 900}, {2, 3, 800}};
    check(s.ComputeReligiousMajority(f.game, &list) == none, "both comparisons required");
    list[1].pressure = 901;
    check(s.ComputeReligiousMajority(f.game, &list) == 2, "explicit list");
    f.owner.suzerain = 4;
    s.OnPlayerGaveInfluenceToken(f.game);
    check(s.CanConvert(f.game) && s.majority == none, "no adoption effect");
    f.owner.adopts_ally_religions = true;
    s.OnPlayerGaveInfluenceToken(f.game);
    check(!s.CanConvert(f.game) && s.majority == none, "major skips token recompute");
    f.owner.is_major = false;
    s.entries = {{2, 3, 300}};
    s.OnPlayerGaveInfluenceToken(f.game);
    check(s.majority == 1 && !s.HasBeenInitiated(1) && !s.GetNumFollowers(1),
          "suzerain override without a row");
    f.owner.suzerain = 6;
    check(s.CanConvert(f.game) && s.ComputeReligiousMajority(f.game) == 2, "type zero cannot force");
    f.owner.suzerain = none;
    check(s.CanConvert(f.game), "no suzerain");

    PlayerReligion new_owner{8};
    c6::City conquered{2, 0};
    CityView replacement{conquered, new_owner, {3, 2}};
    s.DoConquest(1, 8, replacement, f.game);
    check(s.parent == &replacement && s.majority == 2 && s.previous_majority == 1 &&
          s.GetNumFollowers(2) == 2 && f.record.owner == 8 && f.record.previous == 1,
          "conquest rebinds before recomputation");
}

void change_effects() {
    Fixture f;
    auto& s = f.state;
    f.owner.id = 8;
    f.owner.level = minor_level;
    f.owner.is_major = false;
    s.entries = {{none, 3, 300}};
    s.AddReligiousPressure(1, 600, 4, f.game);
    check(f.record.events == "ECRPF" && f.record.previous == none && f.record.current == 1 &&
          f.record.sender == 4 && f.record.recipient == 8 && !f.record.before && f.record.after &&
          f.record.responsible == 4 && s.GetNumFollowers(1) == 2, "first conversion envoy order");
    f.record.events.clear();
    s.RecomputeFollowers(1, 4, f.game);
    check(f.record.events.empty() && s.previous_majority == 1, "unchanged count suppresses effects");
    f.city.population = 6;
    s.RecomputeFollowers(1, 4, f.game);
    check(f.record.events == "CRPF" && f.record.before, "already initiated");
    f.owner.id = 5;
    f.owner.level = 0;
    for (auto actor : {none, 5, 4}) {
        f.record.events.clear();
        s.entries[1].followers = 0;
        s.RecomputeFollowers(1, actor, f.game);
        check(f.record.events == (actor == 4 ? "CRPDF" : "CRPF"), "foreign conversion condition");
    }
    f.record.events.clear();
    s.AddReligiousPressure(2, 10000, 4, f.game);
    check(s.majority == 2 && f.record.events == "CRPF", "own founded religion excludes diplomacy");
}

void change_pressure() {
    Fixture f;
    auto& s = f.state;
    List rows{{none, 1, 300}, {1, 1, 501, 33, true}, {2, 1, 501}};
    s.AddReligiousPressureToList(1, -30, rows);
    s.AddReligiousPressureToList(3, 0, rows);
    check(rows[1] == ReligionInCity{1, 1, 471, 33, true} && rows.back() == ReligionInCity{3},
          "preserve fields and append zero");
    s.RemoveOtherReligionsFromList(1, 50, rows);
    check(rows == List{{none, 1, 300}, {1, 1, 471, 33, true}, {2, 1, 250}, {3}},
          "scale other rows with truncation");
    s.entries = rows;
    Id projected = none;
    std::int32_t followers = -1;
    s.SimulateSpreadReligion(3, 100, 600, projected, followers, f.game);
    check(projected == 3 && followers == 2 && rows == s.entries &&
          s.majority == none && f.record.events.empty(), "copy before preview");
    s.SimulateSpreadReligion(3, 100, 1, projected, followers, f.game);
    check(projected == none && followers == 0, "return target count separately");
    s.RemoveOtherReligions(1, 100);
    check(s.entries == List{{none, 1, 300}, {1, 1, 471, 33, true}} && f.record.events.empty(),
          "removal preserves unaffiliated and delays recompute");
    s.entries.push_back({3, 0, 0});
    s.RemovePressureOneReligion(1, 171, 4, f.game);
    check(s.entries == List{{none, 1, 300, 100}, {1, 2, 300, 0, true}} && s.majority == 1 &&
          f.record.responsible == 4, "positive rows only and recompute");
    s.RemovePressureOneReligion(1, 300, 4, f.game);
    check(s.entries.size() == 1 && s.entries.front().followers == 3 && s.majority == none,
          "exact removal");

    s.entries = {{1, 2, 600}, {2, 1, 300}};
    check(s.PressureNeededForMajority(2) == 1156, "odd population rounds up");
    f.city.population = 4;
    check(s.PressureNeededForMajority(1) == 556, "even population");
    f.city.population = 0;
    check(!s.PressureNeededForMajority(1), "empty population");
    f.city.population = 3;
    s.entries = {{none, 2, 300}, {1, 1, 600}};
    f.game.rules.holy_city_per_pop = 0;
    s.DoReligionFounded(2, f.game);
    check(s.entries.size() == 2 && s.entries[1].pressure == 656 && s.majority == 2,
          "founding removes competitors before required pressure");
    f.game.rules.holy_city_per_pop = 200;
    s.DoReligionFounded(1, f.game);
    check(s.entries.size() == 2 && s.entries[1].pressure == 600 * unit, "holy city amount wins");
}

void force_followers() {
    Fixture f;
    auto& s = f.state;
    f.city.population = 4;
    s.entries = {{1, 1, 50 * unit}, {2, 3, 150 * unit}};
    s.majority = 2;
    s.AddOneFollower(1, f.game);
    check(s.entries[0].pressure == 100 * unit && s.entries[1].pressure == 150 * unit - 1023,
          "subtract product of separate Q8 quotients");
    s.AddOneFollower(3, f.game);
    check(s.entries.size() == 2 && s.entries[0].pressure < 100 * unit, "no missing target insertion");
    s.SetAllCityToReligion(1, f.game);
    check(s.entries == List{{1, 4, 200 * unit, 0, true}} && s.majority == 1,
          "single replacement row");
    s.AddOneFollower(1, f.game);
    check(s.entries[0].pressure == 200 * unit, "no other pressure");
    s.entries = {{1, 1, -100}, {2, 3, 100}};
    s.majority = 2;
    s.AddOneFollower(1, f.game);
    check(s.entries[1].pressure == 12900, "zero total gives pressure to previous majority");
}

void outgoing_pressure() {
    Fixture f;
    auto& s = f.state;
    auto& owner = f.owner;
    auto& rules = f.game.rules;
    check(!s.GetPressureFromCity(f.game), "no majority");
    s.majority = 3;
    check(!s.GetPressureFromCity(f.game), "missing religion record");
    s.majority = 1;
    check(s.GetPressureFromCity(f.game) == 256, "ordinary city");
    constexpr Site sites[] = {{false, true}, {true, false}, {true, true}};
    f.view.districts = std::span(sites).first(2);
    check(!s.HasHolySite(), "unbuilt or not allowed");
    f.view.buildings = sites;
    check(s.HasHolySite() && s.GetPressureFromCity(f.game) == 512, "building holy site");
    f.view.buildings = {};
    f.view.districts = sites;
    owner.holy_sites_as_holy_cities = true;
    check(s.HasHolySite() && s.GetPressureFromCity(f.game) == 1024, "district treated as holy city");
    f.view.districts = {};
    owner.suzerain = 4;
    owner.ally_capital_as_holy_city = true;
    check(s.GetPressureFromCity(f.game) == 1024, "suzerain founded");
    owner.suzerain = 5;
    check(s.GetPressureFromCity(f.game) == 256, "different religion");
    f.view.location = {2, 2};
    owner.spread_modifier = -10;
    owner.tech_modifier = 20;
    owner.has_spread_tech = true;
    check(owner.GetSpreadModifier() == -10, "no tech id");
    owner.spread_tech = 10;
    check(owner.GetSpreadModifier() == 10, "tech bonus");
    owner.has_spread_tech = false;
    check(owner.GetSpreadModifier() == -10, "tech required");
    s.ChangePressureModifier(20);
    s.ChangePressureModifier(-2);
    f.view.project_modifier = 5;
    rules.speed_percent = 150;
    check(s.pressure_modifier == 18 && s.GetPressureFromCity(f.game) == 771,
          "real holy city times 113 percent, then speed");
    check(rules.AdjustForGameSpeedInverted(-257) == -171, "signed speed truncation");
    rules.speed_percent = 0;
    check(rules.AdjustForGameSpeedInverted(901) == 901, "zero speed");
    rules.speed_percent = 1;
    constexpr auto max = std::numeric_limits<Q8>::max();
    check(rules.AdjustForGameSpeedInverted(max) == max &&
          rules.AdjustForGameSpeedInverted(-max) == -max - 1, "clamp both extremes");
}

void incoming_and_forecast() {
    Fixture f;
    auto& target = f.state;
    auto& source_owner = f.owner;
    auto& game = f.game;
    auto& record = f.record;
    target.majority = 2;
    target.entries = {{2, 5, 11 * unit}, {1, 1, 3 * unit}};
    CityView source_view{f.city, source_owner, {4, 2}};
    CityReligion source{&source_view};
    source.majority = 1;
    CityReligion* cities[]{&target, &source};
    game.ever_alive_cities = cities;
    game.alive_cities = cities;
    source_owner.spread_distance = 1;
    record.alliance = true;
    check(!source_owner.GetAdjacentCityReligiousPressure(1, source, target, game) &&
          record.first == 4 && record.second == 5 && record.queries == "A",
          "founder alliance blocks both channels");
    record.alliance = false;
    record.queries.clear();
    target.SetReligionIgnorePressure(true);
    check(target.IsReligionIgnorePressure() && !target.GetTotalPressureOnCity(1, game) &&
          record.queries == "A", "ignore other founders");
    source.majority = 2;
    check(target.GetTotalPressureOnCity(2, game) == unit, "allow target owner's religion");
    source.majority = 1;
    source_owner.id = 8;
    check(target.GetTotalPressureOnCity(1, game) == unit, "no founded record allows pressure");
    source_owner.id = 5;
    target.SetReligionIgnorePressure(false);
    record.outgoing = 10;
    record.reverse = 20;
    record.queries.clear();
    check(target.GetTotalPressureOnCity(1, game) == 286 && record.queries == "AOB",
          "inclusive range, source excluded by location, both trade directions");
    source_owner.spread_distance = 0;
    check(target.GetTotalPressureOnCity(1, game) == 30 &&
          !target.GetTotalPressureOnCity(2, game), "routes extend beyond spread range");
    record.outgoing = -30;
    check(!target.GetTotalPressureOnCity(1, game), "skip net negative sources");
    record.outgoing = record.reverse = 0;
    source_owner.spread_distance = 1;

    game.rules.adjacent_distance = 1;
    source_view.location = {5, 2};
    game.MarkNearbyCitiesDirty(f.view.location);
    check(target.turns == -1 && !source.turns, "strict double range includes self");
    source_view.location = {4, 2};
    game.MarkNearbyCitiesDirty(f.view.location);
    check(source.turns == -1, "neighbor dirty");
    target.RecomputeNextReligion(game);
    check(target.next == 1 && target.turns == 9, "four pressure deficit over half per turn plus one");
    record.queries.clear();
    target.RecomputeNextReligion(game);
    check(record.queries.empty(), "clean forecast remains cached");
    target.SetNextReligionDirty();
    check(target.next == none && target.turns == -1, "invalidate both fields");
    source.majority = 2;
    target.RecomputeNextReligion(game);
    check(target.next == none && !target.turns, "already majority");
    CityView other_view{f.city, source_owner, {3, 3}};
    CityReligion other{&other_view};
    other.majority = 1;
    CityReligion* both[]{&other, &source};
    game.ever_alive_cities = both;
    target.SetNextReligionDirty();
    target.RecomputeNextReligion(game);
    check(target.next == none && !target.turns, "half of incoming pressure is insufficient");
}

} // namespace

int main() {
    try {
        lookup_and_state();
        granary_and_population();
        allocation();
        majority_and_conquest();
        change_effects();
        change_pressure();
        force_followers();
        outgoing_pressure();
        incoming_and_forecast();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

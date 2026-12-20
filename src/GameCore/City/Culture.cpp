#include "GameCore/Player/Diplomacy.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/FoundCity/CityHexspace.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/District/Instance.hpp"

#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"

#include <algorithm>

namespace Simulation::Tourism {
namespace {
Int add(Int a, Int b) { return Int(Hash(a) + Hash(b)); }
Int subtract(Int a, Int b) { return Int(Hash(a) - Hash(b)); }
Int percent(Int amount, Int rate) { return Int(Hash(amount) * Hash(rate)) / 100; }
Int q8(Int amount) { return Int(Hash(amount) << 8); }

const Initialization::GrantPlayer& owner(const City& city) {
    return city.record.GetCulture().GetPlayer(city.rules.world.grants);
}

GameCore::Player::Culture& edit_culture(const City& city) {
    return city.record.GetCulture().EditPlayer(city.rules.world.grants).culture;
}

bool is_holy_city(const City& city) {
    const auto& world = city.rules.world;
    const auto* holy = owner(city).religion.GetHolyCity(world.religions);
    if (!holy) return false;
    // The native comparison uses the recycled city ID even after a transfer.
    const auto& cities = world.players.at(holy->parent->owner.id).cities;
    const auto found = cities.find(city.record.GetID());
    return found != cities.end() && &found->second.faith == holy;
}

template<class Match>
Int modifier(const City& city, Match match) {
    Int result = 100;
    for (const auto& row : city.modifiers)
        if (match(row)) result = add(result, subtract(row.percent, 100));
    return result;
}

template<class Visit>
void visit_owned_plots(const City& city, Visit visit) {
    const auto* yields = city.rules.world.yield_rules;
    if (!yields) return;
    const auto count = FoundCity::CityHexspace::GetNumPlots();
    for (Hash i = 0; i < count; ++i) {
        const auto* plot = FoundCity::CityHexspace::GetPlotFromCityIndex(yields->map, city.record, i);
        if (!plot) continue;
        const auto& data = yields->plots.at(plot->index);
        if (data.owner == city.record.key.owner && data.city_id == city.record.key.id)
            visit(*yields, *plot, data);
    }
}
} // namespace

City::City(GameCore::City::Instance& city, const Rules& rules, const Relics::Buildings* buildings,
           std::span<const District* const> districts)
    : record(city), rules(rules), buildings(buildings), districts(districts),
      modifiers(city.turn.culture.tourism_modifiers),
      improvement_percent(city.turn.culture.improvement_percent),
      park_percent(city.turn.culture.park_percent),
      per_feature(city.turn.culture.per_feature) {}

// Linux XP2 RVA 0x2880bd0
Int City::GetReligiousTourismModifier() const {
    return modifier(*this, [](const Modifier& row) { return row.religious; });
}

// Linux XP2 RVA 0x2881730
Int City::GetImprovementTourismModifier(Int type) const {
    return modifier(*this, [=](const Modifier& row) { return row.improvement == type; });
}

// Linux XP2 RVA 0x2881780
Int City::GetGreatWorkTourismModifier(Int object) const {
    return modifier(*this, [=](const Modifier& row) { return row.object == object; });
}

// Linux XP2 RVA 0x28817d0
Int City::GetWonderTourismModifier() const {
    return modifier(*this, [](const Modifier& row) { return row.wonder; });
}

} // namespace Simulation::Tourism

namespace GameCore::City {

// Linux XP2 RVA 0x2881610
void Culture::ChangeTourism(ImprovementTypes improvement, GreatWorkObjectTypes object,
                            bool wonder, bool religious, int scalingFactor, int modifierId) {
    if (scalingFactor > 0) {
        tourism_modifiers.push_back({int(improvement), int(object), wonder, religious, scalingFactor, modifierId});
    } else if (scalingFactor < 0) {
        const auto previous = tourism_modifiers;
        tourism_modifiers.clear();
        for (const auto& row : previous) {
            if (row.improvement != int(improvement) || row.object != int(object) || row.wonder != wonder ||
                row.religious != religious || row.source != modifierId)
                tourism_modifiers.push_back(row);
        }
    }
}

// Linux XP2 RVA 0x242b370
void Culture::ChangeImprovementTourismModifier(std::int32_t delta) {
    improvement_percent = Simulation::Tourism::add(improvement_percent, delta);
}

// Linux XP2 RVA 0x242b390
void Culture::ChangeNationalParkTourismModifier(std::int32_t delta) {
    park_percent = Simulation::Tourism::add(park_percent, delta);
}

// Linux XP2 RVA 0x242b4f0
void Culture::ChangeTourismPerFeature(std::int32_t delta) {
    per_feature = Simulation::Tourism::add(per_feature, delta);
}

// Linux XP2 RVA 0x242bf30
void Culture::ChangeLoyaltyFromGreatWorksCitizen(std::int32_t delta) {
    citizens_per_work = Simulation::Tourism::add(citizens_per_work, delta);
}

} // namespace GameCore::City

namespace Simulation::Tourism {

void City::ChangeImprovementTourismModifier(Int delta) { record.EditCulture().ChangeImprovementTourismModifier(delta); }
void City::ChangeNationalParkTourismModifier(Int delta) { record.EditCulture().ChangeNationalParkTourismModifier(delta); }
void City::ChangeTourismPerFeature(Int delta) { record.EditCulture().ChangeTourismPerFeature(delta); }

// Linux XP2 RVA 0x28831f0
Int City::GetImprovementTourismModifier() const { return improvement_percent; }

// Linux XP2 RVA 0x2882d70
Int City::GetNationalParkTourismModifier() const { return park_percent; }

// Linux XP2 RVA 0x2883200
Int City::GetTourismPerFeature() const { return per_feature; }

void District::ChangeTourismChange(Int delta) {
    const auto* district = yields.state.instance;
    if (district && district->native) district->native->ChangeTourismChange(delta);
    else change = add(change, delta);
}

Int District::GetTourismChange() const {
    const auto* district = yields.state.instance;
    return district && district->native ? district->native->GetTourismChange() : change;
}

void District::ChangeTourismAdjacencyYieldModifier(Int yield, Int delta) {
    if (const auto* district = yields.state.instance; district && district->native)
        return district->native->ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes(yield), delta);
    if (std::size_t(yield) < adjacency_percent.size())
        adjacency_percent[yield] = add(adjacency_percent[yield], delta);
}

Int District::GetTourismAdjacencyYieldModifier(Int yield) const {
    if (const auto* district = yields.state.instance; district && district->native)
        return district->native->GetTourismAdjacencyYieldModifier(GameCore::YieldTypes(yield));
    return std::size_t(yield) < adjacency_percent.size() ? adjacency_percent[yield] : 0;
}

// Linux XP2 RVA 0x291f4e0
Int District::GetAllCalculatedTourismAdjacencyYieldModifier() const {
    Int total = 0;
    for (Int i = 0; i < Int(yields.YieldCount()); ++i)
        if (CalculateTourismAdjacencyYieldModifier(i) > 0)
            total = add(total, CalculateTourismAdjacencyYieldModifier(i));
    return total;
}

// Linux XP2 RVA 0x291f540
Int District::CalculateTourismAdjacencyYieldModifier(Int yield) const {
    const auto rate = GetTourismAdjacencyYieldModifier(yield);
    return rate > 0 ? percent(yields.GetAdjacencyYield(yield, true), rate) : 0;
}

// Linux XP2 RVA 0x2880f80
Int City::GetTourismFromDistricts() const {
    Int total = 0;
    for (const auto* district : districts) {
        if (!district) continue;
        total = add(total, district->GetTourismChange());
        for (Int yield = 0; yield < Int(district->yields.YieldCount()); ++yield)
            total = add(total, district->CalculateTourismAdjacencyYieldModifier(yield));
    }
    return total;
}

// Linux XP2 RVA 0x21f1570
Int NameToTourismSourceType(Hash name) {
    switch (name) {
    case 0x0f2d98d8: return 0;
    case 0xaf913cfe: return 1;
    case 0x9cbcac7e: return 2;
    case 0xade3d024: return 3;
    case 0x7c5d7d67: return 4;
    case 0x5e90a70c: return 5;
    case 0xd73035a6: return 6;
    default: return -1;
    }
}

// Linux XP2 RVA 0x28824a0
Int City::GetTourismFromImprovementOnPlot(Int source, const GameCore::Map::Improvement::Yields& yields,
        const GameCore::Map::IInstance::Plot& plot, Int rate, const City* owning_city) {
    Int amount;
    if (source == 6) {
        amount = yields.GetAppeal(plot);
    } else {
        const auto player = yields.plots.at(plot.index).owner;
        const auto full = yields.GetYield(plot, source, player, false);
        amount = subtract(full, yields.GetYield(plot, source, player, true));
    }
    if (rate != 100) amount = percent(amount, rate);
    if (owning_city && owning_city->GetImprovementTourismModifier() > 0)
        amount = percent(amount, add(100, owning_city->GetImprovementTourismModifier()));
    return amount;
}

namespace {
template<class Visit>
void visit_improvements(const City& city, Visit visit) {
    const auto& grants = city.rules.world.grants;
    const auto& player = owner(city);
    visit_owned_plots(city, [&](const GameCore::Map::Improvement::Yields& yields, const GameCore::Map::IInstance::Plot& plot,
                               const PlotYield::Plot& data) {
        const auto type = data.GetImprovementType();
        if (type == -1) return;
        const auto it = city.rules.improvements.find(yields.defs.improvements.at(type).hash);
        if (it == city.rules.improvements.end()) return;
        const auto& row = it->second;
        if (row.civic != -1 && !player.culture.HasCivic(grants.civics, row.civic)) return;
        if (row.tech != -1 && !player.techs.HasTech(grants.techs, row.tech)) return;
        visit(plot.index, City::GetTourismFromImprovementOnPlot(NameToTourismSourceType(row.source),
            yields, plot, city.GetImprovementTourismModifier(type), &city));
    });
}
} // namespace

// Linux XP2 RVA 0x2880c30
Int City::GetTourismFromImprovements() const {
    Int total = 0;
    visit_improvements(*this, [&](Int, Int amount) { total = add(total, amount); });
    return total;
}

// Linux XP2 RVA 0x28825a0
Int City::GetTourismFromFeatureOnPlot(const PlotYield::Plot& plot) const {
    return GetTourismPerFeature() > 0 && plot.feature != -1 ? GetTourismPerFeature() : 0;
}

// Linux XP2 RVA 0x2880e50
Int City::GetTourismFromFeatures() const {
    Int total = 0;
    visit_owned_plots(*this, [&](const auto&, const auto&, const PlotYield::Plot& data) {
        if (data.feature != -1) total = add(total, GetTourismFromFeatureOnPlot(data));
    });
    return total;
}

// Linux XP2 RVA 0x2867710
Int City::GetTourismFromOneWonder(Int building) const {
    const auto& row = rules.buildings.at(building);
    if (!rules.advanced_era_wonder) return rules.wonder_base;

    const auto& grants = rules.world.grants;
    const auto& eras = grants.game.config.eras;
    Int unlocked = 1;
    if (row.civic != -1) {
        unlocked = eras.at(grants.civics.definitions.at(row.civic).era).chronology;
    } else if (row.tech != -1) {
        unlocked = eras.at(grants.techs.definitions.at(row.tech).era).chronology;
    }
    const auto era = grants.game.players.at(record.key.owner).era;
    const auto elapsed = std::max(0, subtract(eras.at(era).chronology, unlocked));
    const auto amount = add(rules.wonder_base, elapsed);
    const auto rate = GetWonderTourismModifier();
    return rate == 100 ? amount : percent(amount, rate);
}

// Linux XP2 RVA 0x2867670
Int City::GetTourismFromWonders() const {
    Int total = 0;
    for (Int i = 0; i < Int(rules.buildings.size()); ++i) {
        if (record.buildings.HasBuilding(i) && !record.buildings.IsPillaged(i) && rules.buildings[i].wonder)
            total = add(total, GetTourismFromOneWonder(i));
    }
    return total;
}

// Linux XP2 RVA 0x26ac310
bool Rules::IsGreatWorkReligious(Int type) const {
    if (!great_works || std::size_t(type) >= great_works->rules.definitions.size()) return false;
    return works.at(type).religious
        || great_works->rules.definitions[type].object == great_works->RelicObject();
}

// Linux XP2 RVA 0x2a7cd20
Int GetGreatWorkObjectTourismModifier(const GameCore::Player::Culture& player, Int object) {
    if (object != -1)
        for (const auto& row : player.great_work_tourism)
            if (row.type == object) return row.modifier;
    return 0;
}

// Linux XP2 RVA 0x2a7cdf0
bool GetGreatWorkObjectNoTourism(const GameCore::Player::Culture& player, Int object) {
    if (object != -1)
        for (const auto& row : player.great_work_tourism)
            if (row.type == object) return row.no_tourism;
    return false;
}

// Linux XP2 RVA 0x2869d70
Int GetAllGreatWorksTourismReplacement(const GameCore::Player::Culture& player) {
    return player.all_great_works_tourism_modifier;
}

namespace {
// A creator is counted once per matching row in the yield path and once per
// work in the tourism path. The two penalties use distinct building columns.
Int creator_amount(const City& city, Int type, Int building, Int amount, bool yield,
                   std::vector<Hash>& creators) {
    const auto& rules = city.rules;
    const auto& game = *rules.great_works;
    const auto& defs = game.rules;
    const auto& work = defs.definitions.at(type);
    const auto object = work.object;
    const bool exempt = game.objects
        ? object == game.objects->artifact || object == game.objects->writing ||
          object == game.objects->music || object == game.objects->hero || object == game.objects->product
        : object == rules.artifact || object == rules.writing || object == rules.music ||
          object == rules.hero || object == rules.product;
    if (object == game.RelicObject() || exempt
        || city.buildings->IsBuildingThemedCorrectly(building, game, &owner(city).culture))
        return amount;
    if (!work.person) return 0;
    const auto hash = GameCore::Utilities::MakeHash(work.person->c_str());
    if (std::ranges::find(creators, hash) == creators.end()) {
        creators.push_back(hash);
        return amount;
    }
    if (std::size_t(building) >= defs.buildings.size() || defs.buildings[building].rows.empty()) return 0;
    const auto& row = rules.buildings.at(building);
    return yield ? row.non_unique_person_yield : row.non_unique_person;
}
} // namespace

// Linux XP2 RVA 0x2866cd0
Int City::GetBuildingYieldFromGreatWorks(Int yield, Int building) const {
    if (!buildings || !rules.great_works) return 0;
    const auto& game = *rules.great_works;
    const auto& culture = record.GetCulture();
    const auto& player = owner(*this).culture;
    Int total = 0;
    for (const auto& row : buildings->works) {
        if (row.building != building) continue;
        std::vector<Hash> creators;
        for (const auto& slot : row.slots) {
            if (slot.work == -1) continue;
            const auto type = game.works.at(slot.work).type;
            if (type == -1) continue;
            const auto object = game.rules.definitions.at(type).object;
            Int amount = 0;
            for (const auto& change : rules.works.at(type).yields) {
                if (change.yield != -1 && change.yield == yield)
                    amount = add(amount, creator_amount(*this, type, building, change.amount, true, creators));
            }
            amount = add(amount, culture.GetGreatWorkYieldChange(object, yield));
            const auto rate = culture.GetGreatWorkYieldModifier(object, yield);
            total = add(total, rate == 100 ? amount : percent(amount, rate));
        }
        if (buildings->IsBuildingThemedCorrectly(building, game, &player)
            && std::size_t(building) < game.rules.buildings.size()) {
            Int bonus = 0;
            for (const auto& rule : game.rules.buildings[building].rows)
                bonus = add(bonus, rule.yield_multiplier);
            bonus = std::max(bonus, player.GetAllGreatWorksYieldReplacement());
            if (bonus != 0) total = percent(total, add(100, bonus));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2866c60
Int City::GetYieldFromGreatWorks(Int yield) const {
    Int total = 0;
    if (buildings)
        for (const auto& row : buildings->works)
            total = add(total, GetBuildingYieldFromGreatWorks(yield, row.building));
    return total;
}

// Linux XP2 RVA 0x2867210
Int City::GetBuildingTourismFromGreatWorks(bool religious, Int building) const {
    if (!buildings || !rules.great_works) return 0;
    const auto& game = *rules.great_works;
    const auto& defs = game.rules;
    const auto& player = owner(*this).culture;
    const bool defined = std::size_t(building) < defs.buildings.size();
    Int total = 0;
    for (const auto& row : buildings->works) {
        if (row.building != building) continue;
        std::vector<Hash> creators;
        for (const auto& slot : row.slots) {
            if (slot.work == -1) continue;
            const auto type = game.works.at(slot.work).type;
            if (type == -1) continue;
            const auto& work = defs.definitions.at(type);
            const auto object = work.object;
            if (GetGreatWorkObjectNoTourism(player, object)) continue;

            const Int amount = creator_amount(*this, type, building, rules.works.at(type).tourism,
                                              false, creators);
            // An unthemed creator can be counted even when this work belongs to the other group.
            if (rules.IsGreatWorkReligious(type) != religious) continue;
            auto rate = add(GetGreatWorkTourismModifier(object),
                            GetGreatWorkObjectTourismModifier(player, object));
            if (buildings->IsBuildingThemedCorrectly(building, game, &player) && defined) {
                Int bonus = 0;
                for (const auto& rule : defs.buildings[building].rows)
                    bonus = add(bonus, rule.tourism_multiplier);
                rate = add(rate, std::max(bonus, GetAllGreatWorksTourismReplacement(player)));
            }
            if (religious) rate = add(rate, subtract(GetReligiousTourismModifier(), 100));
            total = add(total, rate == 100 ? amount : percent(amount, rate));
        }
    }
    return total;
}

// Linux XP2 RVA 0x28671a0
Int City::GetTourismFromGreatWorks(bool religious) const {
    Int total = 0;
    if (buildings)
        for (const auto& row : buildings->works)
            total = add(total, GetBuildingTourismFromGreatWorks(religious, row.building));
    return total;
}

// Linux XP2 RVA 0x28809e0
Int City::GetReligiousTourism() const {
    const auto& player = owner(*this);
    const Int holy = is_holy_city(*this) ? percent(rules.holy_city, GetReligiousTourismModifier()) : 0;
    const auto total = add(holy, GetTourismFromGreatWorks(true));
    return percent(total, add(100, player.culture.GetTourismModifier()));
}

// Linux XP2 RVA 0x2880ac0
Int City::GetNonreligiousTourism() const {
    auto total = GetTourismFromGreatWorks(false);
    total = add(total, GetTourismFromWonders());
    total = add(total, GetTourismFromImprovements());
    total = add(total, GetTourismFromFeatures());
    total = add(total, GetTourismFromDistricts());
    total = add(total, record.GetCulture().GetTourismFromGreenEnergy());
    const auto* manager = rules.parks;
    if (!manager && rules.world.grants.game.components)
        manager = GameCore::Game::NationalParks::Get(*rules.world.grants.game.components);
    auto parks = manager ? manager->GetParkTourismForCity(record) : 0;
    if (GetNationalParkTourismModifier() > 0)
        parks = percent(parks, add(100, GetNationalParkTourismModifier()));
    total = add(total, parks);
    return percent(total, add(100, owner(*this).culture.GetTourismModifier()));
}

// Linux XP2 RVA 0x28809c0
Int City::GetTourism() const {
    const auto religious = GetReligiousTourism();
    return add(religious, GetNonreligiousTourism());
}

// Linux XP2 RVA 0x2881120
void City::RecordTourismFromDistricts() const {
    auto& culture = edit_culture(*this);
    for (const auto* district : districts) {
        if (!district) continue;
        const auto plot = district->yields.plot.index;
        const auto change = district->GetTourismChange();
        if (change > 0) culture.AddTourismAtPlot(plot, change);
        if (district->allows_holy_city && is_holy_city(*this))
            culture.AddTourismAtPlot(plot, percent(rules.holy_city, GetReligiousTourismModifier()));
    }
}

// Linux XP2 RVA 0x28812b0
void City::RecordTourismFromImprovements() const {
    auto& culture = edit_culture(*this);
    visit_improvements(*this, [&](Int plot, Int amount) { culture.AddTourismAtPlot(plot, amount); });
}

// Linux XP2 RVA 0x28814d0
void City::RecordTourismFromFeatures() const {
    auto& culture = edit_culture(*this);
    if (GetTourismPerFeature() <= 0) return;
    visit_owned_plots(*this, [&](const auto&, const GameCore::Map::IInstance::Plot& plot, const PlotYield::Plot& data) {
        if (data.feature != -1) culture.AddTourismAtPlot(plot.index, GetTourismFromFeatureOnPlot(data));
    });
}

// Linux XP2 RVA 0x2867840
void City::RecordTourismFromGreatWorks() const {
    auto& culture = edit_culture(*this);
    if (!buildings) return;
    for (const auto& row : buildings->works) {
        const auto religious = GetBuildingTourismFromGreatWorks(true, row.building);
        const auto amount = add(religious, GetBuildingTourismFromGreatWorks(false, row.building));
        if (amount > 0) culture.AddTourismAtPlot(record.buildings.GetBuildingLocation(row.building), amount);
    }
}

// Linux XP2 RVA 0x28678f0
void City::RecordTourismFromWonders() const {
    auto& culture = edit_culture(*this);
    for (Int i = 0; i < Int(rules.buildings.size()); ++i) {
        if (record.buildings.HasBuilding(i) && !record.buildings.IsPillaged(i) && rules.buildings[i].wonder)
            culture.AddTourismAtPlot(record.buildings.GetBuildingLocation(i), GetTourismFromOneWonder(i));
    }
}

// Linux XP2 RVA 0x28810d0
void City::RecordTourism() const {
    RecordTourismFromDistricts();
    RecordTourismFromImprovements();
    RecordTourismFromFeatures();
    RecordTourismFromGreatWorks();
    RecordTourismFromWonders();
}

// Linux XP2 RVA 0x2a7c070
bool Player::HasSlotForGreatWork(Int work, WorkerCityID* city, Int* building) const {
    for (const auto& current : cities) {
        if (!current.buildings || !current.rules.great_works) continue;
        if (!current.buildings->CanAddGreatWork(work, *current.rules.great_works, building)) continue;
        if (city) *city = current.record.key;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a7c5c0
void Player::GetGreatWorksInCity(Hash city, std::vector<Int>& output) const {
    for (const auto& current : cities) {
        if (current.record.key.id != city) continue;
        if (current.buildings && current.rules.great_works)
            current.buildings->GetGreatWorks(*current.rules.great_works, output);
        return;
    }
}

// Linux XP2 RVA 0x2aab450
Int Player::GetTourismFromAlliances() const {
    if (!treaties) return 0;
    const auto type = treaties->AllianceIndex(0x40c39831);
    const auto ally = treaties->GetPlayerWithAllianceType(id, type);
    if (ally == -1) return 0;
    const int alliance_percent = treaties->relations.player(id).AllianceTourismMultiplier();
    if (!alliance_percent) return 0;
    const auto factor_q8 = q8(alliance_percent) / 100;
    const auto* player = valid_player ? valid_player(ally) : nullptr;
    if (!player) return 0;
    Int total = 0;
    for (const auto& city : player->cities) {
        const auto base_q8 = q8(city.GetTourism());
        total = add(total, Int((std::int64_t{base_q8} * factor_q8) >> 8));
    }
    return total;
}

// Linux XP2 RVA 0x2b83350
GameAttribute Player::CalculateTourism(bool /*track*/) const {
    GameAttribute result;
    for (const auto& city : cities) {
        if (!city.record.queue.effects.delayed_death)
            result.base.total_q8 = add(result.base.total_q8, q8(city.GetTourism()));
    }
    if (result.Value() != 0) {
        const auto scaled = Int(Hash(GetTourismFromAlliances()) * 100);
        result.modifier.total_q8 = Int(std::int64_t{scaled} * 256 / result.Value());
    }
    return result;
}

// Linux XP2 RVA 0x2b83580
Int Player::GetTourism() const { return CalculateTourism(false).Value(); }

} // namespace Simulation::Tourism

namespace GameCore::Player {

// Linux XP2 RVA 0x2a79f20
int Culture::GetTourismAt(int index, const Simulation::Tourism::Rules& rules,
                                std::span<const Simulation::Tourism::City> cities) const {
    const auto& world = rules.world;
    const auto& yields = *world.yield_rules;
    const auto& plot = *yields.map.GetPlot(index);
    const auto& data = yields.plots.at(index);
    if (data.owner == -1) return 0;

    const auto& player = world.grants.players.at(data.owner);
    const auto rate = Simulation::Tourism::add(100, GetTourismModifier());
    const auto city = std::ranges::find_if(cities, [&](const Simulation::Tourism::City& candidate) {
        return candidate.record.key == Simulation::WorkerCityID{data.owner, data.city_id};
    });
    int total = 0;
    auto contribute = [&](int amount) {
        total = Simulation::Tourism::add(total, Simulation::Tourism::percent(amount, rate));
    };

    const auto district_type = data.GetDistrictType();
    const auto improvement = data.GetImprovementType();
    if (district_type != -1) {
        if (city != cities.end()) {
            const auto found = std::ranges::find_if(city->districts, [&](const Simulation::Tourism::District* district) {
                return district && district->yields.plot.location == plot.location;
            });
            if (found != city->districts.end()) {
                const auto& district = **found;
                std::vector<int> buildings;
                city->record.buildings.GetBuildingsAtLocation(index, buildings);
                if (district.allows_holy_city && Simulation::Tourism::is_holy_city(*city)
                    && player.religion.GetReligionCreated(world.religions))
                    contribute(rules.holy_city);
                if (const auto change = district.GetTourismChange(); change > 0) contribute(change);
                if (const auto bonus = district.GetAllCalculatedTourismAdjacencyYieldModifier(); bonus > 0)
                    contribute(bonus);
                if (yields.defs.districts.at(district_type).internal_only && !buildings.empty()) {
                    const auto wonder = city->GetTourismFromOneWonder(buildings.front());
                    if (wonder > 0) contribute(wonder);
                }
                for (const auto building : buildings) {
                    const auto religious = city->GetBuildingTourismFromGreatWorks(true, building);
                    const auto amount = Simulation::Tourism::add(religious, city->GetBuildingTourismFromGreatWorks(false, building));
                    if (amount > 0) contribute(amount);
                }
            }
        }
    } else if (improvement != -1) {
        const auto row = rules.improvements.find(yields.defs.improvements.at(improvement).hash);
        if (row != rules.improvements.end()) {
            const auto& def = row->second;
            if ((def.civic == -1 || player.culture.HasCivic(world.grants.civics, def.civic))
                && (def.tech == -1 || player.techs.HasTech(world.grants.techs, def.tech))
                && city != cities.end()) {
                contribute(Simulation::Tourism::City::GetTourismFromImprovementOnPlot(
                    Simulation::Tourism::NameToTourismSourceType(def.source), yields, plot,
                    city->GetImprovementTourismModifier(improvement), &*city));
            }
        }
    } else if (data.feature != -1 && city != cities.end()) {
        // Feature output bypasses the player's percentage in this query.
        total = city->GetTourismPerFeature();
    }

    const auto* parks = rules.parks;
    if (!parks && world.grants.game.components)
        parks = GameCore::Game::NationalParks::Get(*world.grants.game.components);
    if (parks) {
        const auto* park = parks->GetAtLocation(plot.location);
        if (park && park->plots.front() == index) contribute(parks->GetTourismFromParkAt(index));
    }
    if (city != cities.end()) {
        const auto power = city->record.GetPower().GetFreePowerAtPlot(plot.location) >> 8;
        if (power > 0) {
            const auto modifier = city->record.GetCulture().GetTourismFromGreenEnergyModifier();
            if (modifier > 0) contribute(Simulation::Tourism::add(int(unsigned(power) * 100u), modifier) / 100);
        }
    }
    return total;
}

} // namespace GameCore::Player
